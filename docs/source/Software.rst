Software
===================================

The B2EMO robot's software was developed in C++ for the STM32F411RET6 microcontroller. It brings together the robot's sensors, actuators, and LEDs to create its programmed behavior. 

The software is organized into classes that handle different parts of the system. Hardware drivers provide functions for interacting with individual components, while the state machine organizes the robot's behaviors into operating states. 

Objects created from these classes are used by the main program to initialize the hardware and control the robot. Separating the code into classes makes each component easier to understand, test, and modify.




.. toctree::

  Main
  Motor Driver
  IMU Driver
  LED Driver
  State Machine

  
   

