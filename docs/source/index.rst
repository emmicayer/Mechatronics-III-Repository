Mechatronics B2EMO Robot Documentation
===================================

.. figure:: photos/B2EMOStanding.png
   :align: center
   :height: 400px


Project Overview
--------

This project documents the design and development of a B2EMO Star Wars robot. This robot combines mechanical components, a custom designed and manufactured curcuit board, sensors, motors, and embedded software to create an interactive mechatronic system. 

The custom curcuit board uses an STM32F411RET6 microcontroller to read inputs from three capacitive touch sensors and conotrol the actuators. The motions of the robot includes raising the body, rotating the head, and tilting the head. The body rotation and head tilt mechanisms use encoders to measure the motor positon, while the body raising mehcanism uses time-based control. An inertial measurement unit (IMU) is used to measure the head tilt. The robot also includes five RGB LEDs for visual feedback for each movement. 

The embedded software is written in C++ and is organized into drivers for the individual hardware components. A state machine coordinates the robot's behavior in response to the user's touch inputs. 

This documentation describes the robot's hardware, curcuit board design, wiring, mechanical design, and software. The repository for this code can be found at https://github.com/emmicayer/Mechatronics-III-Repository. 




Contents
--------

.. toctree::
   :maxdepth: 2

   Hardware
   Printed Circuit Board Design
   Pinout and Wiring Diagram
   Mechanical Design
   Software 
   Media
   
   
