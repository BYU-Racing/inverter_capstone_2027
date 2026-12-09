[← Book home](../../README.md) · [Power stage](../README.md)

# Gate driver

**Chosen part:** TI **UCC21750-Q1** (UCC21750QDWRQ1). One per switch, six total, each with its own isolated bias supply.

The full pin-by-pin circuit is in **[ucc21750-circuit.md](ucc21750-circuit.md)**.

![Gate Driver Board, top view](images/pcb-top.png)

## Why UCC21750-Q1

- **DESAT instead of OC.** The UCC21710-Q1 and UCC21750-Q1 are the same except the 21710 has an OC pin and the 21750 has a DESAT pin. OC needs a shunt resistor in the 200 A power path; DESAT senses the drain voltage directly. Industry design reviewers recommended DESAT.
- **Proven.** The reviewers have used this exact part.
- **Not overkill.** The UCC5880-Q1 was also considered. The reviewers moved away from it due to circuit problems and called it overkill for a first design.

## Options compared

| | UCC21710-Q1 | **UCC21750-Q1** | Infineon 1ED3491MU12M | ST STGAP2SiCSA | UCC5880-Q1 |
|---|---|---|---|---|---|
| Peak current | ±10 A | ±10 A | ~9 A | 4 A | 20 A |
| Short-circuit protection | OC pin | **DESAT built in** | DESAT, adjustable | none | DESAT + shunt, SPI |
| Isolated temperature sense | yes (APWM) | yes (APWM) | no | no | yes (ADC) |
| Automotive (AEC-Q100) | yes | yes | no | yes | yes |
| Configuration | pins | pins | resistors | pins | SPI |
| Difficulty | medium | **low–medium** | medium | low, but protection elsewhere | high |

## What the driver has to do

From the MOSFET datasheet, with 3 devices in parallel:

- **Rails:** +18 V on / −5 V off
- **Gate charge:** ≈ 590 nC per switch, so a ~10 A class driver
- **Gate drive power:** ≈ 0.27 W per switch at 20 kHz, 0.54 W at 40 kHz
- **Short-circuit protection:** detect and soft turn-off in about 2 µs
- **Isolation:** reinforced, 1200 V class

## Layout rules (from design review)

- 10–20 mm from driver to MOSFET counts as "very close".
- Use planes on the isolated sides of the driver.
- Keep each MOSFET's gate loop small and identical across the three devices.

## Still to decide

| Item | Status |
|---|---|
| Isolated bias supply part (UCC14240-Q1, UCC14341-Q1, or a module) | **ADD DETAILS HERE** |
| DESAT diode part and measured trip point | **ADD DETAILS HERE** |
| Final RON / ROFF after bench tuning | **ADD DETAILS HERE** |
| KiCad schematic updated from UCC21710 to UCC21750 | **ADD DETAILS HERE** |


## Gate driver trace vs planes:
Phase velocity in a material is c/sqrt(e_r). Since the relative permittivity of FR4 is about 4.4, an electron will travel at 143*10^6 meters per second.
On V2 preliminary, our gate traces were about 40mm, and our kelvin source traces were about 48mm.
Assuming 90mm total, this means that the max turn on delay we can introduce is about 630 pico seconds.
The mosfet datasheet shows about 40ns of turn on delay. The graph in the datasheet shows a turn on delay slope of about 7 ns per ohm near our 5 ohm resistor values, so a 5 ohm 0.2% resisor couldn't possibly add more delay than our changed signal path.

This means that we can probably get away with using planes instead of traces to connect gate and kelvin source between gate driver and connectors.


Additionally, given this slope we likely want to use 0.1% resistors because 1% resistors have introduce variation of +- 4.5ns, which is ~10% of the total delay time. If we double the price of the resistor from like 2 cents to 4 cents dependent on specific package, we can get 0.1% resisotrs, which will only introduce 450ps of delay. This is ~1% of our total delay, which is something we are much more comfortable with.
