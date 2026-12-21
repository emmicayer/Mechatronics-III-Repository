/*
 * StateMachine.cpp
 *
 *  Created on: Dec 7, 2026
 *      Author: emmic
 */

#include "StateMachine.h"
#include "main.h" // privides HAL_GetTick() function

StateMachine::StateMachine(motor& mot_line, motor& mot_body, motor& mot_head)
    : currentState(State::rest), mot_line(mot_line), mot_body(mot_body), mot_head(mot_head), stateStartTime(0)
    {

    }

void StateMachine::init()
{
    mot_line.init();
    mot_body.init();
    mot_head.init();
    pendingTouchState = State::rest;
    partyTouchLatched = false;
    enterState(State::rest);
}

void StateMachine::update(bool touch1Pressed, bool touch2Pressed, bool touch3Pressed)
{
    uint32_t elaspedTime = HAL_GetTick() - stateStartTime;

    switch (currentState)
    {
        case State::rest:
        {
            // Require both party pads to be released before accepting those pads again.
            if (partyTouchLatched && !touch2Pressed && !touch3Pressed)
            {
                partyTouchLatched = false;
            }
            if (!partyTouchLatched && touch2Pressed && touch3Pressed)
            {
                partyTouchLatched = true;
                pendingTouchState = State::rest;
                enterState(State::party_mode);
            }
            else if (touch1Pressed)
            {
                pendingTouchState = State::rest;
                enterState(State::body_raise);
            }
            else if (!partyTouchLatched)
            {
                // Give the second pad time to go high before committing to a single-pad action.
                const bool rotationOrTiltPressed = touch2Pressed || touch3Pressed;
                const uint32_t now = HAL_GetTick();
                if (pendingTouchState == State::rest && rotationOrTiltPressed)
                {
                    pendingTouchState = touch2Pressed ? State::body_rotation : State::head_tilt;
                    pendingTouchStartTime = now;
                }
                if (pendingTouchState != State::rest &&
                    (!rotationOrTiltPressed || now - pendingTouchStartTime >= PARTY_TOUCH_WINDOW_MS))
                {
                    enterState(pendingTouchState);
                    pendingTouchState = State::rest;
                }
            }
            break;
        }

        case State::body_raise:
            // Perform body raise actions

            if (elaspedTime >= BODY_RAISE_TIME_MS)
            {
                enterState(State::rest);
            }

            break;
        case State::body_rotation:
            // Perform body rotation actions

            if (elaspedTime >= BODY_ROTATION_TIME_MS)
            {
                enterState(State::rest);
            }
            break;
        case State::head_tilt:
            // Perform head tilt actions

            if (elaspedTime >= HEAD_TILT_TIME_MS)
            {
                enterState(State::rest);
            }
            break;
        case State::party_mode:
            // The sequence in main signals completion after the return moves.
            break;
    }
}

void StateMachine::finishPartyMode()
{
    if (currentState == State::party_mode)
    {
        enterState(State::rest);
    }
}

State StateMachine::getState() const
{
    return currentState;
}

void StateMachine::enterState(State newState)
{
    // Stop all motors before entering a new state
    stopMotors();

    currentState = newState;
    stateStartTime = HAL_GetTick(); // Record the time when the state was entered

    // Perform actions based on the new state
    switch (currentState)
    {
        case State::rest:
            // Actions for rest state
            break;
        case State::body_raise:
            // Actions for body raise state
            // Start linear actuator (mot_line.forward())
            break;
        case State::body_rotation:
            // Actions for body rotation state
            // Start body rotation motor (mot_body.forward())
            break;
        case State::head_tilt:
            // Actions for head tilt state
            // Start head tilt motor (mot_head.forward())
            break;
        case State::party_mode:
            break;
    }
}

void StateMachine::stopMotors()
{
    mot_line.stop();
    mot_body.stop();
    mot_head.stop();
}
