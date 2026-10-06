<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../../docs/start-here/README.md) · [Decisions](../../docs/decisions/README.md) · [Glossary](../../docs/reference/glossary.md)

# Control board

The LV control board carries the STM32 and everything the inverter needs on the low-voltage side. It clips into the side of all three HV boards.

> [!NOTE]
> **Status: not started.** This page lists what the board needs so the design can start from the requirements.

## What it has to do

| Function | Requirement | Notes |
|---|---|---|
| STM32 microcontroller | `LV-1` | Part TBD. Needs advanced-control timers with complementary PWM and dead time, fast ADCs, CAN-FD |
| 6 PWM outputs to gate drivers | `LV-2` | One per switch; route IN+/IN− so each driver also gets the other switch's PWM (hardware interlock) |
| Gate driver status inputs | | FLT and RDY from each UCC21750; wire-OR FLT into the timer's break input so faults kill PWM in hardware |
| Gate driver enable | | RST/EN to each driver, default off |
| MOSFET temperature | `LV-5` | UCC21750 APWM output, one per switch |
| Phase current sensing | `LV-5` | Isolated sensors (e.g. Hall-effect) on at least two phases |
| DC bus voltage sensing | `HV-1`, `LV-5` | Isolated measurement; drives over/under voltage shutdown (KSM 8) |
| Resolver interface | `LV-6` | See [`resolver_afe/`](../resolver_afe/README.md) |
| CAN | `LV-3` | To the vehicle network |
| USB-C | `LV-3` | Programming and debug |
| Isolation | `LV-4` | Galvanic isolation from HV everywhere it crosses to the HV boards |

## Interface to the HV boards

Each HV board connects through a clip-in connector (J4 on the [HV board](../../power/switches/hv-board.md)). Document the pinout here once it's fixed.

| Pin | Signal | Direction | Notes |
|---|---|---|---|
| | | | |

## In this folder

| Path | What's in it |
|---|---|
| `kicad/` | KiCad project (to be created) |
| `images/` | Renders and schematic exports |

> [!IMPORTANT]
> **TODO**
>
> - Choose the STM32 part and do the compute budget for FOC at 20–50 kHz
> - Block diagram and isolation architecture (due before CDR, Oct 28)
> - Connector pinout to HV boards

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Controls](../README.md) | [Firmware](../firmware/README.md) |
