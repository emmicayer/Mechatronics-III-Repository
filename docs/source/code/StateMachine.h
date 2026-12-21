/*
 * StateMachine.h
 *
 *  Created on: Dec 7, 2026
 *      Author: emmic
 */

#ifndef INC_STATEMACHINE_H_
#define INC_STATEMACHINE_H_

#include "motor.h"
#include <stdint.h>

enum class State {rest, body_raise, body_rotation, head_tilt, party_mode};

class StateMachine
{
public:
	StateMachine(motor& lin_lift, motor& mot_rot, motor& mot_tilt);
	    void init();
	    void update(bool touch1Pressed, bool touch2Pressed, bool touch3Pressed);

	    void finishPartyMode();
	    State getState() const;

private:
	void enterState(State newState);
	void stopMotors();

	State currentState;

	motor& mot_line;
	motor& mot_body;
	motor& mot_head;

	uint32_t stateStartTime; // Time when the current state was entered
	State pendingTouchState = State::rest;
	uint32_t pendingTouchStartTime = 0;
	bool partyTouchLatched = false;
	static constexpr uint32_t PARTY_TOUCH_WINDOW_MS = 120;

	// Durations for each state in milliseconds
	static constexpr uint32_t BODY_RAISE_TIME_MS = 1000; // 1 second
	static constexpr uint32_t BODY_ROTATION_TIME_MS = 1000;
	static constexpr uint32_t HEAD_TILT_TIME_MS = 1500;
};

#endif /* INC_STATEMACHINE_H_ */
