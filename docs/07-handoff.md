[← Book home](../README.md)

# Handoff

For next year's capstone team: how to get started, what's left to deliver, and what we learned.

## Your first two weeks

- [ ] Get access to the team GitHub, Box folder and Discord
- [ ] Read this book's [Overview](01-overview.md), [Requirements](02-requirements.md), [Theory primer](03-theory.md) and [Architecture](04-architecture.md)
- [ ] Read the [Decisions](05-decisions.md). Note anything you disagree with.
- [ ] Install KiCad 10 and open the HV board. Find each MOSFET, gate driver and the DC bus.
- [ ] Install STM32CubeIDE (firmware roles)
- [ ] Skim the NSF017120T1A0-QHP and UCC21750-Q1 datasheets and the TI TIDM-02014 reference design
- [ ] Redo one calculation in [Power stage](../power/README.md#loss-and-sizing-calculations) yourself
- [ ] Pick an open item from the [status table](01-overview.md#current-status) and claim it

**ADD DETAILS HERE:** anything else a new member should do first (accounts, lab access, training).

## Deliverables tracker

From the executive summary. Tick items and link to where they live.

- [ ] KiCad projects for HV and LV boards, plus Gerbers, drill and pick-and-place files
- [ ] BOM with MPNs, suppliers, costs and approved alternates
- [ ] Firmware: FOC, resolver, protection, CAN, USB-C, build/flash instructions, CAN message definition file
- [ ] CAD (native and STEP) for enclosure, cooling, busbars, mounting
- [ ] Analyses: power loss, thermal/FEA, current vs. time curve, switching frequency justification, STM32 compute budget
- [ ] Test plans and results for every stage
- [ ] Assembly, installation and wiring guide
- [ ] Operation and service manual (troubleshooting, board replacement)
- [ ] HV safety procedures
- [ ] Inverter design tutorial and FOC tutorial
- [ ] Final requirements matrix with verification status
- [ ] Design review materials and meeting minutes
- [ ] Everything archived in the team Box folder

## Lessons learned

**ADD DETAILS HERE:** add a dated entry whenever something goes wrong or surprises you.

| Date | Lesson |
|---|---|
| 2026-09-30 | MOSFET stock decided the architecture. Check availability before designing around a part. |
| 2026-10 | Pick the protection scheme before the part. We switched from UCC21710 (OC) to UCC21750 (DESAT) because OC needs a shunt in the power path. |
| | |

## Open questions

- Resolver interface: IC or custom?
- Busbars: soldered/bolted, copper-core PCB, or SMT?
- Is a 48 MHz STM32 enough for FOC at 20–50 kHz?
- Should a later revision move to a half-bridge module once the discrete design is characterized?
- **ADD DETAILS HERE**

## Future work

**ADD DETAILS HERE:** what the next team should improve in revision 2.
