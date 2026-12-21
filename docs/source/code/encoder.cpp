/*
 * encoder.cpp
 *
 *  Created on: Dec 14, 2026
 *      Author: emmic
 */


#include "encoder.h"

encoder::encoder(TIM_HandleTypeDef* timer)
        :timer_(timer), previous_(0), position_(0), started_(false)
{

}


HAL_StatusTypeDef encoder::start()
{
	if (timer_ == nullptr || timer_->Instance == nullptr || started_)
		return HAL_ERROR;

	previous_ = __HAL_TIM_GET_COUNTER(timer_);
	position_ = 0;
	HAL_StatusTypeDef result = HAL_TIM_Encoder_Start(timer_,TIM_CHANNEL_ALL);
	if (result == HAL_OK)
		started_ = true;
	return result;
}


HAL_StatusTypeDef encoder::stop()
{
	if (!started_)
		return HAL_ERROR;
	update();
	HAL_StatusTypeDef result = HAL_TIM_Encoder_Stop(timer_, TIM_CHANNEL_ALL);
	if (result == HAL_OK)
		started_ = false;
	return result;
}


void encoder::update()
{
	if (!started_)
		return;

	const uint32_t current = __HAL_TIM_GET_COUNTER(timer_);
	const uint64_t modulus = static_cast<uint64_t>(__HAL_TIM_GET_AUTORELOAD(timer_)) + 1ULL;
	const uint64_t forward = (static_cast<uint64_t>(current) + modulus - previous_) % modulus;
	const int64_t delta = (forward > modulus / 2U)
			? static_cast<int64_t>(forward) - static_cast<int64_t>(modulus)
			: static_cast<int64_t>(forward);
	position_ += delta;
	previous_ = current;
}


void encoder::zero()
{
	if (!started_)
		return;
	previous_ = __HAL_TIM_GET_COUNTER(timer_);
	position_ = 0;
}


int64_t encoder::counts() const {return position_;}

bool encoder::isStarted() const {return started_;}
