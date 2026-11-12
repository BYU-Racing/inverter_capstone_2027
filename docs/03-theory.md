[← Book home](../README.md)

# Theory primer

Background for anyone new to power electronics and motor control. This is general theory, not specific design decisions.

## How a traction inverter works

A traction inverter turns the battery's DC voltage into three-phase AC that spins the motor. It controls both the **frequency** (motor speed) and the **current** (motor torque).

### The three-phase bridge

The inverter has three **half bridges** (also called legs or phases), one per motor phase: A, B and C. Each half bridge is two switches in series across the DC bus: a **high side** switch to DC+ and a **low side** switch to DC−. The midpoint (the **switch node**) connects to one motor phase.

![Three-phase inverter bridge](images/three-phase-bridge.svg)

In our design each "switch" is three MOSFETs in parallel, and each half bridge is its own PCB.

> [!WARNING]
> **Shoot-through**
>
> The high and low switch of a leg must **never** be on at the same time; that shorts the DC bus. The controller inserts **dead time** between turning one off and the other on, ~~and the UCC21750's IN+/IN− interlock blocks it in hardware too~~ .

### PWM: making AC out of DC

Each leg switches its node between DC+ and DC− tens of thousands of times a second (Probably 20–50 kHz here, but as low as possible to decrease switching losses). By varying the **duty cycle** (fraction of time the high side is on) sinusoidally, the *average* node voltage becomes a sine wave. The motor's inductance smooths the current into a near-sinusoid.

- **Modulation index** $m$ sets how big the output sine is compared to the bus.
![Sine-triangle PWM](images/pwm.svg)

- With **space vector PWM (SVPWM)** the maximum line-to-line RMS voltage is about $0.707 \cdot V_{dc}$, roughly 15% more than plain sine PWM ($0.612 \cdot V_{dc}$).

### Where the losses go

Every switch loses power in two ways:

- **Conduction loss**: $I^2 R_{DS(on)}$ while it is on.
- **Switching loss**: during each transition, voltage and current overlap for a few nanoseconds. That energy ($E_{on} + E_{off}$) is lost every cycle, so it scales with switching frequency.

![Switching loss during turn-on and turn-off](images/switching-loss.svg)

Higher switching frequency gives smoother current and less audible noise but more switching loss and EMI. That trade is behind requirement `HV-6` (20–50 kHz).

### The DC link

The battery cables are long and inductive, so they can't supply the fast pulses of current the bridge draws. A **DC link capacitor** bank right next to the switches supplies them. It must handle large **ripple current**, and the loop between it and the switches must have very low inductance, or every turn-off produces a voltage spike.


## SiC MOSFETs and paralleling

### Why silicon carbide

Silicon carbide (SiC) MOSFETs block high voltage with a much thinner, lower-resistance drift region than silicon. Compared with the silicon IGBTs in older inverters (including many commercial controllers):

- **Lower switching loss.** No IGBT tail current, so higher switching frequencies are practical.
- **No knee voltage.** A MOSFET conducts like a resistor, so light-load efficiency is much better than an IGBT's fixed ~1.5–2 V drop.
- **Reverse conduction through the channel.** Turning the MOSFET on while current flows backward (synchronous rectification) avoids the body diode, which on our part has a high drop (≈ 4.4 V).
- **High temperature.** Rated to 175 °C junction.

The trade-offs: very fast edges (tens of V/ns) make layout, gate drive and EMI harder; gate voltage limits are tight (−10/+22 V on our part); and short-circuit withstand time is short (a few µs), so protection must be fast.

### Gate drive basics

The gate is a capacitor. To turn on you charge it to +18 V; to turn off you pull it to −5 V. The negative off voltage keeps the MOSFET off when the other switch's fast edge couples charge into the gate through the Miller capacitance.

- **Gate resistors** set how fast the gate charges, which sets the switching speed: faster means lower loss but more overshoot and EMI.
- **Kelvin source**: our MOSFET has a separate source pin used only for the gate return. Without it, the voltage across the power source lead's inductance ($L \cdot di/dt$) would subtract from the gate voltage during switching.

### Paralleling three MOSFETs

One device isn't enough for 200 A, so each switch is three in parallel. Current must share well:

- **Static sharing** (while on): SiC RDS(on) increases with temperature, so a hotter device carries less current. This is self-balancing.
- **Dynamic sharing** (during switching): depends on threshold voltage spread and on layout. A device with a shorter power or gate loop switches first and takes more of the switching energy.

What that means for layout:

- Make the three power loops (DC link → high side → low side → DC link) as **symmetric** as possible.
- Give **each device its own gate resistor** (on and off) and its own Kelvin source return, as on the [UCC21750 circuit](../power/gate_driver/ucc21750-circuit.md) page.
- Keep the gate driver close (10–20 mm) and route gate and Kelvin return as a tight pair.

### Short-circuit protection (DESAT)

When a MOSFET is on, its drain-source voltage is small (current × RDS(on)). If the leg shorts, current rises until the device leaves its linear region and VDS jumps up. The gate driver's **DESAT** pin watches VDS through a high-voltage diode. Above a threshold (9.15 V for the UCC21750) after a blanking time, the driver performs a **soft turn-off** (slow, to limit overshoot) and reports a fault. This must happen within the device's short-circuit withstand time.

## FOC and resolvers

### What the motor needs

A permanent-magnet motor makes torque when the stator's magnetic field leads the rotor magnets by 90 electrical degrees. To control torque, the controller must know **where the rotor is** and set the **three phase currents** to put the field in the right place.

### Field-oriented control in one page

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

![Field-oriented control loop](images/foc-loop.svg)

### Resolvers

A resolver is a rotary transformer. The controller drives a sine **excitation** (typically a few kHz to ~10 kHz) into the rotor winding. Two stator windings pick up signals whose amplitudes are proportional to $\sin\theta$ and $\cos\theta$. Demodulating them gives the angle.

Resolvers are used in EVs because they are rugged, tolerate heat and vibration, and have no electronics on the motor.

The interface circuit (resolver IC vs custom) is an open decision. See [Controls](../controls/README.md#resolver-afe).

The current team resolver is a Smartsyn ts2620n1095e161. This resolver is only rated to 500V, but is driven by a 7V RMS 10KHz sine wave.

![Resolver Datasheet](TS2620N1095E161_Datasheet.pdf)

**Resolver Math**

The resolver is driven by a signal $\sin(\omega t)$.

The resolver returns 2 signals, $x_1(t)$ and $x_2(t)$. These signals are given by the following:

$x_1(t)$ = $G_1$ $\sin(\theta)$ $\sin(\omega t)$

$x_2(t)$ = $G_1$ $\cos(\theta)$ $\sin(\omega t)$

Where $\theta$ is the electrical angle of the motor

***Interpretation:***

Assume $G_1 = G_2 = G_n$ and phase shift along the sense path is negligible.

Sample $x_1(t)$ and $x_2(t)$ in discrete time, stored as $x_1(nT_s)$ and $x_2(nT_s)$. 

Define $S_n = \sin(\omega n T_s)$.

Multiple samples by $S_n$ and sum them, use $atan2$ on the two sums to return $\theta$ in discrete time.

$\theta_m[n] = atan2(\sum_{n=0}^{m-1} x_1[n]S_n , \sum_{n=0}^{m-1} x_2[n]S_n)$

Interpolate $\theta_m$ using a rolling average, or use as is if we can get a sample every clock cycle.

If phase shift isn't negligible:

$x_1(nT_s)$ = $G_1$ $\sin(\theta_m [n])$ $\sin(\omega n T_s)$ + $\omega_1 [n]$

$x_2(nT_s)$ = $G_2$ $\cos(\theta_m [n])$ $\sin(\omega n T_s)$ + $\omega_2 [n]$

![Resolver Notes](images/resolver_notes.png)

### Further reading

[TI TIDM-02014 Traction Inverter Reference Design](<Automotive, High-Power, High-Performance SiC Traction Inverter Reference Design (Rev. A).pdf>) \
ST's motor control documentation for STM32 (MC SDK) \
[Gate Driver Design for SiC Power Modules - Wolfspeed](<../power/gate_driver/Gate Driver Design for SiC Power Modules _ Wolfspeed.pdf>) \
[Considerations for Current Balancing in Paralleled SiC Power Modules - Wolfspeed](<../power/switches/Considerations for Current Balancing in Paralleled SiC Power Modules _ Wolfspeed.pdf>) \
[Designing with Wolfspeed Top Side Cooled \[Mosfet\] Packages - Wolfspeed](<../mechanical/Designing with Wolfspeed Top Side Cooled Packages _ Wolfspeed.pdf>)
