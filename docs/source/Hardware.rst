Hardware
=============

STM32F411RET6
----

For our MCU, we chose an STM32F411RET6. 



This microcontroller board comes with pins to configure as GPIO, timers, and many other purposes. Code is flashed through the USB to this microcontroller for easy programming updates. 

IMU
----

To track the position, heading, and velocity of B2EMO's head, we used a BMI270. The BMI270 is a 6-axis intertial measurement unit (IMU) to provide data on Romi orientation. The sensor can output raw data from the accelerometer and gyroscope, each in 3 axes. We used specifically the ______________ provided by the sensor since this data is not directly conveyed by the encoders _______________. We proved that the output of this value on the IMU was correct with physical testing on a jackstand that pivoted as needed ____________________--. This IMU heading value provides a better data set that is ________________. 
