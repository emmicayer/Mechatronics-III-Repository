/*
 * motor.h
 *
 *  Created on: Dec 7, 2026
 *      Author: emmic
 */

#ifndef INC_ACTUATOR_H_
#define INC_ACTUATOR_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

class actuator
{
private:
    // Motor driver input 1
    GPIO_TypeDef* in1_port;
    uint16_t in1_pin;

    // Motor driver input 2
    GPIO_TypeDef* in2_port;
    uint16_t in2_pin;

public:
    // Constructor
    actuator(GPIO_TypeDef* in1_port, uint16_t in1_pin, GPIO_TypeDef* in2_port, uint16_t in2_pin);

    // Initialize the motor in its stopped state
    void init();

    // Move the motor forward
    void forward();

    // Move the motor backward
    void reverse();

    // Stop the motor
    void stop();
};

#endif /* INC_MOTOR_H_ */
