<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](start-here/README.md) · [Decisions](decisions/README.md) · [Glossary](reference/glossary.md)

# System architecture

## Physical layout

The HV power stage is split across **three HV PCBs mounted on their sides**, one per phase. The **LV control board clips into the sides of all three** HV boards. This was chosen for thermal performance, cost, and a modular in-house design (see [decision log](decisions/README.md)).

Each HV board is one half bridge: a high-side and a low-side switch, each made of **3 × NSF017120T1A0-QHP** in parallel, each switch driven by its own **UCC21750-Q1** isolated gate driver.

## Block diagram

```mermaid
flowchart LR
  BAT[(Accumulator<br/>≤ 600 VDC)] --> DCL[DC link<br/>capacitors]
  DCL --> U[HV board U<br/>half bridge]
  DCL --> V[HV board V<br/>half bridge]
  DCL --> W[HV board W<br/>half bridge]
  U --> M((Emrax228<br/>motor))
  V --> M
  W --> M
  M -. resolver .-> LV
  subgraph LV[LV control board, isolated]
    MCU[STM32<br/>FOC]
    CAN[CAN]
    USB[USB-C]
  end
  MCU == PWM via isolated<br/>gate drivers ==> U
  MCU ==> V
  MCU ==> W
  U -. I, V, T sense .-> MCU
  CAN <--> VEH[Vehicle CAN]
```

## Isolation boundary

Everything on the LV board is galvanically isolated from the tractive system (`LV-4`, KSM 12). The isolation barrier is crossed only by:

- the gate drivers (reinforced isolation inside the UCC21750-Q1),
- isolated bias supplies for each gate driver,
- isolated voltage, current and temperature sensing.

![One HV half-bridge board](../power/switches/images/pcb-iso.png)

*One of the three HV half-bridge boards (first mock-up). More on the [HV board](../power/switches/hv-board.md) page.*

> [!IMPORTANT]
> **TODO**
>
> Add a render of the full assembly: three HV boards with the LV board clipped in.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [FSAE rules that drive the design](requirements/fsae-rules.md) | [Power stage](../power/README.md) |
