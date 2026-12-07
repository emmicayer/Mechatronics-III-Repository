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

Mechanical Constraints
--------



 

 


 

Figure 1. B2EMO electronic board location.  

 

For the integration of our PCB to the mechanical design, we are planning on creating a mounting plate on the head of the B2EMO. The battery will also be mounted with a similar plate, with the connector between the two facing inward. This will allow for easy connection to the external eye feature for the LEDs, the touch sensor pads, and the three motors, two of which are in the head. Since the robot's total circumference is around 8 inches, there is more than enough room to create a mounting plate for the board, which will be 3" x 3". The top cavity allows for components up to 1.5 inches.  The exact dimensions of the mounting volume are not known, but there will be more than enough room for our components with at least 1.5 inches of clearance in height and 0.5 inches in width and length. 

In addition to the board and LEDs, there are a few other devices: the linear actuator, the two DC motors, and the capacitive touch sensor pads. The locations of linear actuator and two DC motors are shown in Figure 1 above. The capacitive touch sensor pads will be on the top of the B2EMO robot.  The sensor pads are thin sheets of copper. According to the data sheet, the capacitive sensors work through a thin layer of plastic or wood, so our mechanical design will include a thin layer of PLA over the copper pad to make it more discrete.  

For the provisional board settings, our team decided on a four layer 1.6 mm board with components only on the top side of the board. This allows for ease of assembly, which reduces cost and makes it easier for us to assemble our own components.  

Our team still needs to decide on exact physical mechanical design to constrain the board, but this should not affect the design of the board itself, so our hardware decisions should not be affected. To move forward with this, we will focus on flushing out the mechanical design by integrating our own mounting designs with an outsourced model of the B2EMO robot. Each member will take a section of the mechanical design: Emmi for the board mounting, Erin for the linear actuator mounting, and Caleb for the motor mounting.  

 

 

 

 

 

 

 

 

 

 

 

 

 

 

 

 

SCHEMATIC DISCIPLINE AND CIRCUITRY 

What schematic circuitry is developed and checked, and how do its organization and conventions support continued layout? 

In our schematic, we have developed the power supply, crystal, touch sensor, inertial measurement unit, and lighting sections of the board. To support continued layout and editing to each subsystem, they are divided on our schematic for ease of interpretation. Tags are added where the subsystems connect to keep track of where they connect. These sections have been checked against our tables in Lab 4.  

Our next step is finalizing all subsystems with a design review with the instructor, as well as adding test points across various points on the board where we would need to test certain voltage and current values. This allows us to measure power rails and ground and reach important signals during debugging. All members are responsible for the design review. Caleb will make any changes to the schematic, Emmi will update the board layout, and Erin will add the test points.  

 

 

 

 

SUBSYSTEMS 

Which subsystems have been placed deliberately, what critical paths have you considered, and what will you develop next? 

In the board layout, the crystal, touch sensor, inertial measurement unit, and lighting sections of the board have been placed deliberately. First, we started by inputting the MCU and placing all connecting components around it. The second layer of the PCB is a ground plane and the third layer of the PCB is a VDD plane, allowing vias to connect untraceable components together. These connections are about 90% complete and just need some finishing touches.  

To move on without PCB layout, we need to improve the LED placement and finalize the few VDD and GND traces that still need to be connected to their respective layers. The overall layout is tentative, but the majority of traces are routed and correct.  

 

TECHNICAL SOURCES 

 

IMU Datasheet: BMI270 

STM32 Datasheet: STM32 Datasheet 

12V to 6V Buck Converter Datasheet: TIVM13610 Datasheet 

Touch Sensor Datasheet: Capacitive Touch Sensor 

6V to 3.3V Datasheet: LDO Datasheet 

FIT0522 H Bridge Motor Driver Datasheet: DRV8212 Datasheet 

Operating Voltage up to 11V, up to 4A output current 

Linear Actuator H Bridge Motor Driver Datasheet: DRV8220 Datasheet 

Operating Voltage up to 18V, up to 1.76A output current 




JLCPCB
