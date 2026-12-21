Hardware
=============

The B2EMO robot conbines a microcontroller, sensors, actuators, and LEDs to create an interactive mechatronic system. The microcontroller reads the touch sensors and motion sensors, then commands the motors and LEDS according to the robot's programmed behavior. 


STM32F411RET6
--------------

For our MCU, we chose an STM32F411RET6. This microcontorller is responsible for coordinating the robot's input and outputs. It reads signals from the touch sensors, encoders, and IMU, and sends control signals to the motor drivers and RGB LEDs. 

The microcontroller was selected because it provides the peripherals needed for this project, inlcuding general purpose input and output for reading sensors and sending motor direction commands, timers for generating pulse-width modulation (PWM) signals and reading encoders, I2C communication for exchanging data with the IMU, and serial wire debug for programming. The selected LQFP-64 package provides enough pins for the hardware and has visible leads taht can be inspected after soldering. 

This microcontroller board comes with pins to configure as GPIO, timers, and many other purposes. Code is flashed through the USB to this microcontroller for easy programming updates. 


BMI270 IMU
------------

To track the position, heading, and velocity of B2EMO's head, we used a BMI270. The Bosch BMI270 is a 6-axis intertial measurement unit (IMU) to provide data on the orientation of B2EMO's head. The sensor can output raw data from the accelerometer and gyroscope, each in 3 axes. The IMU connection communicates with the microcontroller using the I2C connection. This connection uses two signals: SDA for data and SCL for the clock. The design also includes an interrupt connection from the IMU to the microcontroller. 

Since the IMU measures the head tilt, we utilized the accelerometer and gyroscope to measure the acceleration and angular velocity in the three axes. 


Capacitive Touch Sensors
--------------------------

Three At4QT1010 capacitive touch sensors provided interative touch points. Each sensor detects a change in capacitence when the user touches copper tape attached to the conductive pad on our designed PCB. Each touch sensor provides a digital output to the STM32, which can use the input to trigger one of the programmed behaviors. 

Linear Actuator
------------------

A 12 V DC linear actuator raises and lowers the robot's body. The selected actuator has a nominal two inch stroke and internal limit switches. The actuator is controlled through an H-bridge motor driver. This motor driver supplies power to the actuator and reverses its direction to extend or retract it. The actuator does not provide position feedback to the microcontroller; body height is controlled using elapsed time instead rahter than a measured positon. 

Body Rotation Motor
-------------------

A brushed DC gearmotor rotates the robot's body. The motor is driven through an H-bridge, allowing the STM32 to command rotation in either direction. 

The selected motor, the FIT0450, includes a quadrature encoder. This motos has a nominal motor voltage of 6 V and a 120:1 gearbox. Its two output signals, channels A and B, provide position information and allow the microcontroller to determine the direction of rotation. The STM32 reads these signals using a timer configuration for encoder input. 

Head Tilt Motor
----------------

A second brused DC gearmotor, the FIT0522, controls the tilt of the robot's head. This motor has a nominal motor voltage of 6 V and an approximately 75:1 gearbox. Like the body rotation motor, it is operated through an H-bridge and includes a quadriture encoder for measuring motor position. The motor's encoder signals are read by the STM32 timer configured for encoder input. 

The encoder measures rotation, whiel the IMU measures the motion of the head itself. The relationship between encoder counts and head angle depends on the mechanical connection between the motor and the head. 

Motor Drivers
---------------

The STM32 cannot power the motors or linear actuator directly. Instead, it sends low-power control signals to the motor drivers, which switch power from the appropriate supply to each actuator. Each motor or actuator requires an independent H-bridge channel for bidirectional control. The drivers are all compatible with the STM32 3.3 V logic signals. 

RGB LEDs
----------

Five RGB LEDs, XL-A504RGBC LEDs, provide visual feedback through red, green, and blue light. The STM32 can control the brightness of each color using PWM. Adjusting the three color channels produces different colors and brightness levels. Each color channel requires appropriate current limiting, and the final circuit must stay within the current limits of the LED and the microcontroller or LED driver. 

Additional Documentation
------------------------

For the microcontroller pin assignments and electrical connections, see the :doc: 'Pinout and Wiring Diagram' page. 

For information about the circuit board, see the :doc: 'Printed Circuit Board Design' page. 

For implementation details, see the :doc: 'Software' page. 

