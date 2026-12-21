/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "LED.h"
#include "motor.h"
#include "StateMachine.h"
#include "encoder.h"
#include "bmi270.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

PCD_HandleTypeDef hpcd_USB_OTG_FS;

/* USER CODE BEGIN PV */
static constexpr uint16_t ImuHalAddress = BMI2_I2C_PRIM_ADDR << 1;
static constexpr uint32_t ImuI2cTimeoutMs = 20;
static constexpr uint32_t ImuPollIntervalMs = 20;
static constexpr uint8_t PartyBodyGyroAxis = 2; // Z = 2.
static constexpr float PartyLiftFullFadeMetersPerSecond = 0.04f;
static constexpr float PartyHeadFullFadeDeg = 1.0f;
static constexpr float PartyBodyFullFadeDeg = 8.0f;
static constexpr uint32_t PartyImuPollIntervalMs = 8;
static constexpr uint32_t PartyImuReadTimeoutMs = 8;
static constexpr uint32_t PartyMotorStopGuardMs = 12;
static constexpr uint32_t PartyMaxSampleGapMs = 40;
static constexpr uint32_t PartyCalibrationMs = 300;
static constexpr uint32_t PartySettleMs = 200;
static constexpr uint32_t PartyStepHoldMs = 1000;
static constexpr uint32_t PartyLoopCount = 2;
static constexpr uint8_t RestLedBrightness = 30;
static constexpr uint8_t PartyColorTransfer = 30;
static_assert(RestLedBrightness >= PartyColorTransfer &&
              RestLedBrightness + PartyColorTransfer <= 100,
              "Each Party Mode color channel must have room for a full transfer.");
static constexpr uint32_t PartyLiftDriveMs = 1300;
static constexpr uint32_t PartyHeadDriveMs = 45;
static constexpr uint32_t PartyBodyDriveMs = 400;
static bmi2_dev imuDevice{};
static uint32_t imuReadTimeoutMs = ImuI2cTimeoutMs;

volatile uint8_t imuChipId = 0;
volatile int8_t imuInitStatus = BMI2_E_DEV_NOT_FOUND;
volatile int8_t imuReadStatus = BMI2_OK;
volatile uint32_t imuI2cError = HAL_I2C_ERROR_NONE;
volatile bool imuI2cResetAttempted = false;
volatile bool imuI2cBusyBeforeRead = false;
volatile uint32_t imuSampleCount = 0;
volatile int16_t imuAccelRaw[3] = {};
volatile int16_t imuGyroRaw[3] = {};
volatile float partyMotionEstimate = 0.0f;
volatile uint8_t partyFadePercent = 0;
volatile uint32_t partyMotionSampleCount[3] = {}; // Lift, head tilt, body rotation.
volatile uint32_t partyLedUpdateCount = 0;
volatile uint32_t partyLastBodyLegSamples = 0;
volatile uint32_t partyLastBodyLegLedUpdates = 0;

LED LEDs = LED(&htim1,TIM_CHANNEL_1,TIM_CHANNEL_2,TIM_CHANNEL_3);

motor lin_lift(GPIOC, GPIO_PIN_2, GPIOC, GPIO_PIN_3); // IN1 = PC2, IN2 = PC3
motor mot_rot(GPIOC, GPIO_PIN_4, GPIOC, GPIO_PIN_5); // IN1 = PC4, IN2 = PC5
motor mot_tilt(GPIOB, GPIO_PIN_12, GPIOB, GPIO_PIN_13); // IN1 = PB12, IN2 = PB13

StateMachine StateMachine(lin_lift, mot_rot, mot_tilt);

encoder encoder_tilt(&htim2);
encoder encoder_rot(&htim3);

volatile int64_t encoder_tilt_counts = 0;
volatile int64_t encoder_rot_counts = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_USB_OTG_FS_PCD_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static BMI2_INTF_RETURN_TYPE imuReadRegister(uint8_t reg, uint8_t *data,
                                            uint32_t length, void *context)
{
    auto *i2c = static_cast<I2C_HandleTypeDef *>(context);
    const auto status = HAL_I2C_Mem_Read(i2c, ImuHalAddress, reg,
                                        I2C_MEMADD_SIZE_8BIT, data,
                                        static_cast<uint16_t>(length), imuReadTimeoutMs);
    if (status != HAL_OK)
    {
        imuI2cError = HAL_I2C_GetError(i2c);
        return BMI2_E_COM_FAIL;
    }
    return BMI2_INTF_RET_SUCCESS;
}

static BMI2_INTF_RETURN_TYPE imuWriteRegister(uint8_t reg, const uint8_t *data,
                                             uint32_t length, void *context)
{
    auto *i2c = static_cast<I2C_HandleTypeDef *>(context);
    // The blocking STM32 HAL write reads the buffer, but its parameter is non-const.
    const auto status = HAL_I2C_Mem_Write(i2c, ImuHalAddress, reg, I2C_MEMADD_SIZE_8BIT,
                                         const_cast<uint8_t *>(data),
                                         static_cast<uint16_t>(length), ImuI2cTimeoutMs);
    if (status != HAL_OK)
    {
        imuI2cError = HAL_I2C_GetError(i2c);
        return BMI2_E_COM_FAIL;
    }
    return BMI2_INTF_RET_SUCCESS;
}

static void imuDelayUs(uint32_t periodUs, void *)
{
    // Round up because Bosch specifies minimum waits in microseconds.
    if (periodUs != 0)
    {
        HAL_Delay((periodUs + 999U) / 1000U);
    }
}

static int8_t initImu()
{
    imuDevice.intf = BMI2_I2C_INTF;
    imuDevice.intf_ptr = &hi2c1;
    imuDevice.read = imuReadRegister;
    imuDevice.write = imuWriteRegister;
    imuDevice.delay_us = imuDelayUs;
    imuDevice.read_write_len = 32;

    HAL_Delay(10);
    constexpr uint32_t i2cPins = GPIO_PIN_6 | GPIO_PIN_7;
    if (__HAL_I2C_GET_FLAG(&hi2c1, I2C_FLAG_BUSY) &&
        (GPIOB->IDR & i2cPins) == i2cPins)
    {
        // Reinitialize only when SCL and SDA are both released.
        imuI2cResetAttempted = true;
        __HAL_RCC_I2C1_FORCE_RESET();
        (void)RCC->APB1RSTR; // Complete the reset write before releasing it.
        __HAL_RCC_I2C1_RELEASE_RESET();
        MX_I2C1_Init();
    }
    imuI2cBusyBeforeRead = __HAL_I2C_GET_FLAG(&hi2c1, I2C_FLAG_BUSY);

    uint8_t chipId = 0;
    const auto probeStatus = imuReadRegister(BMI2_CHIP_ID_ADDR, &chipId, 1, &hi2c1);
    imuChipId = chipId;
    if (probeStatus != BMI2_INTF_RET_SUCCESS)
    {
        return BMI2_E_COM_FAIL;
    }
    if (chipId != BMI270_CHIP_ID)
    {
        return BMI2_E_DEV_NOT_FOUND;
    }

    int8_t status = bmi270_init(&imuDevice);
    if (status != BMI2_OK)
    {
        return status;
    }

    bmi2_sens_config config[2]{};
    config[0].type = BMI2_ACCEL;
    config[1].type = BMI2_GYRO;
    status = bmi2_get_sensor_config(config, 2, &imuDevice);
    if (status != BMI2_OK)
    {
        return status;
    }

    config[0].cfg.acc.odr = BMI2_ACC_ODR_100HZ;
    config[0].cfg.acc.range = BMI2_ACC_RANGE_4G;
    config[1].cfg.gyr.odr = BMI2_GYR_ODR_100HZ;
    config[1].cfg.gyr.range = BMI2_GYR_RANGE_500;
    status = bmi2_set_sensor_config(config, 2, &imuDevice);
    if (status != BMI2_OK)
    {
        return status;
    }

    const uint8_t sensors[] = {BMI2_ACCEL, BMI2_GYRO};
    return bmi2_sensor_enable(sensors, 2, &imuDevice);
}

static bool pollImu(uint8_t readyMask = BMI2_DRDY_ACC | BMI2_DRDY_GYR,
                    uint32_t intervalMs = ImuPollIntervalMs)
{
    static uint32_t lastPollMs = 0;
    const uint32_t now = HAL_GetTick();
    if (imuInitStatus != BMI2_OK || now - lastPollMs < intervalMs)
    {
        return false;
    }
    lastPollMs = now;

    bmi2_sens_data sample{};
    imuReadStatus = bmi2_get_sensor_data(&sample, &imuDevice);
    if (imuReadStatus != BMI2_OK || (sample.status & readyMask) != readyMask)
    {
        return false;
    }

    if (sample.status & BMI2_DRDY_ACC)
    {
        imuAccelRaw[0] = sample.acc.x;
        imuAccelRaw[1] = sample.acc.y;
        imuAccelRaw[2] = sample.acc.z;
    }
    if (sample.status & BMI2_DRDY_GYR)
    {
        imuGyroRaw[0] = sample.gyr.x;
        imuGyroRaw[1] = sample.gyr.y;
        imuGyroRaw[2] = sample.gyr.z;
    }
    ++imuSampleCount;
    return true;
}

void updateEncoders()
{
	// Read the timers and update the stored positions
	encoder_tilt.update();
	encoder_rot.update();

	// Copy the new positions into variables
	encoder_tilt_counts = encoder_tilt.counts();
	encoder_rot_counts = encoder_rot.counts();
}


void delayWithEncoderUpdates(uint32_t delay_ms)
{
	uint32_t start_time = HAL_GetTick();
	while ((HAL_GetTick() - start_time) < delay_ms)
	{
		updateEncoders();
		HAL_Delay(1);
	}

	// Record movement since last update
	updateEncoders();
}

enum class PartyMotion : uint8_t { lift, headTilt, bodyRotation };

enum PartyColorChannel : uint8_t { PartyRed, PartyGreen, PartyBlue };
using PartyColor = uint8_t[3];

struct PartyFade
{
    PartyMotion motion;
    float fullScale;
    PartyColorChannel fromChannel;
    PartyColorChannel toChannel;
    uint8_t appliedTransfer = 0;
};

struct PartyReading
{
    float primary;
    float secondary;
};

static bool readPartyMotion(PartyMotion motion, PartyReading &reading)
{
    const bool lift = motion == PartyMotion::lift;
    const uint8_t readyMask = lift ? BMI2_DRDY_ACC : BMI2_DRDY_GYR;
    // Avoid the HAL's longer BUSY wait during a timed motor move.
    if (__HAL_I2C_GET_FLAG(&hi2c1, I2C_FLAG_BUSY) ||
        !pollImu(readyMask, PartyImuPollIntervalMs))
    {
        return false;
    }

    constexpr float accelerationPerCount = (4.0f * 9.80665f) / 32768.0f;
    constexpr float angularRatePerCount = BMI2_GYR_RANGE_500_VAL / 32768.0f;
    switch (motion)
    {
        case PartyMotion::lift:
            reading = {imuAccelRaw[2] * accelerationPerCount, 0.0f};
            break;
        case PartyMotion::headTilt:
            reading = {imuGyroRaw[0] * angularRatePerCount, imuGyroRaw[1] * angularRatePerCount};
            break;
        case PartyMotion::bodyRotation:
            reading = {imuGyroRaw[PartyBodyGyroAxis] * angularRatePerCount, 0.0f};
            break;
    }
    return true;
}

static void setPartyFadeColor(PartyFade &fade, PartyColor &color, uint8_t transfer)
{
    const int delta = static_cast<int>(transfer) - fade.appliedTransfer;
    if (delta == 0)
    {
        return;
    }

    // Adjust this motion's two channels and carry the result into the next leg.
    color[fade.fromChannel] -= delta;
    color[fade.toChannel] += delta;
    fade.appliedTransfer = transfer;
    LEDs.setcolor(color[PartyRed], color[PartyGreen], color[PartyBlue]);
    ++partyLedUpdateCount;
}

struct PartyMotionSamples
{
    PartyReading baseline;
    uint32_t previousSampleMs;
    uint8_t startTransfer;
    uint8_t targetTransfer;
    float previousActivity = 0.0f;
    float travel = 0.0f;
};

static void applyPartySample(PartyFade &fade, PartyColor &color, PartyMotionSamples &samples,
                             const PartyReading &reading, uint32_t now)
{
    const float primary = reading.primary - samples.baseline.primary;
    const float secondary = reading.secondary - samples.baseline.secondary;
    const float primaryMagnitude = primary < 0.0f ? -primary : primary;
    const float secondaryMagnitude = secondary < 0.0f ? -secondary : secondary;
    const float magnitude = primaryMagnitude > secondaryMagnitude ? primaryMagnitude : secondaryMagnitude;
    const float deadband = fade.motion == PartyMotion::lift ? 0.06f : 0.75f;
    const float activity = magnitude > deadband ? magnitude - deadband : 0.0f;

    const uint32_t elapsedMs = now - samples.previousSampleMs;
    samples.previousSampleMs = now;
    if (elapsedMs <= PartyMaxSampleGapMs)
    {
        // Integrate movement magnitude once. Lift integrates |a| as a motion
        // measure and the gyro legs integrate |rate| as angular travel.
        samples.travel += (samples.previousActivity + activity) * 0.5f * (elapsedMs / 1000.0f);
    }
    samples.previousActivity = activity;

    const float fraction = samples.travel >= fade.fullScale ? 1.0f : samples.travel / fade.fullScale;
    const float transfer = samples.startTransfer +
                           (static_cast<int>(samples.targetTransfer) - samples.startTransfer) * fraction;
    partyMotionEstimate = samples.travel;
    partyFadePercent = static_cast<uint8_t>(fraction * 100.0f + 0.5f);
    setPartyFadeColor(fade, color, static_cast<uint8_t>(transfer + 0.5f));
}

static void trackPartyMotion(PartyFade &fade, PartyColor &color, PartyMotionSamples &samples,
                             uint32_t durationMs, uint32_t stopGuardMs)
{
    const uint32_t start = HAL_GetTick();
    uint32_t elapsed = 0;
    while ((elapsed = HAL_GetTick() - start) < durationMs)
    {
        updateEncoders();
        PartyReading reading{};
        if (durationMs - elapsed > stopGuardMs && readPartyMotion(fade.motion, reading))
        {
            ++partyMotionSampleCount[static_cast<uint8_t>(fade.motion)];
            applyPartySample(fade, color, samples, reading, HAL_GetTick());
        }
        HAL_Delay(1);
    }
    updateEncoders();
}

static void runPartyLeg(motor &drive, bool forward, uint32_t driveMs, PartyFade &fade,
                        PartyColor &color)
{
    partyMotionEstimate = 0.0f;
    partyFadePercent = 0;
    const bool bodyRotation = fade.motion == PartyMotion::bodyRotation;
    const auto motionIndex = static_cast<uint8_t>(fade.motion);
    const uint32_t initialMotionSamples = partyMotionSampleCount[motionIndex];
    const uint32_t initialLedUpdates = partyLedUpdateCount;
    PartyReading sum{};
    uint32_t sampleCount = 0;
    const uint32_t calibrationStart = HAL_GetTick();
    while (HAL_GetTick() - calibrationStart < PartyCalibrationMs)
    {
        updateEncoders();
        PartyReading reading{};
        if (readPartyMotion(fade.motion, reading))
        {
            sum.primary += reading.primary;
            sum.secondary += reading.secondary;
            ++sampleCount;
        }
        HAL_Delay(1);
    }

    if (forward)
    {
        drive.forward();
    }
    else
    {
        drive.reverse();
    }

    if (sampleCount == 0)
    {
        // The motor sequence can complete even if no stationary IMU baseline was obtained.
        delayWithEncoderUpdates(driveMs);
        drive.stop();
        delayWithEncoderUpdates(PartySettleMs);
    }
    else
    {
        const PartyReading baseline{sum.primary / sampleCount, sum.secondary / sampleCount};
        uint8_t target = forward ? PartyColorTransfer : 0;
        if (bodyRotation)
        {
            // Choose the farther color endpoint so consecutive turns in the same
            // direction still have room to fade from the current LED color.
            target = 2 * fade.appliedTransfer < PartyColorTransfer ? PartyColorTransfer : 0;
        }
        PartyMotionSamples samples{baseline, HAL_GetTick(), fade.appliedTransfer, target};
        trackPartyMotion(fade, color, samples, driveMs, PartyMotorStopGuardMs);
        drive.stop();
        trackPartyMotion(fade, color, samples, PartySettleMs, 0);
    }

    if (bodyRotation)
    {
        partyLastBodyLegSamples = partyMotionSampleCount[motionIndex] - initialMotionSamples;
        partyLastBodyLegLedUpdates = partyLedUpdateCount - initialLedUpdates;
    }

    // Hold the color that the last motion reached during the pause.
    delayWithEncoderUpdates(PartyStepHoldMs);
}

static void runPartyMode()
{
    for (auto &count : partyMotionSampleCount)
    {
        count = 0;
    }
    partyLedUpdateCount = 0;
    partyLastBodyLegSamples = 0;
    partyLastBodyLegLedUpdates = 0;
    if (imuInitStatus != BMI2_OK)
    {
        // The IMU may have missed its startup probe. Try again while all motors are stopped.
        imuInitStatus = initImu();
    }

    PartyColor color{RestLedBrightness, RestLedBrightness, RestLedBrightness};
    PartyFade lift{PartyMotion::lift, PartyLiftFullFadeMetersPerSecond, PartyRed, PartyGreen};
    PartyFade head{PartyMotion::headTilt, PartyHeadFullFadeDeg, PartyBlue, PartyRed};
    PartyFade body{PartyMotion::bodyRotation, PartyBodyFullFadeDeg, PartyGreen, PartyBlue};

    imuReadTimeoutMs = PartyImuReadTimeoutMs;
    for (uint32_t loop = 0; loop < PartyLoopCount; ++loop)
    {
        runPartyLeg(lin_lift, true, PartyLiftDriveMs, lift, color);
        runPartyLeg(lin_lift, false, PartyLiftDriveMs, lift, color);
        runPartyLeg(lin_lift, true, PartyLiftDriveMs, lift, color);
        runPartyLeg(mot_tilt, true, PartyHeadDriveMs, head, color);
        runPartyLeg(mot_rot, true, PartyBodyDriveMs, body, color);
        runPartyLeg(mot_rot, false, PartyBodyDriveMs, body, color);
        runPartyLeg(mot_rot, false, PartyBodyDriveMs, body, color);
        runPartyLeg(mot_rot, true, PartyBodyDriveMs, body, color);
        runPartyLeg(mot_tilt, false, PartyHeadDriveMs, head, color);
        runPartyLeg(lin_lift, false, PartyLiftDriveMs, lift, color);
    }
    imuReadTimeoutMs = ImuI2cTimeoutMs;
    StateMachine.finishPartyMode();
}

bool moveRotationToCount(int64_t target, uint32_t timeout_ms)
{
    uint32_t start_time = HAL_GetTick();

    updateEncoders();

    // Decide which way to move based on the current position.
    if (encoder_rot_counts < target)
    {
        mot_rot.forward();

        while (encoder_rot_counts < target)
        {
            updateEncoders();

            if ((HAL_GetTick() - start_time) >= timeout_ms)
            {
                mot_rot.stop();
                return false;
            }
        }
    }
    else if (encoder_rot_counts > target)
    {
        mot_rot.reverse();

        while (encoder_rot_counts > target)
        {
            updateEncoders();

            if ((HAL_GetTick() - start_time) >= timeout_ms)
            {
                mot_rot.stop();
                return false;
            }
        }
    }

    mot_rot.stop();
    return true;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USB_OTG_FS_PCD_Init();
  /* USER CODE BEGIN 2 */
  imuInitStatus = initImu();

  if (encoder_tilt.start() != HAL_OK ||
		  encoder_rot.start() != HAL_OK)
  {
	  Error_Handler();
  }

  encoder_tilt.zero();
  encoder_rot.zero();


  LEDs.enable();
  StateMachine.init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  updateEncoders();
	  pollImu();

	  bool touch1Pressed =
	  	      (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0) == GPIO_PIN_SET);
	  bool touch2Pressed =
	  	      (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1) == GPIO_PIN_SET);
	  bool touch3Pressed =
	  	      (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_SET);

	  StateMachine.update(touch1Pressed, touch2Pressed, touch3Pressed);


	  // Perform actions for the current state

	  switch (StateMachine.getState())
	  {
		  case State::rest:
			  LEDs.setcolor(RestLedBrightness, RestLedBrightness, RestLedBrightness);


			  break;
		  case State::body_raise:
			  LEDs.setcolor(100, 0, 0); // Red
//			  if (!moveRotationToCount(500, 2000))
//			      {
//			          break;
//			      }
			  lin_lift.forward();
			  delayWithEncoderUpdates(1300);
			  lin_lift.stop();
			  delayWithEncoderUpdates(3000);
			  lin_lift.reverse();
			  delayWithEncoderUpdates(1300);
			  lin_lift.stop();
			  break;
		  case State::body_rotation:
			  LEDs.setcolor(0, 100, 0); // Green
			  lin_lift.forward();
			  delayWithEncoderUpdates(1300);
			  lin_lift.stop();
			  delayWithEncoderUpdates(1000);
			  mot_rot.forward();
			  delayWithEncoderUpdates(250);
			  mot_rot.stop();
			  delayWithEncoderUpdates(2000);
			  mot_rot.reverse();
			  delayWithEncoderUpdates(500);
			  mot_rot.stop();
			  delayWithEncoderUpdates(2000);
			  mot_rot.forward();
			  HAL_Delay(250);
			  mot_rot.stop();
			  delayWithEncoderUpdates(500);
			  lin_lift.reverse();
			  delayWithEncoderUpdates(1300);
			  lin_lift.stop();
			  //	  mot_body.forward();f
			  break;
		  case State::head_tilt:
			  LEDs.setcolor(0, 0, 100); // Blue
			  lin_lift.forward();
			  delayWithEncoderUpdates(1300);
			  lin_lift.stop();
			  delayWithEncoderUpdates(1000);
			  mot_tilt.forward();
			  delayWithEncoderUpdates(25);
			  mot_tilt.stop();
			  delayWithEncoderUpdates(3000);
			  mot_tilt.reverse();
			  delayWithEncoderUpdates(25);
			  mot_tilt.stop();
			  delayWithEncoderUpdates(500);
			  lin_lift.reverse();
			  delayWithEncoderUpdates(1300);
			  lin_lift.stop();
			  //	  mot_head.forward();
			  break;
		  case State::party_mode:
			  runPartyMode();
			  break;
	  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 47999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 4294967295;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI1;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 0;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 0;
  if (HAL_TIM_Encoder_Init(&htim2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI1;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 0;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 0;
  if (HAL_TIM_Encoder_Init(&htim3, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief USB_OTG_FS Initialization Function
  * @param None
  * @retval None
  */
static void MX_USB_OTG_FS_PCD_Init(void)
{

  /* USER CODE BEGIN USB_OTG_FS_Init 0 */

  /* USER CODE END USB_OTG_FS_Init 0 */

  /* USER CODE BEGIN USB_OTG_FS_Init 1 */

  /* USER CODE END USB_OTG_FS_Init 1 */
  hpcd_USB_OTG_FS.Instance = USB_OTG_FS;
  hpcd_USB_OTG_FS.Init.dev_endpoints = 4;
  hpcd_USB_OTG_FS.Init.speed = PCD_SPEED_FULL;
  hpcd_USB_OTG_FS.Init.dma_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.phy_itface = PCD_PHY_EMBEDDED;
  hpcd_USB_OTG_FS.Init.Sof_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.low_power_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.lpm_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.vbus_sensing_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.use_dedicated_ep1 = DISABLE;
  if (HAL_PCD_Init(&hpcd_USB_OTG_FS) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USB_OTG_FS_Init 2 */

  /* USER CODE END USB_OTG_FS_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5
                          |GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12|GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pins : PC13 PC0 PC1 */
  GPIO_InitStruct.Pin = GPIO_PIN_13|GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PC2 PC3 PC4 PC5
                           PC6 PC7 PC8 */
  GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5
                          |GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA2 PA3 PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PB0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PB12 PB13 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
