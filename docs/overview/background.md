<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](../reference/glossary.md)

# Background & goals

## The problem

BYU Racing currently runs a commercial **Cascadia Motion CM200DX** motor controller. It works, but it has caused recurring problems:

- Its control software is hard to configure and modify.
- The manufacturer offers little support to low-volume customers like student teams.
- The hardware is proprietary. Opening the unit ends manufacturer support, so every hardware failure becomes a costly replacement and a schedule risk instead of a repair.

## What we are building

A custom SiC MOSFET traction inverter, designed for the full 80 kW FSAE power limit and validated in stages: low-voltage bring-up first, then full power on the team's ME1616 motor.

## Why it is worth it

- **Ownership.** The team fully owns and understands the hardware, firmware and documentation.
- **Serviceability.** A modular design means a failed gate driver, sensor or control board is diagnosed and replaced at board level.
- **Open firmware.** Future students can tune, update and extend the controller instead of working around a closed system.
- **Continuity.** Power electronics knowledge stays with the team as members graduate, and future teams iterate on a platform instead of starting over.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Overview](README.md) | [Team & roles](team.md) |
