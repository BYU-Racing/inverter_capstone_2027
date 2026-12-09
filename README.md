# BYU Racing SiC Traction Inverter (Capstone 2027)

A custom **80 kW silicon carbide traction inverter** for the BYU Racing FSAE Electric car, designed by Capstone Team 65 (2026–2027).

This repo doubles as a **book** for next year's capstone team. Read the chapters in order, or jump to a subsystem folder. Each folder's `README.md` explains what's in it.

## [Issues W/ V0 Boards](docs/V0_board_issues.md)


> [!NOTE]
> Anything marked **ADD DETAILS HERE** is a spot where the team still needs to fill in real data. Search the repo for that phrase to find them all.

<p align="center">
  <img src="power/switches/imagesV1/pcb-iso.png" alt="HV half-bridge board, 3D render" width="600">
  <br><em>One of the three HV half-bridge boards (first mock-up)</em>
</p>

## At a glance

| Spec | Value |
|---|---|
| Power | 80 kW continuous (FSAE limit) |
| DC bus | 600 V max, all HV parts rated ≥ 900 V |
| Current | 200 A max on HV components |
| Switches | Nexperia NSF017120T1A0-QHP 1200 V 17 mΩ SiC, 3 in parallel per switch, 18 total |
| Gate driver | TI UCC21750-Q1 with DESAT protection, one per switch |
| Controller | STM32 (part: STM32G474RET6), FOC with resolver feedback |
| Switching frequency | 20–50 kHz, configurable |
| Motor | Emrax 228 MV|

## Chapters

| Chapter                                               | What's in it                                                              |
| ----------------------------------------------------- | ------------------------------------------------------------------------- |
| [Overview](docs/01-overview.md)                       | Why we're building it, team, schedule, current status                     |
| [Requirements](docs/02-requirements.md)               | KSMs, requirements matrix, FSAE rules                                     |
| [Theory primer](docs/03-theory.md)                    | How an inverter, SiC MOSFETs, FOC and resolvers work                      |
| [Architecture](docs/04-architecture.md)               | How the boards fit together                                               |
| [Power stage](power/README.md)                        | Module vs discrete, PCB & busbars, loss calculations                      |
| [Switches & HV board](power/switches/README.md)       | MOSFETs, board renders and schematics                                     |
| [Gate driver](power/gate_driver/README.md)            | Why UCC21750-Q1, and the [circuit](power/gate_driver/ucc21750-circuit.md) |
| [Controls](controls/README.md)                        | Control board, firmware, resolver AFE                                     |
| [Mechanical & thermal](mechanical/README.md)          | Cooling, enclosure, busbars                                               |
| [Decisions](docs/05-decisions.md)                     | Every major choice and why, design review notes                           |
| [Bring-up & testing](docs/06-bring-up-and-testing.md) | First power-on through full power                                         |
| [Handoff](docs/07-handoff.md)                         | First two weeks, deliverables, lessons, open questions                    |
| [Reference](docs/08-reference.md)                     | Datasheets, BOM, glossary, how to edit this book                          |

## Repo map

```text
inverter_capstone_2027/
├── README.md            ← you are here
├── docs/                ← chapters that cover the whole inverter (01–08)
├── power/               ← HV power stage
│   ├── gate_driver/
│   └── switches/        ← HV half-bridge board (KiCad) + images/
├── controls/            ← control_board/, firmware/, resolver_afe/ (pcb/, simulation/)
├── mechanical/          ← enclosure, cooling, busbar CAD
└── scripts/             ← export_kicad.sh regenerates board images
```
## Branch Naming

Include your name or GitHub username in each branch name:

`<type>/<contributor>/<description>`

Use lowercase letters and hyphens to separate words. Use the same
contributor name consistently across your branches.

| Prefix | Purpose | Example |
|--------|---------|---------|
| `feature/` | New functionality | `feature/michael/adc-trigger` |
| `fix/` | Bug fixes | `fix/michael/pwm-timing` |
| `test/` | Tests and validation support | `test/michael/park-transform` |
| `docs/` | Documentation changes | `docs/michael/software-architecture` |

Replace `michael` with your own name or GitHub username.

Create a separate branch for each task rather than keeping all your
work in one personal branch. For work shared by multiple contributors,
use `team` in the contributor field, such as `feature/team/foc-integration`.
