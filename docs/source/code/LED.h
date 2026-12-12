/*
 * LED.h
 *
 *  Created on: Dec 9, 2026
 *      Author: emmic
 */

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef INC_LED_H_
#define INC_LED_H_


#include "stm32f4xx_hal.h"
#include <stdint.h>

class LED
{
private:
	TIM_HandleTypeDef* timer;
	uint32_t red_channel;
	uint32_t green_channel;
	uint32_t blue_channel;
	uint32_t PercentToCompare(uint8_t percent);

public:
	LED(void);
	LED(TIM_HandleTypeDef *_timer,
			uint32_t red_channel,
			uint32_t green_channel,
			uint32_t blue_channel);
	void enable();
	void disable();
	void setcolor(uint8_t red, uint8_t green, uint8_t blue);			// Set each color from 0 to 100 percent.

};

#endif /* INC_LED_H_ */
