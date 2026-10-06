<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](../docs/start-here/README.md) · [Decisions](../docs/decisions/README.md) · [Glossary](../docs/reference/glossary.md)

# Power stage

The power stage turns the DC bus into three-phase AC. It is the most safety-critical and thermally stressed part of the inverter.

![HV board, top view](switches/images/pcb-top.png)

## How it's built

- **Three HV boards**, one per phase, mounted on their sides. Each is one half bridge.
- Each half bridge has a high side and low side **switch**, and each switch is **3 × NSF017120T1A0-QHP** SiC MOSFETs in parallel (18 total).
- Each switch has its own **UCC21750-Q1** isolated gate driver (6 total) with its own isolated bias supply.
- The LV control board clips into the side of all three boards.

## In this folder

| Folder / page | What's in it |
|---|---|
| [`switches/`](switches/README.md) | MOSFET selection and the HV half-bridge board: KiCad project, [renders and schematics](switches/hv-board.md) |
| [`gate_driver/`](gate_driver/README.md) | Gate driver choice, [trade study](gate_driver/options.md) and [reference circuit](gate_driver/ucc21750-circuit.md) |
| [Module vs discrete](module-vs-discrete.md) | Why we build our own MOSFET stage instead of buying a module |
| [PCB & busbars](pcb-and-busbars.md) | Board material, top-side cooling, busbar options |
| [Loss & sizing calculations](calculations.md) | Conduction and switching loss, junction temperature, DC link ripple |

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [System architecture](../docs/architecture.md) | [Module vs discrete](module-vs-discrete.md) |
