State Machine
===================

The state machine organizes B2EMO's behavior into a set of operating states. It uses the touch sensor inputs to determine which behavior
to select and tracks how long the robot has been in certain states.

The state machine is implemented as a C++ class. It holds references to the motor objects for the linear actuator, body rotation motor,
and head tilt motor. This allows it to stop the motors when the robot transitions between states.

Operating States
----------------

The state machine contains five operating states: rest, body raise, body rotation, head tilt, and party mode. 

The state machine starts in the rest state. The three individual motion states return to rest after their configured time limits.
Party mode remains active until the main program signals that its sequence is complete.

Touch Inputs
------------

While the state machine is in the rest state, it checks the three touch inputs: touch sensor 1 selects the body raise state, touch sensor 2 selects the body rotation state, touch sensor 3 selects the head tilt state, and *touch sensors 2 and 3 together select party mode.

When both sensors 2 and 3 are pressed, party mode takes priority over the individual touch actions. Otherwise, touch sensor 1 takes priority over a single sensor 2 or 3 input.

Header Code 
-----------------

.. literalinclude:: code/StateMachine.h
   :language: cpp
   :linenos:

Source Code
---------------

.. literalinclude:: code/StateMachine.cpp
   :language: cpp
   :linenos:
