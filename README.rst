Read Me
=======================================


**Project Documentation:** https://mechatronics-iii-repository.readthedocs.io/en/latest/index.html

B2EMO is an interactive robot developed for ME 5305: Mechatronics III.
The project brings together a custom printed circuit board (PCB),
embedded firmware, sensors, motors, and a mechanical assembly.

The robot was designed with three primary motions: raising its body,
rotating its body, and tilting its head. Capacitive touch sensors
provide user input, and an RGB LED provides visual feedback. The
firmware runs on an STM32F411RET6 microcontroller and coordinates
the robot's inputs and outputs.


Project Team
--------------

Emmi Cayer,
Caleb Bermack, &
Erin Maxwell

System Overview
--------------------

The robot combines the following subsystems:

- **Control electronics:** An STM32F411RET6 microcontroller and a
  custom PCB connect the sensors, motor drivers, and other hardware.
- **User input:** Capacitive touch sensors detect interaction with
  the robot.
- **Body raising:** A linear actuator raises and lowers the body.
  The actuator does not provide position feedback to the
  microcontroller, so its motion is intended to be controlled using
  elapsed time.
- **Body rotation:** A DC gearmotor drives rotation and includes an
  encoder for position feedback.
- **Head tilt:** A second DC gearmotor drives the head and includes
  an encoder. A BMI270 IMU is intended to measure head motion.
- **Visual feedback:** An RGB LED displays colors controlled by
  the microcontroller.
- **Firmware:** C++ drivers and a state machine organize hardware
  control and robot behavior.


