Printed Circuit Board Design 
===================================

Design Requirements
--------

The STM32F411RET6 provides 3 I2C interfaces, 1 of which is necessary for our IMU. Its 11 timers are capable of PWM and quadrature encoder input, which are necessary for our motors, encoders, actuator, and LEDs. The 100MHz core, 512KB of flash, and 128KB of SRAM are sufficient for our robot’s tasks of reading the IMU, commanding the motors and motor drivers, reading the encoders, controlling the LEDs, and reading the touch sensor. 

The selected package for our MCU is LQFP-64. This package provides visible leads for solder joint inspection. Space is not at enough of a premium in our project to necessitate the increased complexity of other non-LQFP packages. 64 pins is adequate for the components we included in the project design, but we could've made do with a lower pin count like the LQFP-48.


Initial PCB Design
--------

To design our printed circuit board (PCB), we first started with our MCU and pinout. As part of this MCU, we added a reset switch for the circuit. A pin header was added on the right to connect the MCU to VDD, ground, and the clock.  

Next, we included three capacitive touch pad devices to allow for user interface. These touch pad chips connect to exposed metal pads on the board that we soldered wires to. These wires were then soldered to pieces of copper foil tape that adhere to the head of the robot for the user to touch in order to actuate the B2EMO robot in three different ways. A way this system could have been improved would be to add small, surface mounted LEDs next to each touch sensor to indicate when it is on. This would have made testing their operation easier, since we had to probe the small pins with a multimeter instead.

Next was the inertial measurement unit. As per the data sheet, the SCL and SDA pins are connected to the MCU with pull up resistors, and pins 8 and 5 (VDD and VDDIO, respectively) have decoupling capacitors with a value of 100nF. All decoupling capacitors on the board were placed physically close to their respective pins to reduce stray inductance and voltage drop. Our group experienced no known problems related to voltage drop or ripple during operation.

For the lighting section of the PCB, we chose to use five RGB LEDs to form a ring-like eye for the robot. These LEDs show the motion state of the robot. Each LED pin input takes 20 mA, with a peak of 80 mA. The maximum output of the GPIO pins on the STM32 is 25 mA, so we implemented a MOSFET for each color to control the multiple LEDs. The LEDs are powered off VDD, not powered from the microcontroller itself, but the microcontroller will still control when the LEDs are on or off by sending a high signal to the MOSFET's gate pin. In our design, there is one transistor for each color, which means that all five LEDs must have the same color. Controlling the individual RGB value of each individual LED would have required a more complicated setup that we did not think was justified. The MCU pins we assigned to the LEDs allow for PWM control, meaning that any combination of red, green, and blue can be utilized with varying duty cycles.  

.. figure:: photos/FusionBoard.jpg
   :align: center
   :height: 500px

PCB Schematic
--------
.. figure:: photos/B2EMOSchematic.jpg
   :align: center
   :height: 500px

.. figure:: photos/B2EMOSchematic2.jpg
   :align: center
   :height: 500px


Assembly Choices
--------

Our group decided to do a combination of out sourced assembly and in-lab assembly. The board and the majority of the components were purchased through JLCPCB, and additional components that were reasonable to hand-solder and decrease cost were purchased through Amazon. All surface mounted components were bought assembled, but pin headers, JST connectors, and the USB port was hand soldered by us in the Mechatronics lab. The majority of the design is be 3D printed, and additional mechanical components, such as the linear actuator and motors, were purchased through Amazon and DigiKey. All parts and packages selected are feasible because they are all in stock (around 1000 or more in stock for each component), and they all fit within the scope of the chosen MCU. The chosen MCU was based on our needs for the project, which helped us choose the correct secondary components such as the crystal.

For the board settings, our team decided on the recommended four layer 1.6 mm board with components only on the top side of the board. This allows for ease of assembly, which reduces cost and makes it easier for us to assemble our own components. The top and bottom layers were used for all traces, while the 2nd layer was ground and the 3rd was VDD. These inner two layers allowed for more simple traces using vias as compared to a two layer board while also enhancing heat transfer away from power components. We included copper pours with vias around our voltage regulators to keep those components as cool as possible.

.. figure:: photos/UnwiredBoard.jpg
   :align: center
   :height: 500px

Mechanical Constraints
--------

For the integration of our PCB to the mechanical design, there is an internal mounting plate on the head of B2EMO. Based on this contraint, the board was designed to be 3" x 3"; this is more than enough room for our components with at least 1.5 inches of clearance in height and 0.5 inches in width and length. We placed 4 clearance holes for M2.5 screws on the corners of the board and attached it to the mounting plate using standoffs, allowing the board to sit slightly above the plate. We filleted the corners of the board to make handling of it more comfortable.


Bring up and Operation
--------

Getting our board operational after receiving it from JLCPCB went smoothly overall with one major hurdle. We powered our board with 12V from the power supply to our XT30 connector. 12V reached our buck converter input as expected and its output and the LDO input read 6V as expected. The LDO output to the VDD plane was supposed to be 3.3V but was instead ~5.3V. Our LDO was not working as expected because its GND and input pins were switched from the intended position. The pins were correctly connected in our Fusion file, but an older version must have been submitted to JLCPCB that did not have this fix. To fix this, we desoldered and rotated our LDO so that its input pin would lie on the correct pad. Then, we soldered a piece of wire from the GND pad to the GND pin of the chip. This solved the issue completely and the STM32 was fortunately not fried from receiving 5.3V. 

After this, getting the motors, actuator, lights, and sensors working was quite straightforward. We did have to assemble the female JST connectors for our motors manually since our motor wires did not come with them assembled. This was a bit of a pain, but we managed to get it all wired properly.

.. figure:: photos/WiredBoard.jpg
   :align: center
   :height: 500px
