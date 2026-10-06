<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](../docs/start-here/README.md) · [Decisions](../docs/decisions/README.md) · [Glossary](../docs/reference/glossary.md)

# PCB material & busbars

## Board material

| Option | Cost | Notes |
|---|---|---|
| **FR-4** | $5–10 | Cheap, poor thermal conductivity; can get very thick copper |
| Metal core | $25–50 | Copper on a thin dielectric over a metal base; thin dielectric adds parasitic capacitance |
| Ceramic | $$$ | Great thermal conductivity but expensive, and thin ceramic can add parasitic capacitance |

**Choice: FR-4 with top-side-cooled MOSFETs.** Sinking heat through the board (drain tab on the PCB) does not work well on FR-4, and ceramic is expensive. With heatsinks on top of the MOSFETs:

- we can use cheaper FR-4,
- a thicker dielectric means parasitic capacitance matters less,
- thick FR-4 copper layers reduce how many busbars we need.

## Busbar options (open)

1. **Copper busbars soldered or bolted to 2 oz FR-4**, butted against the MOSFET pins with extra solder.
2. **Copper-core PCB** with similar busbars butted against the pins.
3. **SMT busbars**: 4.5 oz copper PCB with small SMT busbars or solder over exposed copper pads.

> [!IMPORTANT]
> **TODO**
>
> Record the busbar decision and current-density / temperature-rise calculations here.

## LV board interface

The LV board clips into the side of each HV board. Connector choice and pin cycle rating to be documented.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [HV power board](switches/hv-board.md) | [Loss & sizing calculations](calculations.md) |
