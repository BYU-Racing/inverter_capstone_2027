[← Book home](../README.md)

# Overview

## Why we're building it

BYU Racing currently runs a commercial **Cascadia Motion CM200DX** motor controller. It works, but:

- Its control software is hard to configure and modify.
- The manufacturer offers little support to low-volume customers like student teams.
- The hardware is proprietary. Opening it ends manufacturer support, so every hardware failure becomes a costly replacement instead of a repair.

## What we're building

A custom SiC MOSFET traction inverter for the full 80 kW FSAE power limit, in four parts:

1. **HV power stage boards**: SiC half bridges, gate drivers, DC link
2. **LV control board**: STM32 running FOC with resolver feedback, sensing, CAN, USB-C
3. **Enclosure and cooling**
4. **Firmware** to make it run

It will be validated in stages, from low-voltage bring-up to full power on the Emrax 228.

**The goal:** an inverter the team fully owns and understands. Failed boards get diagnosed and replaced at board level, firmware is open for future students to extend, and the knowledge stays with the team.

## Team

| Member | Role | Responsibilities |
|---|---|---|
| Rugby Taylor | Inverter lead, HV power stage | Architecture, HV PCB, MOSFET and gate driver selection, FSAE compliance |
| Harrison Kirkham | Systems, LV control hardware | Requirements traceability, LV board (STM32, isolation, sensing), documentation |
| Michael Kane | Embedded firmware, LV electronics | Firmware structure, sensing and protection circuits, CAN and USB-C |
| Ryan Huber | Control firmware, test lead | FOC and resolver firmware, test plans, test data |
| Austin Holt | HV conductors, mechanical | Busbars, enclosure CAD, mounting and HV interface |
| Isaac Walker | Thermal, documentation | Cooling, thermal and FEA analysis, sealing, meeting notes |

Tasks are assigned at the Tuesday team meeting. Weekly sponsor meetings review progress, and decisions are confirmed by email.

## Schedule

| Dates | Activities |
|---|---|
| Sep 30 – Oct 6 | Submit requirements. KSMs to sponsors. Check if 48 MHz STM32 is enough for FOC. Start 200 A current vs. time curve. |
| Oct 7 – Oct 13 | Shortlist MOSFETs and gate drivers. Resolver approach. Size DC link. Cooling, enclosure, busbar concepts. |
| Oct 14 – Oct 20 | Trade studies. 80 kW loss estimate and thermal model. 900 V clearance plan. LV block diagram. Firmware architecture. |
| Oct 21 – Oct 27 | Final concept and block diagram. Preliminary BOM. Test plan outline. CDR materials. |
| **Oct 28** | **Conceptual Design Review** |

**ADD DETAILS HERE:** milestones after CDR (detailed design review, board orders, first power-on, competition).

## Current status

*Last updated: **ADD DETAILS HERE** (date)*

| Area | Status | Notes |
|---|---|---|
| Requirements & KSMs | Submitted | Sponsor approval: **ADD DETAILS HERE** |
| MOSFET | ✅ Decided | NSF017120T1A0-QHP, ~60 purchased |
| HV board | 🛠️ First mock-up | Board order date: **ADD DETAILS HERE** |
| Gate driver | ✅ Decided | UCC21750-Q1. KiCad schematic still shows UCC21710 |
| Gate bias supply | ❓ Open | **ADD DETAILS HERE** |
| Busbars | ❓ Open | |
| DC link capacitors | ❓ Open | |
| Cooling | 🛠️ Exploring | Off-the-shelf cooling plates |
| Control board | ❓ Not started | |
| Resolver interface | ❓ Open | IC vs custom |
| Firmware | ❓ Not started | |
| Enclosure | ❓ Not started | |
| Testing | ❓ Not started | |
