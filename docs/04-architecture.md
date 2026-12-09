[← Book home](../README.md)

# Architecture

## Physical layout

The HV power stage is split across **three HV PCBs mounted on their sides**, one per phase. The **LV control board clips into the sides of all three**. We chose this for thermal performance, cost, and a modular in-house design (see [Decisions](05-decisions.md)).

Each HV board is one half bridge: a high-side and a low-side switch, each made of **3 × NSF017120T1A0-QHP** in parallel, each switch driven by its own **UCC21750-Q1** isolated gate driver.

<p align="center">
  <img src="../power/switches/imagesV1/pcb-iso.png" width="480" alt="One HV half-bridge board">
  <br><em>One HV half-bridge board (first mock-up)</em>
</p>

**ADD DETAILS HERE:** render or photo of the full assembly (three HV boards with the LV board clipped in, cooling plates, enclosure).

## Block diagram

```mermaid
flowchart LR
  BAT[(Accumulator<br/>≤ 600 VDC)] --> DCL[DC link<br/>capacitors]
  DCL --> U[HV board U]
  DCL --> V[HV board V]
  DCL --> W[HV board W]
  U --> M((Emrax 228))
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

Everything on the LV board is galvanically isolated from the tractive system (`LV-4`, KSM 12). The barrier is crossed only by:

- the gate drivers (isolation inside the UCC21750-Q1),
- an isolated bias supply for each gate driver,
- isolated voltage, current and temperature sensing.

## Interfaces

| Interface                 | Between                   | Details                                                                         |
| ------------------------- | ------------------------- | ------------------------------------------------------------------------------- |
| DC input                  | Accumulator → DC link     | Connector / busbar: **ADD DETAILS HERE**                                        |
| Phase outputs             | HV boards → Emrax 228     | Connector / lug: **ADD DETAILS HERE**                                           |
| HV board ↔ LV board       | STM32 → Gate Driver       | Standard 2\*7 header, 14 pin.![HV Board ICD](images/LV-HV_Interface_Pinout.svg) |
| Resolver                  | Emrax 228 → LV board      | Connector and pinout: **ADD DETAILS HERE**                                      |
| Vehicle CAN and GLV power | Car → LV board            | Connector, GLV voltage: **ADD DETAILS HERE**                                    |
| Coolant                   | Car loop → cooling plates | Fittings: **ADD DETAILS HERE**                                                  |
