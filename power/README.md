[← Book home](../README.md)

# Power stage

The power stage turns the DC bus into three-phase AC. It's the most thermally stressed part of the inverter.

![HV board, top view](switches/imagesV1/pcb-top.png)

- **Three HV boards**, one per phase, mounted on their sides. Each is one half bridge.
- Each half bridge has a high-side and low-side **switch**; each switch is **3 × NSF017120T1A0-QHP** SiC MOSFETs in parallel (18 total).
- Each switch has its own **UCC21750-Q1** isolated gate driver and isolated bias supply.
- The LV control board clips into the side of all three boards.

| Folder | What's in it |
|---|---|
| [`switches/`](switches/README.md) | MOSFET selection, HV board KiCad, renders and schematics |
| [`gate_driver/`](gate_driver/README.md) | Gate driver choice and reference circuit |

## Module vs discrete

**Decision (2026-09-30):** build our own HV MOSFET stage from discrete NSF017120T1A0-QHP devices.

### Option A: off-the-shelf module (Infineon FS03MR12A7MA2B, 1200 V / 310 A SiC)

| Pros | Cons |
|---|---|
| Automotive rated | Over $500; expensive to replace if we blow it up |
| Drop-in design | Worry about stock and availability |
| Probably better thermal performance | Whole design revolves around one package |
| Planned availability to 2040 | LV pin insertion cycle rating is low |
| No mechanical busbar design | |
| Good isolation | |

### Option B: homemade discrete MOSFET stage

| Pros | Cons |
|---|---|
| Pick exact MOSFETs and specs | Lots of design time |
| Much more modular | Probably slightly worse thermals than a module |
| Custom case around our design | Case and cooling need more isolation work |
| Much cheaper to replace a failed MOSFET | Possibly higher initial cost |
| Can still be automotive rated | |

### Why discrete

We found good stock of the NSF017120T1A0-QHP and bought about 60 of them. Cost and modularity are much better with the discrete design.

At an industry design review, the reviewers suggested an off-the-shelf Wolfspeed half-bridge module as lower risk for our timeline. Those modules cost over $3k (and even the Infineon option is over $500), which is outside our budget. We already have HV board mock-ups ready to order, so we are continuing with discrete. Our faculty advisor expects we may move to a module after testing the discrete design; the team agreed to stay discrete unless testing shows we need to change.

## PCB material and busbars

### Board material

| Option | Cost | Notes |
|---|---|---|
| **FR-4** | $5–10 | Cheap, poor thermal conductivity; can get very thick copper |
| Metal core | $25–50 | Copper on a thin dielectric over a metal base; thin dielectric adds parasitic capacitance |
| Ceramic | $$$ | Great thermal conductivity but expensive, and thin ceramic can add parasitic capacitance |

**Choice: FR-4 with top-side-cooled MOSFETs.** Sinking heat through the board (drain tab on the PCB) does not work well on FR-4, and ceramic is expensive. With heatsinks on top of the MOSFETs:

- we can use cheaper FR-4,
- a thicker dielectric means parasitic capacitance matters less,
- thick FR-4 copper layers reduce how many busbars we need.

### Busbar options (open)

1. **Copper busbars soldered or bolted to 2 oz FR-4**, butted against the MOSFET pins with extra solder.
2. **Copper-core PCB** with similar busbars butted against the pins.
3. **SMT busbars**: 4.5 oz copper PCB with small SMT busbars or solder over exposed copper pads.

**ADD DETAILS HERE:** busbar decision, copper weight, current density and temperature rise calculations.

### LV board interface

The LV board clips into the side of each HV board. Connector part number and pin cycle rating: **ADD DETAILS HERE**

## DC link capacitors

Ripple current requirement is in the calculations below (≈ 92 A RMS worst case).

**ADD DETAILS HERE:** capacitor part, number in parallel, total capacitance, ripple current rating, placement and loop inductance.

## Loss and sizing calculations

First-pass numbers to size the power stage, cooling and DC link. They use datasheet typical values and simple formulas. Treat them as estimates to be replaced by simulation and bench data.

> [!NOTE]
> **Assumptions**
>
> - DC bus $V_{dc}$ = 600 V (worst case for switching loss)
> - Phase current 200 A peak (requirement `HV-4`), sinusoidal: $I_{rms} = 200/\sqrt{2} \approx 141$ A
> - 3 × NSF017120T1A0-QHP per switch, perfect sharing
> - Synchronous rectification (channel conducts both directions), dead time ignored
> - Datasheet values: RDS(on) 17 mΩ at 25 °C, **30 mΩ at 175 °C**; $E_{on}$ = 1369 µJ, $E_{off}$ = 209 µJ at 800 V, 71 A, RG = 4.7 Ω; $R_{th(j-c)}$ = 0.32 K/W max

### Is 200 A enough for 80 kW?

With SVPWM at 600 V, the maximum line-to-line voltage is about $0.707 \times 600 \approx 424$ V RMS. Assuming power factor 0.9:

$$
I_{rms} = \frac{P}{\sqrt{3}\, V_{LL}\, \cos\varphi} = \frac{80\,000}{\sqrt{3} \times 424 \times 0.9} \approx 121\ \text{A RMS} \approx 171\ \text{A peak}
$$

So 200 A peak covers 80 kW at full bus voltage with some margin. At lower pack voltage (sagging under load), the current for the same power goes up, which is why firmware must limit power.

### Conduction loss

With synchronous rectification each leg always has one switch conducting the phase current, so each switch carries half the $I^2R$ loss:

$$
P_{cond,switch} = \frac{I_{rms}^2\, R_{switch}}{2}, \qquad R_{switch} = \frac{R_{DS(on)}}{3}
$$

| | Hot (175 °C), 10 mΩ per switch | Cold (25 °C), 5.7 mΩ per switch |
|---|---|---|
| Per switch | 100 W | 57 W |
| Per MOSFET | 33 W | 19 W |

### Switching loss

Scale the datasheet energies linearly to our voltage and current, and average over the sine (factor $1/\pi$):

$$
P_{sw,device} \approx f_{sw}\,(E_{on}+E_{off})\,\frac{V_{dc}}{800}\,\frac{I_{pk}/3}{71}\,\frac{1}{\pi}
$$

| $f_{sw}$ | Per MOSFET | Per switch |
|---|---|---|
| 20 kHz | ≈ 7 W | ≈ 21 W |
| 50 kHz | ≈ 18 W | ≈ 53 W |

Linear scaling with current underestimates $E_{on}$ at high current; use datasheet Fig. 15 for a better curve once you pick a gate resistor. Double pulse tests will give the real numbers.

### Total and junction temperature

At 20 kHz, hot: **≈ 40 W per MOSFET**, ≈ 720 W for all 18, about **99 % efficiency** at 80 kW.

The junction-to-case drop is only $40 \times 0.32 \approx 13$ K. The thermal interface, electrical isolation layer and cooling plate dominate. Budget for KSM 2 (MOSFET < 150 °C), with coolant at 60 °C:

$$
R_{th,case \to coolant} \le \frac{150 - 60}{40} - 0.32 \approx 1.9\ \text{K/W per device}
$$

That is the number to compare cooling plates and TIMs against (`M-3`). Coolant temperature in the car: **ADD DETAILS HERE**.

### Gate drive power

$$
P_{gate} = Q_G\, \Delta V_{GS}\, f_{sw} = 590\ \text{nC} \times 23\ \text{V} \times 20\ \text{kHz} \approx 0.27\ \text{W per switch}
$$

0.54 W at 40 kHz. A 1–2 W isolated supply per switch has plenty of margin.

### DC link ripple current

For a two-level inverter the DC link capacitor RMS current is (Kolar):

$$
I_{C,rms} = I_{rms}\sqrt{2M\left[\frac{\sqrt{3}}{4\pi} + \cos^2\varphi\left(\frac{\sqrt{3}}{\pi} - \frac{9M}{16}\right)\right]}
$$

where $M$ is the modulation index. Its maximum is about **0.65 × $I_{rms}$** (near $M \approx 0.6$, unity power factor). At 141 A RMS that is **≈ 92 A RMS** of ripple current. Size the film capacitor bank for this ripple current rating first, then check voltage ripple and that the capacitors are rated ≥ 900 V (`HV-2`).

### Dead time

During dead time the body diode conducts, at ≈ 4.4 V. Loss per switch ≈ $2\, V_{SD}\, I_{avg}\, t_{dead}\, f_{sw}$. Keep dead time as short as the gate driver and layout allow. Chosen dead time: **ADD DETAILS HERE**.

**ADD DETAILS HERE:** current vs. time rating curve (KSM 6), and measured switching energies from double pulse testing to replace the scaled datasheet values above.
