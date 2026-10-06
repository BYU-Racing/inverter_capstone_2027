<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](../docs/start-here/README.md) · [Decisions](../docs/decisions/README.md) · [Glossary](../docs/reference/glossary.md)

# Controls

Everything on the low-voltage side: the STM32 control board, the firmware that runs field-oriented control, and the resolver interface that tells it where the rotor is. All of it is galvanically isolated from the tractive system (`LV-4`, KSM 12).

```mermaid
flowchart LR
  RES[Motor resolver] -- sin / cos --> AFE[resolver_afe]
  AFE -- excitation --> RES
  AFE --> MCU
  subgraph CB[control_board]
    MCU[STM32<br/>FOC firmware]
    CAN[CAN]
    USB[USB-C]
    SNS[V / I / T sensing]
  end
  MCU -- PWM x6 --> GD[Gate drivers<br/>on HV boards]
  GD -- FLT / RDY / temp --> MCU
  SNS --> MCU
  CAN <--> CAR[Vehicle CAN]
```

## In this folder

| Folder | What's in it | Status |
|---|---|---|
| [`control_board/`](control_board/README.md) | STM32 LV board: power, isolation, sensing, CAN, USB-C, gate driver interface | Not started |
| [`firmware/`](firmware/README.md) | STM32 firmware: FOC, protection, CAN, bootloader | Not started |
| [`resolver_afe/`](resolver_afe/README.md) | Resolver excitation and sin/cos front end ([`pcb/`](resolver_afe/pcb/README.md), [`simulation/`](resolver_afe/simulation/README.md)) | Exploring |

## Decisions so far

- **MCU: STM32.** Industry design reviewers agreed: it's a good choice when the team knows it and it's used across the rest of the car. Clock speed is still being confirmed (`LV-1`: is 48 MHz enough for FOC?).
- **Control: FOC with resolver feedback** (`LV-2`, `LV-6`), PWM at 20–50 kHz (`HV-6`). New to FOC? Read the [FOC & resolvers primer](../docs/theory/foc.md).
- **Resolver interface: open.** Reviewers were 50/50 between a resolver-to-digital IC and our own circuit. See [`resolver_afe/`](resolver_afe/README.md).

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [UCC21750-Q1 Gate Driver Circuit (one switch = 3x NSF017120T1A0-QHP)](../power/gate_driver/ucc21750-circuit.md) | [Control board](control_board/README.md) |
