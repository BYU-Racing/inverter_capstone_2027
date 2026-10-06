<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](../reference/glossary.md)

# SiC MOSFETs & paralleling

## Why silicon carbide

Silicon carbide (SiC) MOSFETs block high voltage with a much thinner, lower-resistance drift region than silicon. Compared with the silicon IGBTs in older inverters (including many commercial controllers):

- **Lower switching loss.** No IGBT tail current, so higher switching frequencies are practical.
- **No knee voltage.** A MOSFET conducts like a resistor, so light-load efficiency is much better than an IGBT's fixed ~1.5–2 V drop.
- **Reverse conduction through the channel.** Turning the MOSFET on while current flows backward (synchronous rectification) avoids the body diode, which on our part has a high drop (≈ 4.4 V).
- **High temperature.** Rated to 175 °C junction.

The trade-offs: very fast edges (tens of V/ns) make layout, gate drive and EMI harder; gate voltage limits are tight (−10/+22 V on our part); and short-circuit withstand time is short (a few µs), so protection must be fast.

## Gate drive basics

The gate is a capacitor. To turn on you charge it to +18 V; to turn off you pull it to −5 V. The negative off voltage keeps the MOSFET off when the other switch's fast edge couples charge into the gate through the Miller capacitance.

- **Gate resistors** set how fast the gate charges, which sets the switching speed: faster means lower loss but more overshoot and EMI.
- **Kelvin source**: our MOSFET has a separate source pin used only for the gate return. Without it, the voltage across the power source lead's inductance ($L \cdot di/dt$) would subtract from the gate voltage during switching.

## Paralleling three MOSFETs

One device isn't enough for 200 A, so each switch is three in parallel. Current must share well:

- **Static sharing** (while on): SiC RDS(on) increases with temperature, so a hotter device carries less current. This is self-balancing.
- **Dynamic sharing** (during switching): depends on threshold voltage spread and on layout. A device with a shorter power or gate loop switches first and takes more of the switching energy.

What that means for layout:

- Make the three power loops (DC link → high side → low side → DC link) as **symmetric** as possible.
- Give **each device its own gate resistor** (on and off) and its own Kelvin source return, as on the [UCC21750 circuit](../../power/gate_driver/ucc21750-circuit.md) page.
- Keep the gate driver close (10–20 mm) and route gate and Kelvin return as a tight pair.

## Short-circuit protection (DESAT)

When a MOSFET is on, its drain-source voltage is small (current × RDS(on)). If the leg shorts, current rises until the device leaves its linear region and VDS jumps up. The gate driver's **DESAT** pin watches VDS through a high-voltage diode. Above a threshold (9.15 V for the UCC21750) after a blanking time, the driver performs a **soft turn-off** (slow, to limit overshoot) and reports a fault. This must happen within the device's short-circuit withstand time.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Theory primer: how a traction inverter works](README.md) | [FOC & resolvers](foc.md) |
