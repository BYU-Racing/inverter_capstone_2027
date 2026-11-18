# Things to fix for V1

**Gate Driver:**
ISO-PSU footprint is wrong, too skinny
Add more thermal vias on iso psu
Remove mask on HV clearance areas
Make fet turn on and turn off have different delays
~~Either level shift, change MCU to 5V tolerant, or change to 3V3 gate driver~~
	~~Actively exploring options for 3V3 gate driver~~
		~~Infineon 6ED2231S12TXUMA1 looks cool, but is slow and wants to drive all 3 half-bridges at once~~
Change from 5V to 3V3 to power the gate driver
Add physical button to reset, since we still are very much in the prototyping stage

**Master Board:**
CAN not routed as diff pair
ext clk not on right pin
Change from 5V to gate driver to 3V3 to gate driver

**Resolver Board:**
Shrink some footprints, don't need 1206 22uF cap ect.