The control board is the board with the microcontroller for the inverter. The microcontroller that will be used for the inverter is the STM32G474RET6. This MCU is automotive grade. ADD MORE ABOUT WHY WE CHOSE THIS MCU AND WHY WE DIDN'T CHOSE OTHERS.

The control board needs to interface all of the other boards with the MCU. In order to do that, we need pinouts from all the boards that need to connect to the MCU. We need to know at least a little about the basic functionality of those board to make sure they are connected to the proper pins on the MCU. First this first version, there are only two other boards that will connect to the control board--the gate driver board and the resover board. More information about each of these boards is in their respective documentation sections. Let's break down the information for each of these boards that is relevant for designing the control board.  


Version 1:    

&nbsp;&nbsp;&nbsp;&nbsp; Gate Driver Board:  
- Create two PWM signals for each half bridge. This is 6 PWM signals in total for the gate driver board. Each PWM pair should be inverse of each other. The MCU has pairs of pins that have this specific functionality.
- Read in multiple signals that carry information about the state of the board. These signals include tempurature, ready status, fault status, and a reset signal. The tempurature signals requires analog read pins. The ready and fault signals require a digital read pins. The reset signals require digital write pins.
- Provide 5V, 12V, and ground.
- The control board will connect to the gate driver board with jumper wires. An image of the Gate Driver pinout configuration is pictured below:
    
<p> <img src="image.png" alt="Gate Driver Connector Pinout" width="600"> <p>

<br>

&nbsp;&nbsp;&nbsp;&nbsp; Resolver board:  
- Create an exitation PWM signal that will go into the resolver.
- Read in two signals--sine and cosine--from the resovlver which carry information about the motor angle. These signals require analog read pins.
- Provide 12V, 3.3V, and ground.
- The control board will connect to the resolver board with jumper wires. The pinout configuration is pictured below: 

<p> <img src="resolver_afe_connector_pinout.svg" alt="Gate Driver Connector Pinout" width="600"> <p>

<br>

&nbsp;&nbsp;&nbsp;&nbsp; Other General Requirements:
- The low voltage line on the car is 12V and our MCU requires 3.3V. We need to step 12V down to 3.3V.
- The board needs to have CAN communication as the main communication line on the car is a CAN line.

<br>
Given the requirements described above, we created a block diagram for the control board which is pictured below.  

<br>

<p> <img src="image-1.png" alt="Gate Driver Connector Pinout" width="600"> <p>