[← Book home](../README.md)

# Decisions

One row per major decision, newest first. When you make a new one, add a row here and put the full reasoning on the subsystem page.

## Decision log

| Date       | Decision                                                              | Status                   | Why                                                            | Details                                                    |
| ---------- | --------------------------------------------------------------------- | ------------------------ | -------------------------------------------------------------- | ---------------------------------------------------------- |
| 2026-10    | Gate driver: UCC21750-Q1 (DESAT) over UCC21710-Q1 (OC) and UCC5880-Q1 | ✅ decided                | DESAT avoids a shunt; reviewers have used it; 5880 is overkill | [Gate driver](../power/gate_driver/README.md)              |
| 2026-10    | MCU: STM32                                                            | ✅ decided                | Team familiarity, used across the car; reviewers agreed        | [Controls](../controls/README.md)                          |
| 2026-10    | Cooling: off-the-shelf cooling plates                                 | ❓ exploring              | Design review suggestion; small DigiKey plates look right      | [Mechanical](../mechanical/README.md)                      |
| 2026-10    | Stay discrete instead of buying a half-bridge module                  | 🔁 revisit after testing | Modules cost over $3k; 60 MOSFETs already bought               | [Power stage](../power/README.md#module-vs-discrete)       |
| 2026-10    | Resolver: IC vs custom                                                | ❓ open                   | Reviewers 50/50; IC is an easier drop-in                       | [Controls](../controls/README.md#resolver-afe)             |
| 2026-09-30 | HV stage: discrete NSF017120T1A0-QHP, 3 parallel per switch           | ✅ decided                | Stock found, cost, modularity                                  | [Power stage](../power/README.md#module-vs-discrete)       |
| 2026-09-30 | 3 side-mounted HV PCBs, LV board clips in                             | ✅ decided                | Thermals, cost, modular in-house design                        | [Architecture](04-architecture.md)                         |
| 2026-09    | PCB: FR-4 with top-side-cooled MOSFETs                                | ✅ decided                | Cheap, thick dielectric, thick copper                          | [Power stage](../power/README.md#pcb-material-and-busbars) |
| —          | Busbars: soldered/bolted vs copper core vs SMT                        | ❓ open                   |                                                                | [Power stage](../power/README.md#pcb-material-and-busbars) |
| —          | DC link capacitors                                                    | ❓ open                   | **ADD DETAILS HERE**                                           |                                                            |
| —          | Gate driver bias supply                                               | ❓ open                   | **ADD DETAILS HERE**                                           | [Gate driver](../power/gate_driver/README.md)              |

## Design reviews

Outside reviewers are named by role only.

### Industry design review (2026-10)

| Topic | Feedback | What we did |
|---|---|---|
| Gate driver | Liked the UCC21750-Q1, which they've used. Recommended DESAT over OC (OC needs a shunt). They moved away from the UCC5880-Q1 because of circuit problems and called it overkill for a first design. | Chose UCC21750-Q1 |
| Gate driver layout | 10–20 mm from driver to MOSFET counts as "very close". Use planes for the isolated sides of the driver. | Layout rule |
| Cooling | Use off-the-shelf cooling plates. | Evaluating small DigiKey plates |
| MCU | STM32 is a good choice if the team knows it and uses it across the car. | Kept STM32 |
| Power stage | Buy an off-the-shelf Wolfspeed half-bridge module to lower schedule risk. | Declined on cost (over $3k). Faculty advisor expects we may revisit after testing. |
| Resolver | 50/50 between a resolver IC and a custom circuit. | Open |
| Testing | Do double pulse testing and three-phase inductive load testing. A 600 V, 5 A supply covers most inductive testing before the pack. | In [test plan](06-bring-up-and-testing.md) |

### ADD DETAILS HERE: next review

Copy this block for each review or sponsor meeting:

```markdown
### <Review name> (YYYY-MM-DD)

Attendees: <team members>; <reviewer roles>

| Topic | Feedback | What we did |
|---|---|---|
|  |  |  |
```
