<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](../reference/glossary.md)

# Overview

This section explains the project's background, who is on the team, and the schedule.

- [Background & goals](background.md): why we are building our own inverter.
- [Team & roles](team.md): who owns what.
- [Schedule](schedule.md): milestones up to the next design review.

The project has four parts:

1. **HV power stage boards**: SiC MOSFET half bridges, gate drivers, DC link.
2. **LV control board**: STM32 running FOC with resolver feedback, sensing, CAN and USB-C.
3. **Enclosure and cooling**: waterproof case with a cooling loop.
4. **Software**: enough firmware to make the inverter run, then tune and extend.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Deliverables tracker](../start-here/deliverables.md) | [Background & goals](background.md) |
