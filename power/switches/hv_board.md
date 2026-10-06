<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../../docs/start-here/README.md) · [Decisions](../../docs/decisions/README.md) · [Glossary](../../docs/reference/glossary.md)

# HV power board

One half bridge per board, three boards per inverter. Each board carries the high side switch (Q13–Q15) and low side switch (Q16–Q18), three NSF017120T1A0-QHP each, plus the two gate drivers (U1, U2) and the connector (J4) that the LV board clips into.

> [!WARNING]
> **Mock-up revision**
>
> These images are from `HV_mosfets_V1`, the first mock-up. The gate driver footprints (U1, U2) are still the UCC21710; the design has moved to the UCC21750-Q1 ([why](../gate_driver/README.md)).

## 3D renders

![HV board, isometric 3D render](images/pcb-iso.png)

*Isometric view. The wide copper pours are DC+, the switch node (phase output) and DC−, with bolt holes for busbars.*

![HV board, top 3D render](images/pcb-top.png)

*Top view. High side MOSFETs Q13–Q15 (top row), low side Q16–Q18 (bottom row), gate drivers U1/U2 on the right, LV connector J4 on the right edge.*

## PCB layout

![HV board copper and silkscreen](images/pcb-layout.svg)

*Front and back copper, silkscreen and board outline.*

## Schematics

#### Power stage

![HV board power stage schematic](images/HV_mosfets_V1.svg)

#### Gate drivers

![HV board gate driver schematic](images/HV_mosfets_V1-Gate-Drivers.svg)

[📄 Download the full schematic (PDF)](images/HV_mosfets_V1-schematic.pdf)

## Design notes

- Top-side-cooled QDPAK MOSFETs: the heatsink sits on top, not through the FR-4 ([why](../pcb-and-busbars.md)).
- Each MOSFET gets its own gate resistors and Kelvin source return ([circuit](../gate_driver/ucc21750-circuit.md)).
- Keep the gate drivers within 10–20 mm of the MOSFETs and use planes on the isolated side.

> [!IMPORTANT]
> **TODO**
>
> - Stackup, copper weight and 900 V clearance/creepage plan (`HV-3`)
> - Busbar attachment once decided
> - Photos of the assembled board

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [MOSFET selection](README.md) | [PCB material & busbars](../pcb-and-busbars.md) |
