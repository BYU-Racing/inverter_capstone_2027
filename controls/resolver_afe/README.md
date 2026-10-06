<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../../docs/start-here/README.md) · [Decisions](../../docs/decisions/README.md) · [Glossary](../../docs/reference/glossary.md)

# Resolver analog front end (AFE)

The resolver tells the controller the rotor angle. The AFE is the analog circuit between the resolver on the motor and the STM32: it drives the **excitation** winding and conditions the **sin** and **cos** return signals.

New to resolvers? Read [FOC & resolvers](../../docs/theory/foc.md) first.

## How it works

```mermaid
flowchart LR
  GEN[Sine generation<br/>DAC or filtered PWM] --> AMP[Excitation<br/>power amplifier] --> EXC[Resolver<br/>rotor winding]
  EXC -. magnetic coupling .-> SIN[sin winding] & COS[cos winding]
  SIN --> DA1[Differential amp<br/>+ filter + bias] --> ADC[STM32 ADC]
  COS --> DA2[Differential amp<br/>+ filter + bias] --> ADC
  ADC --> DEMOD[Demodulate<br/>at excitation peak] --> ANG[Angle: atan2 or<br/>tracking loop]
```

1. A sine at the excitation frequency (often a few kHz to 10 kHz, check the ME1616 resolver's datasheet) drives the rotor winding.
2. The sin and cos windings return the excitation scaled by $\sin\theta$ and $\cos\theta$.
3. Differential amplifiers reject common-mode noise from the motor and shift the signals into the ADC range.
4. The ADC samples at the excitation peak, which demodulates the signal.
5. Firmware computes the angle, usually with an angle-tracking observer for smooth speed estimates.

## The decision: IC or custom

| | Resolver-to-digital IC | Custom AFE + STM32 |
|---|---|---|
| Effort | Low, drop-in | Higher: analog design and firmware |
| Risk | Low, proven | Higher |
| Cost | Higher per board | Low |
| Learning / ownership | Less | More |
| Examples | Automotive resolver interface ICs (e.g. TI PGA411-Q1, ADI AD2S1210) | TI TIDM-02014 reference design approach |

Industry reviewers were 50/50 on this. **Status: open.** Record the decision in the [decision log](../../docs/decisions/README.md).

## Things to get right

- Excitation amplitude and frequency from the ME1616 resolver datasheet (transformation ratio, input impedance).
- Excitation amplifier can drive the winding's impedance without clipping.
- Fault detection: loss of signal, open or shorted winding, $\sin^2 + \cos^2$ out of range.
- Twisted, shielded resolver cable; filter for PWM noise.

## In this folder

| Folder | What's in it |
|---|---|
| [`pcb/`](pcb/README.md) | KiCad project for the AFE |
| [`simulation/`](simulation/README.md) | LTspice simulations of the excitation and receive chain |

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Firmware](../firmware/README.md) | [Resolver AFE: PCB](pcb/README.md) |
