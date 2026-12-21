Pinout and Wiring Diagram
===================================

A pinout is a complete wiring diagram system that maps all electrical connections on the B2EMO robot. It shows which pins correspond to motors, encoders, sensors, serial interfaces, power rails, and pin headers in order to keep wiring correct and consistent. 

We chose this pin configuration based on the STM32F411RET6 documentation and the optimal distances between similar pins (aka the pins for one motor are optimially in a similar section). This pinout matters because it ensures correct wiring during assembly, prevents short circuits, and helps us debug code errors related to pins quickly. This also allows us to keep track of pins for driver objects.


STM32 Pinout 
--------
.. figure:: docs/source/photos/B2EMO Pinout.png
   :align: center
   :height: 500px

STM32 Wiring Diagram
--------
.. figure:: photos/B2EMOWiringDiagram.jpg
   :align: center
   :height: 500 px
