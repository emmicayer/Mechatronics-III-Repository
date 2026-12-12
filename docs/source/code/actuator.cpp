/*
 * motor.cpp
 *
 *  Created on: Dec 7, 2026
 *      Author: emmic
 */
#include "actuator.h"

actuator::actuator(GPIO_TypeDef* _in1_port, uint16_t _in1_pin,
             GPIO_TypeDef* _in2_port, uint16_t _in2_pin)
    : in1_port(_in1_port), in1_pin(_in1_pin), in2_port(_in2_port), in2_pin(_in2_pin)
{
}

void actuator::init()
{
    // Set both inputs low to stop the motor
    stop();
}

void actuator::forward()
{
    // Set IN1 high and IN2 low to move the motor forward
    HAL_GPIO_WritePin(in1_port, in1_pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(in2_port, in2_pin, GPIO_PIN_RESET);
}

void actuator::reverse()
{
    // Set IN1 low and IN2 high to move the motor backward
    HAL_GPIO_WritePin(in1_port, in1_pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(in2_port, in2_pin, GPIO_PIN_SET);
}

void actuator::stop()
{
    // Set both inputs low to stop the motor
    HAL_GPIO_WritePin(in1_port, in1_pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(in2_port, in2_pin, GPIO_PIN_RESET);
}



