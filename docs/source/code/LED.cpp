/*
 * LED.cpp
 *
 *  Created on: Dec 9, 2026
 *      Author: emmic
 */

#include "LED.h"

LED::LED(void)
{

}


LED::LED(TIM_HandleTypeDef *_timer,
		uint32_t _red_channel,
		uint32_t _green_channel,
		uint32_t _blue_channel)
	:timer(_timer),
	 red_channel(_red_channel),
	 green_channel(_green_channel),
	 blue_channel(_blue_channel)
{

}

uint32_t LED::PercentToCompare(uint8_t percent)
{
	uint32_t period = __HAL_TIM_GET_AUTORELOAD(timer);
	return (period * percent) /100;
}

void LED::enable()
{
	HAL_TIM_PWM_Start(timer, red_channel);
	HAL_TIM_PWM_Start(timer, green_channel);
	HAL_TIM_PWM_Start(timer, blue_channel);

	setcolor(0,0,0);
}

void LED::disable()
{
	setcolor(0,0,0);

	HAL_TIM_PWM_Stop(timer, red_channel);
	HAL_TIM_PWM_Stop(timer, green_channel);
	HAL_TIM_PWM_Stop(timer, blue_channel);
}

void LED::setcolor(uint8_t red, uint8_t green, uint8_t blue)
{
	uint32_t compare_r;
	uint32_t compare_g;
	uint32_t compare_b;

	if (red > 100)
		red = 100;
	else if (red < 0)
		red = 0;

	if (green > 100)
		green = 100;
	else if (green < 0)
		green = 0;

	if (blue > 100)
		blue = 100;
	else if (blue < 0)
		blue = 0;

	compare_r = PercentToCompare((uint8_t)red);
	compare_g = PercentToCompare((uint8_t)green);
	compare_b = PercentToCompare((uint8_t)blue);

	__HAL_TIM_SET_COMPARE(timer, red_channel, compare_r);
	__HAL_TIM_SET_COMPARE(timer, green_channel, compare_g);
	__HAL_TIM_SET_COMPARE(timer, blue_channel, compare_b);
}
//{
//
//	this->timer = timer;
//
//
//
//	this->redChannel = redChannel;
//
//	this->greenChannel = greenChannel;
//
//	this->blueChannel = blueChannel;
//
//}
//
//
//
//// Start PWM output on each channel.
//
//HAL_StatusTypeDef LED::init()
//
//{
//
//// Begin with the LED off.
//
//off();
//
//
//
//if (HAL_TIM_PWM_Start(timer, redChannel) != HAL_OK)
//
//{
//
//return HAL_ERROR;
//
//}
//
//
//
//if (HAL_TIM_PWM_Start(timer, greenChannel) != HAL_OK)
//
//{
//
//return HAL_ERROR;
//
//}
//
//
//
//if (HAL_TIM_PWM_Start(timer, blueChannel) != HAL_OK)
//
//{
//
//return HAL_ERROR;
//
//}
//
//
//
//return HAL_OK;
//
//}
//
//
//
//
//
//// Set the brightness of one color.
//
//void LED::setBrightness(uint32_t channel, uint8_t brightness)
//
//{
//
//// Prevent brightness values above 100%.
//
//if (brightness > 100)
//
//{
//
//brightness = 100;
//
//}
//
//
//
//uint32_t period = __HAL_TIM_GET_AUTORELOAD(timer);
//
//
//
//// Convert the percentage to a timer compare value.
//
//uint32_t compareValue = (period * brightness) / 100U;
//
//
//
//__HAL_TIM_SET_COMPARE(timer, channel, compareValue);
//
//}
//
//
//
//
//
//// Set the brightness of all three colors.
//
//void LED::setColor(uint8_t red, uint8_t green, uint8_t blue)
//
//{
//
//setBrightness(redChannel, red);
//
//setBrightness(greenChannel, green);
//
//setBrightness(blueChannel, blue);
//
//}
//
//
//
//
//
//// Turn off all colors.
//
//void LED::off()
//
//{
//
//setColor(0, 0, 0);
//
//}
