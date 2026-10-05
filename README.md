# BYU Racing SiC Traction Inverter (Capstone 2027)

A custom **80 kW silicon carbide traction inverter** for the BYU Racing FSAE Electric car, designed by Capstone Team 65 (2026–2027).

This repo is also a **book**. Every folder has a `README.md` that explains what is in it and why, and the chapters below walk you through the whole project in order. It is written for **next year's capstone team**: you should be able to build, repair, program and test the inverter from this repo alone.

<p align="center">
  <img src="power/switches/images/pcb-iso.png" alt="HV half-bridge board, 3D render" width="600">
  <br><em>One of the three HV half-bridge boards (first mock-up)</em>
</p>

## Inverter at a glance

| Spec | Value |
|---|---|
| Power | 80 kW continuous (FSAE limit) |
| DC bus | 600 V max, all HV parts rated ≥ 900 V |
| Current | 200 A max on HV components |
| Switches | Nexperia NSF017120T1A0-QHP 1200 V 17 mΩ SiC, 3 in parallel per switch, 18 total |
| Gate driver | TI UCC21750-Q1 with DESAT protection, one per parallel switch set |
| Controller | STM32, field-oriented control (FOC) with resolver feedback |
| Switching frequency | 20–50 kHz, configurable |
| Motor | EMRAX228 |

## Read the book

| # | Chapter | What you'll learn |
|---|---|---|
| 0 | [**Start here**](docs/start-here/README.md) | How to use this book, [project status](docs/start-here/status.md), [your first two weeks](docs/start-here/first-weeks.md), [deliverables](docs/start-here/deliverables.md) |
| 1 | [Overview](docs/overview/README.md) | Why we're replacing the Cascadia CM200DX, the team, the schedule |
| 2 | [Theory primer](docs/theory/README.md) | How an inverter works, [SiC MOSFETs](docs/theory/sic.md), [FOC & resolvers](docs/theory/foc.md) |
| 3 | [Requirements](docs/requirements/README.md) | [KSMs](docs/requirements/ksm.md), [requirements matrix](docs/requirements/matrix.md), [FSAE rules](docs/requirements/fsae-rules.md) |
| 4 | [Architecture](docs/architecture.md) | Three side-mounted HV boards, one LV board that clips in |
| 5 | [Power stage](power/README.md) | [Module vs discrete](power/module-vs-discrete.md), [switches](power/switches/README.md), [PCB & busbars](power/pcb-and-busbars.md), [calculations](power/calculations.md) |
| 6 | [Gate driver](power/gate_driver/README.md) | Why UCC21750-Q1, [the options](power/gate_driver/options.md), [the circuit](power/gate_driver/ucc21750-circuit.md) |
| 7 | [Controls](controls/README.md) | [Control board](controls/control_board/README.md), [firmware](controls/firmware/README.md), [resolver AFE](controls/resolver_afe/README.md) |
| 8 | [Mechanical & thermal](mechanical/README.md) | Cooling plates, enclosure, busbars |
| 9 | [Build & bring-up](docs/build-and-bringup.md) | Step-by-step first power-on |
| 10 | [Testing](docs/testing.md) | Double pulse, inductive load, motor |
| 11 | [Decisions](docs/decisions/README.md) | Every major choice and why, plus [design reviews](docs/decisions/reviews.md) |
| 12 | [Lessons & future work](docs/lessons-and-future-work.md) | What we'd do differently, open questions |
| — | [Reference](docs/reference/README.md) | Datasheets, [glossary](docs/reference/glossary.md), [BOM](docs/bom.md), [how to edit this book](docs/reference/contributing.md) |

## Repo map

```text
inverter_capstone_2027/
├── README.md                  ← you are here (book cover + table of contents)
├── docs/                      ← chapters that cover the whole inverter
│   ├── start-here/  overview/  theory/  requirements/  decisions/  reference/
│   ├── architecture.md  build-and-bringup.md  testing.md ...
│   └── templates/             ← copy these for test reports and decisions
├── power/                     ← HV power stage
│   ├── gate_driver/           ← UCC21750-Q1 design
│   └── switches/              ← SiC MOSFETs and the HV half-bridge board (KiCad)
├── controls/                  ← LV side
│   ├── control_board/         ← STM32 board (KiCad)
│   ├── firmware/              ← STM32 FOC firmware
│   └── resolver_afe/          ← resolver analog front end
│       ├── pcb/               ← KiCad
│       └── simulation/        ← LTspice
├── mechanical/                ← enclosure, cooling, busbars (CAD)
└── scripts/                   ← export_kicad.sh: regenerates schematic and PCB images
```

## Team

Rugby Taylor (lead, HV power stage) · Harrison Kirkham (systems, LV hardware) · Michael Kane (embedded firmware) · Ryan Huber (control firmware, test lead) · Austin Holt (LV hardware, sensors) · Isaac Walker (thermal, mechanical). See [Team & roles](docs/overview/team.md).
