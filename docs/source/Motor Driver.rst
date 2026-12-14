Motor Driver
===================================

The files motor.cpp and motor.h work with the motors using separate PWM and direction imputs in order to enable, disable, and drive the two motors and linear actuator independently. This file works with any motor object inputs.

These are three objects in the Motor class, one for each motor or linear actuator. This configuration allows easy updates to each motor object. These motor specification call outs are inputted into main.cpp for our B2EMO chassis and wire configuration specifically.



Motor Driver Header Code
--------------------------------


.. literalinclude:: ../../source/code/motor.h
   :language: cpp
   :linenos:


Motor Driver Source Code
--------------------------------

.. literalinclude:: ../../source/code/motor.cpp
   :language: cpp
   :linenos:
