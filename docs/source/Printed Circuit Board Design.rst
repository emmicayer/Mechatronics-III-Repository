Printed Circuit Board Design 
===================================

Design Requirements
--------

The STM32F411RET6 provides 3 I2C interfaces, 1 of which is necessary for our IMU. Its 11 timers are capable of PWM and quadrature encoder input, which are necessary for our motors, encoders, actuator, and LEDs. The 100MHz core, 512KB of flash, and 128KB of SRAM are sufficient for our robot’s tasks of reading the IMU, commanding the motors and motor drivers, reading the encoders, controlling the LEDs, and reading the touch sensor. 

The selected package for our MCU is LQFP-64. This package provides visible leads for solder joint inspection and possible manual soldering if necessary. Space is not at enough of a premium in our project to necessitate the increased complexity of other non-LQFP packages. 64 pins is adequate for the components we included in the project design. 


Initial PCB Design
--------

To design our printed circuit board (PCB), we first started with our MCU and pinout. As part of this MCU, we added a reset switch for the circuit. A pin header was added on the right to connect the MCU to VDD, ground, and the clock.  

Next, we included three capacitive touch pad devices to allow for user interface. These touch pad devices will connect to physical layers of copper (covered with a thin layer of plastic) for the user to touch in order to actuate the B2EMO robot in three different ways.  

Next was the inertial measurement unit. As per the data sheet, the SCL and SDA pins are connected to the MCU, and pins 8 and 5 (VDD and VDDIO, respectively) have decoupling capacitors with a value of 100nF.  

For the lighting section of the PCB, we chose to use five RGB LEDs to form a ring-like eye for the robot. These LEDs will show the motion state of the robot. Each LED pin input takes 20 mA, with a peak of 80 mA. The maximum output of the GPIO pins on the STM32 is 25 mA, so transistors are necessary here to control more than one LED. The LEDs will be powered off VDD, not powered from the microcontroller itself, but the microcontroller will still control when the LEDs are on or off by turning on and off the transistors. In this design, there is one transistor for each color, which ensures that all five LEDs will have the same color. The LEDs that we chose allow for PWM control, meaning that any combination of red, green, and blue can be utilized with varying duty cycles.  


Assembly Choices
--------

Our group decided to do a combination of out sourced assembly and in-lab assembly. The board and the majority of the components will be purchased through JLCPCB, and additional components that are reasonable to hand-solder and decrease cost will be purchased through DigiKey. The majority of the design will be 3D printed, and any additional mechanical components, such as the linear actuator and motors, will be purchased through Amazon or DigiKey. We have chosen to hand solder assemble pin headers, connectors, and large surface mount devices (such as the USB mini B) for our project, and leave smaller, more difficult components for professional soldering from JLCPCB. All parts and packages selected are feasible because they are all in stock (around 1000 or more in stock for each component), and they all fit within the scope of the chosen MCU. The MCU was based on our needs for the project, which helped us choose the correct secondary components such as the crystal.

For the provisional board settings, our team decided on a four layer 1.6 mm board with components only on the top side of the board. This allows for ease of assembly, which reduces cost and makes it easier for us to assemble our own components.  


Mechanical Constraints
--------

For the integration of our PCB to the mechanical design, there is an internal mounting plate on the head of B2EMO. Based on this contraint, the board was designed to be 3" x 3"; this is more than enough room for our components with at least 1.5 inches of clearance in height and 0.5 inches in width and length. 


 
