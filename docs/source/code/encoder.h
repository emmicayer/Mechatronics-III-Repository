/*
 * encoder.h
 *
 *  Created on: Dec 14, 2026
 *      Author: emmic
 */

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

class encoder
{
private:
	TIM_HandleTypeDef* timer_;
	uint32_t previous_;
	int64_t position_;
	bool started_;

public:
	explicit encoder(TIM_HandleTypeDef* timer);

	HAL_StatusTypeDef start();
	HAL_StatusTypeDef stop();
	void update();
	void zero();
	int64_t counts() const;
	bool isStarted() const;

};



#endif /* INC_ENCODER_H_ */
