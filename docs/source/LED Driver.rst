LED Driver
===================================

The LED driver controls the robot's RGB BED. An RGB LED contains separate red, green, and blue light-emotting elements. By adjusting the brightness of each color, the robot can display different colors for visual feedback. 

The driver is written in C++ and provides an interface for setting the red, green, and blue color values. The STM32 generates the signals used to control the LED channels. 

How the LED Is Controlled
--------------------------

Each color channel is controlled using pulse-width modulation (PWM). Changing the duty cycle changes the apparent brightness of an LED channel. A lower duty cycle produces a dimmer channel, which a higher duty cycle produces a brighter channel. 

The three color channels can be adjusted independently. This allows for unique color combinations for each setting. The exact color depends on the LED and the relative brightness of each channel. 

LED Driver Header Code
---------------------------


.. literalinclude:: code/LED.h
   :language: cpp
   :linenos:


LED Driver Source Code
-----------------------

.. literalinclude:: code/LED.cpp
   :language: cpp
   :linenos:
