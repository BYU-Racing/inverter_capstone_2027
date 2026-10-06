<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](../reference/glossary.md)

# Theory primer: how a traction inverter works

A traction inverter turns the battery's DC voltage into three-phase AC that spins the motor. It controls both the **frequency** (motor speed) and the **current** (motor torque).

## The three-phase bridge

The inverter has three **half bridges** (also called legs or phases), one per motor phase: U, V and W. Each half bridge is two switches in series across the DC bus: a **high side** switch to DC+ and a **low side** switch to DC−. The midpoint (the **switch node**) connects to one motor phase.

```mermaid
flowchart TB
  P[DC+] --- HU[High U] & HV[High V] & HW[High W]
  HU --- U((U)) --- LU[Low U]
  HV --- V((V)) --- LV[Low V]
  HW --- W((W)) --- LW[Low W]
  LU & LV & LW --- N[DC−]
  U & V & W --> M[Motor]
```

In our design each "switch" is three MOSFETs in parallel, and each half bridge is its own PCB.

> [!WARNING]
> **Shoot-through**
>
> The high and low switch of a leg must **never** be on at the same time; that shorts the DC bus. The controller inserts a **dead time** between turning one off and the other on, and the UCC21750's IN+/IN− interlock blocks it in hardware too.

## PWM: making AC out of DC

Each leg switches its node between DC+ and DC− tens of thousands of times a second (20–50 kHz here). By varying the **duty cycle** (fraction of time the high side is on) sinusoidally, the *average* node voltage becomes a sine wave. The motor's inductance smooths the current into a near-sinusoid.

- **Modulation index** $m$ sets how big the output sine is compared to the bus.
- With **space vector PWM (SVPWM)** the maximum line-to-line RMS voltage is about $0.707 \cdot V_{dc}$, roughly 15% more than plain sine PWM ($0.612 \cdot V_{dc}$).

## Where the losses go

Every switch loses power in two ways:

- **Conduction loss**: $I^2 R_{DS(on)}$ while it is on.
- **Switching loss**: during each transition, voltage and current overlap for a few nanoseconds. That energy ($E_{on} + E_{off}$) is lost every cycle, so it scales with switching frequency.

Higher switching frequency gives smoother current and less audible noise but more switching loss and EMI. That trade is behind requirement `HV-6` (20–50 kHz).

## The DC link

The battery cables are long and inductive, so they can't supply the fast pulses of current the bridge draws. A **DC link capacitor** bank right next to the switches supplies them. It must handle large **ripple current**, and the loop between it and the switches must have very low inductance, or every turn-off produces a voltage spike.

## Next

- [SiC MOSFETs & paralleling](sic.md): why SiC and how to share current across three devices.
- [FOC & resolvers](foc.md): how the controller decides what to switch.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Schedule](../overview/schedule.md) | [SiC MOSFETs & paralleling](sic.md) |
