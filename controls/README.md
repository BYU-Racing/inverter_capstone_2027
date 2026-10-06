[← Book home](../README.md)

# Controls

The low-voltage side: the STM32 control board, the firmware that runs field-oriented control, and the resolver interface that measures rotor angle. All of it is galvanically isolated from the tractive system (`LV-4`, KSM 12). New to FOC or resolvers? Read the [Theory primer](../docs/03-theory.md#foc-and-resolvers) first.

```mermaid
flowchart LR
  RES[Emrax 228<br/>resolver] -- sin / cos --> AFE[resolver_afe]
  AFE -- excitation --> RES
  AFE --> MCU
  subgraph CB[control_board]
    MCU[STM32<br/>firmware]
    CAN[CAN]
    USB[USB-C]
    SNS[V / I / T sensing]
  end
  MCU -- PWM x6 --> GD[Gate drivers<br/>on HV boards]
  GD -- FLT / RDY / temp --> MCU
  SNS --> MCU
  CAN <--> CAR[Vehicle CAN]
```

| Folder | What's in it | Status |
|---|---|---|
| `control_board/` | STM32 LV board (KiCad) | Not started |
| `firmware/` | STM32 firmware | Not started |
| `resolver_afe/` | Resolver front end: `pcb/` (KiCad), `simulation/` (LTspice) | Exploring |

## Control board

**STM32**, chosen because the team knows it and it's used across the rest of the car. Industry design reviewers agreed.

| Function | Requirement | Details |
|---|---|---|
| STM32 part and clock | `LV-1` | **ADD DETAILS HERE** (is 48 MHz enough?) |
| 6 PWM outputs to gate drivers | `LV-2` | Each driver also gets the other switch's PWM on IN− (hardware interlock) |
| Gate driver FLT / RDY / RST-EN | | FLT wire-ORed into the timer break input; RST/EN default off |
| MOSFET temperature | `LV-5` | From each UCC21750's APWM output |
| Phase current sensing | `LV-5` | Sensor part and phases sensed: **ADD DETAILS HERE** |
| DC bus voltage sensing | `HV-1`, `LV-5` | Method: **ADD DETAILS HERE** |
| CAN | `LV-3` | Transceiver: **ADD DETAILS HERE** |
| USB-C | `LV-3` | Programming and debug |
| GLV power input | | Voltage and regulator: **ADD DETAILS HERE** |

**Connector to HV boards (J4):**

| Pin | Signal | Direction | Notes |
|---|---|---|---|
| **ADD DETAILS HERE** | | | |

**ADD DETAILS HERE:** block diagram, schematic and render images once the board exists.

## Firmware

| Requirement | How |
|---|---|
| 80 kW power limit (`HV-5`) | Limit torque request using measured DC bus V × I |
| Configurable 20–50 kHz switching (`HV-6`, KSM 7) | Timer setting |
| FOC with resolver (`LV-2`, `LV-6`, KSM 9) | See [Theory primer](../docs/03-theory.md#field-oriented-control-in-one-page) |
| Bus over/under voltage protection (`HV-1`, KSM 8) | **ADD DETAILS HERE** |
| CAN and USB-C (`LV-3`, KSM 11) | **ADD DETAILS HERE** |
| Sensing reported over CAN (`LV-5`, KSM 10) | **ADD DETAILS HERE** |

**ADD DETAILS HERE:**
- Firmware architecture (bare metal or RTOS, interrupt structure, control loop rate)
- Toolchain and version (STM32CubeIDE?), and whether it uses ST's Motor Control SDK
- How to build and flash
- CAN message definitions (link the DBC file)
- STM32 compute budget

## Resolver AFE

The AFE drives the resolver's **excitation** winding and conditions the **sin** and **cos** return signals for the STM32 ADC.

```mermaid
flowchart LR
  GEN[Sine generation] --> AMP[Excitation amplifier] --> EXC[Resolver rotor winding]
  EXC -. coupling .-> SIN[sin winding] & COS[cos winding]
  SIN --> DA1[Diff amp + filter] --> ADC[STM32 ADC]
  COS --> DA2[Diff amp + filter] --> ADC
  ADC --> ANG[Demodulate,<br/>compute angle]
```

**Open decision: resolver IC or custom circuit.** Industry reviewers were 50/50.

| | Resolver-to-digital IC | Custom AFE + STM32 |
|---|---|---|
| Effort | Low, drop-in | Higher: analog design and firmware |
| Risk | Low | Higher |
| Cost | Higher | Lower |
| Candidates | **ADD DETAILS HERE** | |

| Resolver spec (from the Emrax 228 manual) | Value |
|---|---|
| Excitation frequency and amplitude | **ADD DETAILS HERE** |
| Transformation ratio | **ADD DETAILS HERE** |
| Pole pairs | **ADD DETAILS HERE** |
| Connector pinout | **ADD DETAILS HERE** |

**ADD DETAILS HERE:** the chosen approach, schematic and render images from `resolver_afe/pcb/`, and key waveforms from `resolver_afe/simulation/`.
