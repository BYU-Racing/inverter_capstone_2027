# Design Decisions Taken
STM32G474RET6 was the MCU we ebded up going for we had other option and even looked into STM cheaps that are AQ-100 but the cheap we found was way over kill for the project and we ended up using this since its designed for motor control.
We also decided to move away from hall effect current sensors to shunt resisters as they are faster 
for our initial board we are going to be using both.

We put the inverter inputs in a separate file as extern atomic variables so that files could read/write to them without worrying about parallel problems and locks.


> ## STEPS TO BRING THE BOARD UP
> ### Order to bring it up
> - Scope the excitation output. Confirm a clean sine at the right frequency and amplitude.
> - Scope the SIN/COS inputs at the ADC pins while turning the shaft by hand. You should see the carrier’s amplitude swell and shrink.
> - Find the trigger delay that maximizes the amplitude.
> - Print s_raw and c_raw while turning slowly. They should trace a circle (plot one against the other, an XY plot).
> - Check the angle counts smoothly 0 to 2^32 per turn, with no jumps.
> - Calibrate offsets and gains. An off-center or oval circle means DC offset or gain mismatch, which causes angle error twice per turn. Record the min and max of each channel over a full rotation and correct for them.
> - Do the angle offset to the rotor magnets in your locked-rotor test.


## Changes to Make on 2nd Board
> RCC_OSC32_IN (Pin 3) is for LSE oscillator, we need RCC_OSC_IN (Pin 5) for the high speed. 
