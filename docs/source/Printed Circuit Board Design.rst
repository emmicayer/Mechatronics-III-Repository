Printed Circuit Board Design 
===================================

Design Requirements
--------

The STM32F411RET6 provides 3 I2C interfaces, 1 of which is necessary for our IMU. Its 11 timers are capable of PWM and quadrature encoder input, which are necessary for our motors, encoders, actuator, and LEDs. The 100MHz core, 512KB of flash, and 128KB of SRAM are sufficient for our robot’s tasks of reading the IMU, commanding the motors and motor drivers, reading the encoders, controlling the LEDs, and reading the touch sensor. 

The selected package for our MCU is LQFP-64. This package provides visible leads for solder joint inspection and possible manual soldering if necessary. Space is not at enough of a premium in our project to necessitate the increased complexity of other non-LQFP packages. 64 pins is adequate for the components we included in the project design and should have enough spare pins for additions down the line. 

Title
--------






JLCPCB
