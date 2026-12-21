Main 
=========

Main is a top-level script which configures and runs the robot's hardware drivers and control logic. It initialies the STM32 peripherals, creates the objects used to control the hardware, and runs the main loop that updates the robot's hebavior. 

The robot uses touch sensors as user inputs. The software responds to these inputs by changing the robot's state and commanding the appropriate components. 

Program Structure
------------------

The main program can be divided into three parts: initialization, which configured the STM32 and peripherals; object setup; and the main loop, which checks inputs and updates the robot's behavior. 

Initialization 
----------------

At startup, the program initializes the STM32 hardware abstraction
layer (HAL), configures the system clock, and initializes the
peripherals needed by the project.

Depending on the final hardware configuration, these peripherals
include: GPIO pins, which read digital inputs and controls digital outputs; timers,  which generate PWM signals; and I2C, which provides communication with the IMU. The hardware must be initialized before the program attempts to use the associated drivers. 

Driver Objects
---------------

After the peripherals are initialized, the program creates objects for the robot's hardware and control logic. these may include motor, encoder, LED, IMU, and state machine objects. 

Each driver provides an interface for a particular component. For example, the motor driver sends commands to a motor driver circuit, while the LED driver sets the RGB LED color. 

Touch Sensor Inputs
--------------------

The robot uses capacitive touch sensors to recieve input from the user. Each sensor produces a digital signal that the STM32 can read. 

A touch event can be recorded using a GPIO interrupt. When a touch is detected, an interrupt callback records the event so that the main program can respond to it. 

The response to each touch input depends on the state machine and the behavior assign in the program. 

State Machine
---------------

The state machine organizes the robot's behaviors into distinct operating states, including rest, body raise, body rotation, and head tilt. The state machine uses inputs from the program to determine when to change states and what commands to send to the hardware. 

The linear actuator does not provide postion feedback to the microcontroller, so its movement is controlled using elapsed time. The body rotation and head tilt motors include encoders that can provide positon information. the IMU is intended to measure the motion of the robot's head. 

Main Loop
----------

After initalization, the program enters a loop that runs repeatedly while the robot is powered on. The loop checks 



_____________________________________. This file initializes the __________________

Creates objects


Main Header Code
----


.. literalinclude:: code/main.h
   :language: cpp
   :linenos:


Motor Driver Source Code
----


.. literalinclude:: code/main.cpp
   :language: cpp
   :linenos:
