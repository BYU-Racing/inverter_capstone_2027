<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](../reference/glossary.md)

# FOC & resolvers

## What the motor needs

A permanent-magnet motor makes torque when the stator's magnetic field leads the rotor magnets by 90 electrical degrees. To control torque, the controller must know **where the rotor is** and set the **three phase currents** to put the field in the right place.

## Field-oriented control in one page

FOC turns three AC currents into two DC quantities that are easy to control with PI loops.

1. **Measure** two or three phase currents $i_a, i_b, i_c$.
2. **Clarke transform**: three phases → two stationary axes $i_\alpha, i_\beta$.
3. **Park transform**: using rotor angle $\theta$ from the resolver, rotate into the rotor frame → $i_d, i_q$.
    - $i_q$ makes torque.
    - $i_d$ makes no torque; keep it near 0 (negative for field weakening at high speed).
4. **PI controllers** drive $i_d$ and $i_q$ to their targets. Outputs are voltage commands $v_d, v_q$.
5. **Inverse Park** back to $v_\alpha, v_\beta$.
6. **SVPWM** turns those into the three duty cycles.

This runs every PWM cycle or every other one, 20–50 kHz, which sets the STM32 compute budget (`LV-1`).

```mermaid
flowchart LR
  T[Torque request] --> REF[i_d*, i_q*]
  REF --> PI[PI current<br/>controllers]
  PI --> IP[Inverse Park] --> SV[SVPWM] --> INV[Inverter] --> MOT[Motor]
  MOT --> ADC[Current sense] --> CL[Clarke] --> PK[Park] --> PI
  MOT --> RES[Resolver] --> ANG[θ] --> PK & IP
```

## Resolvers

A resolver is a rotary transformer. The controller drives a sine **excitation** (typically a few kHz to ~10 kHz) into the rotor winding. Two stator windings pick up signals whose amplitudes are proportional to $\sin\theta$ and $\cos\theta$. Demodulating them gives the angle.

Resolvers are used in EVs because they are rugged, tolerate heat and vibration, and have no electronics on the motor.

**Interface options** (open decision):

| Option | Pros | Cons |
|---|---|---|
| Resolver-to-digital IC | Drop-in, proven, outputs angle directly | Cost, availability, one more part |
| Custom: excitation amp + STM32 ADC + software demodulation | Cheap, flexible, team owns it | More firmware and analog work, harder to get right |

## Further reading

- TI TIDM-02014 reference design (resolver and FOC on a SiC traction inverter).
- ST's motor control documentation for STM32 (MC SDK).

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [SiC MOSFETs & paralleling](sic.md) | [Requirements](../requirements/README.md) |
