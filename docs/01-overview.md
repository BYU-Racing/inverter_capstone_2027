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
| Harrison Kirkham | LV control hardware, resolver AFE | LV board architecture, Resolver interface pcb and layout |
| Michael Kane | Embedded firmware, LV electronics | Firmware structure, LV board pcb schematics and layout |
| Ryan Huber | Gate driver hardware, test lead | Gate Driver circuitry and pcb layout, test plans, test data |
| Austin Holt | LV control hardware, sensor interface | LV board pcb schematics and layout, sensor selection and integration |
| Isaac Walker | Mechanical, Thermals | Cooling, thermal and FEA analysis, busbars, enclosure CAD, sealing, mounting |


## Schedule

### This has all been thrown out the window
Dr. Schultz, the EE department representative, has requested some changes.
Rather than following the normal capstone process, which is designed for ME projects, we are going to iterate fast and break things.
Week of October 19, we ordered initial boards for the resolver board, the HV board, the gate driver board, and the control board. We are planning to build these boards and test them with both high voltage and high power, then once we have a battery we can test both simultaneously.
I don't believe that we have quite updated our timeline to reflect these changes yet.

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
| Control board | 🛠️ In-progress | copy BMS design |
| Resolver interface | 🛠️ First mock-up | custom pcb designed |
| Firmware | ❓ Not started | |
| Enclosure | ❓ Not started | |
| Testing | ❓ Not started | |
