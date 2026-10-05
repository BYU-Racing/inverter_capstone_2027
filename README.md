# BYU Racing SiC Traction Inverter (Capstone 2027)

A custom **80 kW silicon carbide traction inverter** for the BYU Racing FSAE Electric car, designed by Capstone Team 65 (2026–2027).

This repo is also a **book**. Every folder has a `README.md` that explains what is in it and why, and the chapters below walk you through the whole project in order. It is written for **next year's capstone team**: you should be able to build, repair, program and test the inverter from this repo alone.

<p align="center">
  <img src="power/switches/images/PE_halfbridge.png" alt="HV half-bridge board, 3D render" width="600">
  <br><em>Final half-bridge test from Power Electronics Course (first mock-up)</em>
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
| 1 | [Overview](docs/overview/README.md) | Why build an inverter, the project at a glance, project status |
| 2 | [Inverter Theory](docs/theory/README.md) | How an inverter works, [SiC MOSFETs](docs/theory/sic.md), [FOC & resolvers](docs/theory/foc.md) |
| 3 | [Architecture](docs/architecture.md) | Three side-mounted HV boards, one LV board that clips in |
| 4 | [Power stage](power/README.md) | [Module vs discrete](power/switches/module-vs-discrete.md), [switches](power/switches/README.md), [power PCB](power/pcb/README.md), [calculations](power/calculations.md) |
| 5 | [Gate driver](power/gate_driver/README.md) | [options for gate drivers](power/gate_driver/options.md), [circuitry](power/gate_driver/V1_circuit.md) |
| 6 | [Controls](controls/README.md) | [Control board](controls/control_board/README.md), [firmware](controls/firmware/README.md), [resolver AFE](controls/resolver_afe/README.md) |
| 7 | [Mechanical & thermal](mechanical/README.md) | [Cooling plates](mechanical/cooling/README.md), [enclosure](mechanical/enclosure/README.md), [busbars](mechanical/busbars/README.md) |
| 8 | [Testing](docs/testing.md) | Double pulse, inductive load, motor |
| 9 | [Major Design decisions](docs/decisions/README.md) | Every major choice and why, plus [design reviews](docs/decisions/reviews.md) |
| 10 | [Lessons & future work](docs/lessons-and-future-work.md) | What we'd do differently, open questions |
| — | [Reference](docs/reference/README.md) | [Datasheets](docs/reference/datasheets.md), [BOM](docs/reference/bom.md), [how to edit this book](docs/reference/contributing.md) |

## Repo map

```text
inverter_capstone_2027/
├── README.md                  ← you are here (book cover + table of contents)
├── docs/                      ← chapters that cover the whole inverter
│   ├── overview/  theory/  requirements/  decisions/  reference/
│   ├── architecture.md  lessons-and-future-work.md  testing.md
├── power/                     ← HV power stage
│   └── switches/              ← what the MOSFET switching entails
│   └── pcb/                   ← SiC MOSFETs and the HV half-bridge boards (KiCad)
│   ├── gate_driver/           ← V1 design
│       ├── options.md  V1_circuit.md
├── controls/                  ← LV side
│   ├── control_board/         ← STM32 board (KiCad)
│   ├── firmware/              ← STM32 FOC firmware
│   └── resolver_afe/          ← resolver analog front end
│       ├── pcb/               ← KiCad
│       └── simulation/        ← LTspice
├── mechanical/                ← enclosure, cooling, busbars (CAD)
│   ├── busbars/               ← high current path busbar design
│   ├── cooling/               ← cooling plate selection and design
│   ├── enclosure/             ← full package enclosure and waterproofing
└── scripts/                   ← export_kicad.sh: regenerates schematic and PCB images
```

## Team

Rugby Taylor (lead, HV power stage) · Harrison Kirkham (systems, LV hardware) · Michael Kane (embedded firmware) · Ryan Huber (control firmware, test lead) · Austin Holt (LV hardware, sensors) · Isaac Walker (thermal, mechanical). See [Team & roles](docs/overview/team.md).
