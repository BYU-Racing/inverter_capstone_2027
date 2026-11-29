# Gate Resistor Calculations: UCC21750-Q1 driving 3× NSF017120T1A0-QHP

Prepared 2026-11-29 for Rugby. Status: **math for review. Specs in Section 1 must be verified before final values and the resistor part selection.**

Result so far: **RON = 4.7 Ω and ROFF = 3.3 Ω per MOSFET.** Each of the 3 paralleled devices gets its own RON (from OUTH) and its own ROFF (from OUTL).

---

## 0. Topology

- 3-phase inverter, 3 half bridges.
- Each half bridge has a high-side switch and a low-side switch. **Each switch is 3 MOSFETs in parallel**, so 6 per half bridge and 18 total.
- **One UCC21750-Q1 per switch (6 drivers total)**, each driving 3 gates.
- Each gate has its own RON and ROFF, plus its own internal RG(int).

```
            ┌─ RON1 ─┐
 OUTH ──────┼─ RON2 ─┼──┐
            └─ RON3 ─┘  │   (RONk and ROFFk meet at gate k; each gate also has RG(int) = 0.75 Ω inside the device)
            ┌─ ROFF1 ┐  │
 OUTL ──────┼─ ROFF2 ┼──┘
            └─ ROFF3 ┘
```

**Rule for the paralleled math.** The driver's internal resistance is shared by 3 gates. There are two ways to view it:
- **Driver view (total current).** The external and internal gate resistors appear in parallel, so each counts as R/3.
- **Per-device view (one gate's current).** Each gate sees its own RON and RG(int), plus **3×** the driver's internal resistance, because the driver carries 3 gates' worth of current.

Both views give the same answer. Section 2 uses the driver view, and sections 3 to 6 use the per-device view.

---

## 1. Specs used. Please verify each one.

| # | Spec | Value used | Source | Check |
|---|---|---|---|---|
| S1 | Max bus voltage | **600 V** (also run at **450 V**) | Rugby, 2026-11-29 | ☐ |
| S2 | Switching frequency | **20 kHz** | Rugby, 2026-11-29 | ☐ |
| S3 | Power-loop inductance L_loop | **20 nH** (assumed) | Rugby, 2026-11-29 (placeholder until measured) | ☐ |
| S4 | Phase current | 141 A RMS → **200 A peak per switch**, 66.7 A peak per device | Project memory / requirements matrix (200 A max) | ☐ |
| S5 | MOSFETs per switch | **3** in parallel | Project memory | ☐ |
| S6 | Gate rails | **VDD = +18 V, VEE = −5 V** (ΔV = 23 V) | Earlier gate driver write-up (assumption, within MOSFET recommended range) | ☐ |
| S7 | Driver peak source/sink capability | 10 A / 10 A (a capability, not an absolute max) | UCC21750 datasheet, Elec. Char. "Gate driver stage" | ☐ |
| S8 | Driver effective pull-up R_OH,eff | 0.7 Ω (≈ 2 × R_OL, hybrid NMOS pull-up) | UCC21750 datasheet Sec. 9.2.2.5, Eq. 1 | ☐ |
| S9 | Driver pull-down R_OL | 0.3 Ω | UCC21750 datasheet, Elec. Char. | ☐ |
| S10 | MOSFET internal gate R, RG(int) | 0.75 Ω | NSF017120 datasheet, Characteristics table | ☐ |
| S11 | Total gate charge QG(tot) | 196 nC (−5/+18 V, 800 V, 71 A) | NSF017120 datasheet | ☐ |
| S12 | Gate-drain (Miller) charge QGD | 49 nC (800 V, 71 A) | NSF017120 datasheet | ☐ |
| S13 | Input capacitance Ciss | 4690 pF (800 V, VGS = 0) | NSF017120 datasheet | ☐ |
| S14 | Miller plateau voltage V_pl | ≈ 10 V (read from graph, at 71 A) | NSF017120 datasheet Fig. 13 | ☐ |
| S15 | Gate threshold VGS(th) min | 1.7 V at 25 °C (no hot value given; it drops with temperature) | NSF017120 datasheet | ☐ |
| S16 | VGS absolute max | −10 V / +22 V | NSF017120 datasheet | ☐ |
| S17 | Drain-source rating / derated limit | 1200 V; design limit **960 V** (80%) | NSF017120 datasheet; 80% derating is my choice | ☐ |
| S18 | Fall time tf | 11 ns at RG(ext) = 4.7 Ω (table); ≈ 9.5 ns at 3.3 Ω (read from graph) | NSF017120 datasheet table + Fig. 17 (800 V, 71 A) | ☐ |
| S19 | Eon / Eoff | 1369 µJ / 209 µJ at 4.7 Ω, 800 V, 71 A, 25 °C | NSF017120 datasheet table + Fig. 16 | ☐ |
| S20 | RDS(on) | 17 mΩ at 25 °C, 30 mΩ at 175 °C (VGS = 18 V) | NSF017120 datasheet | ☐ |
| S21 | Gate-loop inductance (each device) | 10 to 20 nH (estimate for a short gate trace) | My estimate, not measured | ☐ |

**Caveat on S18/S19.** Nexperia measured these with one device on its own driver. In our circuit each device also sees 3× the driver's internal R (+2.1 Ω turn-on, +0.9 Ω turn-off), so our 4.7 Ω behaves a little slower than the datasheet's 4.7 Ω. I use the datasheet numbers directly. That is slightly optimistic on loss and slightly pessimistic on overshoot.

---

## 2. Driver peak current (UCC21750 Eq. 1, driver view)

$$I_{source,pk} = \min\left(10\,A,\ \frac{V_{DD}-V_{EE}}{R_{OH,eff} + R_{ON}/3 + R_{G,int}/3}\right)$$

$$I_{source,pk} = \frac{23}{0.7 + 4.7/3 + 0.75/3} = \frac{23}{2.517} = \mathbf{9.1\ A}$$

$$I_{sink,pk} = \frac{23}{0.3 + 3.3/3 + 0.75/3} = \frac{23}{1.65} = 13.9\ A \rightarrow \text{capped at } \mathbf{10\ A}$$

Takeaway: the sink side saturates at the driver's 10 A, which is fine because the driver internally limits it. Below RON ≈ 4 Ω per device, the source side also saturates, so turn-on can't get any faster. **That sets the lower bound for RON.**

---

## 3. Turn-on gate current and dv/dt (per device)

Total turn-on resistance seen by one gate:

$$R_{on,tot} = R_{ON} + R_{G,int} + 3R_{OH,eff} = 4.7 + 0.75 + 2.1 = 7.55\ \Omega$$

During the Miller plateau the gate is clamped at V_pl, so the gate current is:

$$I_{g,on} = \frac{V_{DD} - V_{pl}}{R_{on,tot}} = \frac{18 - 10}{7.55} = \mathbf{1.06\ A}$$

The Miller charge has to be delivered before the drain voltage finishes falling:

$$t_{Miller} \approx \frac{Q_{GD}}{I_{g,on}} = \frac{49\ nC}{1.06\ A} = \mathbf{46\ ns}$$

Average dv/dt at the switch node:

| Bus | dv/dt = V_bus / 46 ns |
|---|---|
| 600 V | **13.0 V/ns** |
| 450 V | **9.7 V/ns** |

Sanity check: the datasheet Eon of 1369 µJ at 800 V × 71 A implies an overlap of about 2E/(V·I) = 48 ns, which agrees with this estimate.

(QGD is specified at 800 V. Most of it is charged at low VDS, where Crss is large, so I use 49 nC at both 600 V and 450 V. That is slightly conservative.)

---

## 4. Miller false turn-on. This sets the upper bound for ROFF.

**Mechanism.** Say the high side turns on while the low side is held off. The low-side drain rises from 0 V to V_bus, and its Cgd pushes charge into its gate. That current has to leave through the low-side ROFF path. If the gate voltage rises above VGS(th), the low side partly turns on, which is shoot-through.

**Injected current.** The off device's Cgd sees the same voltage swing over the same time as the device turning on. Its injected charge is therefore about QGD over t_Miller:

$$I_{inj} \approx \frac{Q_{GD}}{t_{Miller}} = I_{g,on} = 1.06\ A \text{ per device}$$

**Resistance of the off-state path, per device:**

$$R_{off,tot} = R_{OFF} + R_{G,int} + 3R_{OL}$$

**Gate voltage bump** (current into R_off,tot in parallel with Ciss, for a time t_Miller):

$$\Delta V_{GS} \approx I_{inj}\, R_{off,tot}\left(1 - e^{-t_{Miller}/\tau}\right), \qquad \tau = R_{off,tot}\, C_{iss}$$

| ROFF | R_off,tot | τ | ΔVGS | Gate peak (from −5 V) | Margin to 1.7 V |
|---|---|---|---|---|---|
| 4.7 Ω | 6.35 Ω | 29.8 ns | 5.30 V | **+0.30 V** | 1.40 V (thin) |
| **3.3 Ω** | 4.95 Ω | 23.2 ns | 4.53 V | **−0.47 V** | **2.17 V** |
| 2.2 Ω | 3.85 Ω | 18.1 ns | 3.76 V | **−1.24 V** | 2.94 V |

This is the same at 450 V and 600 V, because the injected *charge* (QGD) is about the same at both voltages.

**Rule of thumb.** Substituting I_inj ≈ (VDD − V_pl)/R_on,tot gives:

$$\Delta V_{GS} \lesssim (V_{DD} - V_{pl}) \cdot \frac{R_{off,tot}}{R_{on,tot}}$$

**So keep ROFF < RON.** This also explains why the Miller clamp (CLMPI) can stay unused even with 3 paralleled gates.

VGS(th) drops when the device is hot, and Nexperia doesn't give a hot value. That is why I pick 3.3 Ω (2.2 V margin) over 4.7 Ω (1.4 V margin). **Verify this on the bench**: during the double pulse test, probe the off device's VGS while the other switch turns on.

**Model limits.** This is first-order. It uses the average Miller current, and real peak dv/dt can be 2× the average. It also ignores the nonlinearity of Cgs. Treat the margins as relative, not absolute.

---

## 5. Turn-off overshoot. ROFF barely affects it; L_loop sets it.

$$V_{peak} = V_{bus} + L_{loop}\,\frac{di}{dt}, \qquad \frac{di}{dt} \approx \frac{0.8\, I_{pk,switch}}{t_f}$$

(tf is measured from 90% to 10% of the current, so the swing is 0.8 × I.)

| ROFF | tf | di/dt (200 A per switch) | L·di/dt at 20 nH | Peak at 600 V | Peak at 450 V |
|---|---|---|---|---|---|
| 4.7 Ω | 11 ns | 14.5 A/ns | 291 V | 891 V | 741 V |
| **3.3 Ω** | 9.5 ns | 16.8 A/ns | 337 V | **937 V** | **787 V** |

Both are under the 960 V design limit (80% of 1200 V), but 600 V has little margin.

**Maximum allowed loop inductance with ROFF = 3.3 Ω:**

$$L_{max} = \frac{960 - V_{bus}}{di/dt}: \quad 600\text{ V} \rightarrow \mathbf{21\ nH}, \qquad 450\text{ V} \rightarrow \mathbf{30\ nH}$$

Why ROFF barely helps: Fig. 17 shows tf rising only from about 8 ns at 0 Ω to 11 ns at 4.7 Ω. To halve di/dt you would need ROFF ≈ 15 Ω, and Section 4 shows that would break the Miller margin. **If the measured L_loop is over about 20 nH, fix the layout** (DC-link caps closer, DC+/DC− on overlapping planes) rather than raising ROFF.

(Correction to my first thread message: I said 7.5 W, 16 A/ns, and 22 nH / 32 nH there. The numbers in this file are the exact versions.)

---

## 6. Switching and conduction losses, per device

**Switching loss.** Scale the datasheet energies linearly with voltage and current. With sinusoidal current, each switch sees an average current factor of 1/π over a full electrical cycle:

$$P_{sw} \approx (E_{on}+E_{off}) \cdot \frac{V_{bus}}{800} \cdot \frac{I_{pk,dev}}{71} \cdot \frac{f_{sw}}{\pi}$$

$$P_{sw}(600\,V) = 1578\,\mu J \times 0.75 \times \frac{66.7}{71} \times \frac{20\,kHz}{\pi} = \mathbf{7.1\ W}$$

| Bus | Per device | Per switch (×3) | Whole inverter (×18) |
|---|---|---|---|
| 600 V | 7.1 W | 21.2 W | 127 W |
| 450 V | 5.3 W | 15.9 W | 96 W |

**Conduction loss**, for comparison:

$$I_{rms,dev} = \frac{141}{3\sqrt{2}} = 33.2\ A$$

$$P_{cond} = I^2 R_{DS(on)} = 18.8\ W\ (25\,°C) \text{ to } 33.1\ W\ (175\,°C)$$

**Sensitivity to the resistor values** (Fig. 16):
- **RON** has the most effect on loss, because Eon dominates. Going to 10 Ω (Eon ≈ 2250 µJ) adds about **4 W per device** at 600 V.
- **ROFF** has little effect. Eoff is only about 150 to 210 µJ between 2 and 5 Ω, a change of under 0.5 W per device.

These are ±30% estimates. They use 25 °C energies (Fig. 14 shows Eon rising about 50% at 175 °C) and assume a linear dependence on current.

---

## 7. Gate-loop ringing (damping check, per device)

Each gate loop is a series RLC: L_gate, R_tot, and Ciss. It is critically damped when:

$$R_{tot} \ge 2\sqrt{\frac{L_{gate}}{C_{iss}}} = 2.9\ \Omega\ (10\ nH),\quad 4.1\ \Omega\ (20\ nH)$$

| Path | R_tot | 10 nH | 20 nH |
|---|---|---|---|
| Turn-on | 7.55 Ω | ✓ | ✓ |
| Turn-off (3.3 Ω) | 4.95 Ω | ✓ | ✓ |
| Turn-off (2.2 Ω) | 3.85 Ω | ✓ | slightly underdamped |

**Loop between paralleled gates.** A gate-to-gate loop has no driver resistance in it. Its resistance is 2 × (ROFF + RG(int)) = 8.1 Ω, which damps it well. That is why each device needs its own resistors instead of one shared resistor.

---

## 8. Resistor stress (inputs for package selection in Section 10)

All per device, at 20 kHz.

| Quantity | RON (4.7 Ω) | ROFF (3.3 Ω) | How |
|---|---|---|---|
| Max voltage across the resistor | < 23 V | < 23 V | It can never exceed VDD − VEE |
| Initial peak current | 23 / 7.55 = 3.05 A | 23 / 4.95 = 4.65 A | ΔV / R_tot (gate starting from the opposite rail) |
| Peak instantaneous power | 3.05² × 4.7 = 44 W | 4.65² × 3.3 = 71 W | Lasts only tens of ns |
| Energy per pulse | ½ QG ΔV × R/R_tot = 1.4 µJ | 1.5 µJ | |
| Average power | 0.028 W | 0.030 W | Energy per pulse × 20 kHz |

Gate power per device: QG × ΔV × fsw = 196 nC × 23 V × 20 kHz = 0.090 W. The part dissipated inside the driver from switching is 0.06 W (TI Eq. 4, 5).

---

## 9. Summary

| | Value | Lower bound set by | Upper bound set by |
|---|---|---|---|
| **RON** (per device) | **4.7 Ω** | Driver 10 A saturation (≈ 4 Ω); turn-on di/dt / body-diode recovery / EMI | Switching loss (Eon) |
| **ROFF** (per device) | **3.3 Ω** | Gate-loop damping (≈ 2.9 to 4.1 Ω total); driver sink saturation | Miller false turn-on (ROFF < RON) |

Bench tuning plan (double pulse test at 450 V, then 600 V):
1. Measure L_loop from the turn-off overshoot.
2. Check the off device's VGS bump at turn-on.
3. Adjust RON for an acceptable mix of loss, ringing, and recovery spike.

---

## 10. Resistor package, voltage rating, and type

### 10.1 Voltage rating

The largest voltage a gate resistor can ever see is the full rail-to-rail swing, VDD − VEE = **23 V**, at the start of an edge. Every common SMD size is rated far above that:

| Package | Typical max working voltage (thick film) | Margin vs 23 V |
|---|---|---|
| 0603 | 50 to 75 V | 2 to 3× |
| 0805 | 150 V | 6× |
| 1206 | 200 V | 8× |

**Requirement: ≥ 50 V working voltage.** Every 0805 and 1206 part qualifies, so voltage doesn't pick the package.

The gate resistors sit on the driver's isolated, floating side, and that whole circuit moves up and down with the switch node. Each resistor only ever sees the 23 V across itself. The 600 V isolation is handled by the driver's barrier and your board creepage, not by these resistors.

### 10.2 Power and pulse handling (this is what picks the package)

From Section 8:
- **Average power:** about 0.03 W per resistor. Even a 0402 could take that.
- **Pulse:** up to **71 W peak** (ROFF) for about **20 ns**, which is 1.5 µJ in an equivalent rectangular pulse of E / P_peak ≈ 21 ns. This happens on every edge, 20,000 times a second.

Standard thick-film chip resistors can crack, or drift in value, under repeated short high-power pulses, because the resistive film is thin and heats faster than the ceramic underneath can spread it. **Use anti-surge / pulse-rated thick film parts.** Their thicker resistive layer and trimming pattern are designed for this kind of pulse.

**How to check a specific part.** Look in its datasheet for the "single pulse" or "pulse load" curve (max pulse power vs pulse duration).
- At about 100 ns, which is the shortest point on most curves, the allowed power should be **well above 71 W**.
- For repetitive pulses, the curve's repetitive line must also clear 71 W. Our duty cycle (about 20 ns every 25 µs) is tiny, so most pulse-rated 0805 and 1206 parts pass with large margin.

### 10.3 Recommendation

| Item | Recommendation |
|---|---|
| **Package** | **1206** (0805 acceptable if space is tight) |
| Type | Anti-surge / pulse-rated thick film, **AEC-Q200** |
| Example series (verify current datasheets) | Panasonic **ERJ-P08** (1206) / **ERJ-P06** (0805); Vishay **CRCW-HP** (1206 / 0805); ROHM **ESR18** (1206) / **ESR10** (0805) |
| Tolerance | 1% (keeps the 3 paralleled gates matched) |
| TCR | ≤ ±200 ppm/°C (standard; resistors sit near hot MOSFETs) |
| Voltage rating | ≥ 50 V (every 0805/1206 part above qualifies) |
| Values | RON = 4.7 Ω, ROFF = 3.3 Ω (E24) |
| Quantity | 6 per switch (3 RON + 3 ROFF), **36 total** |

**Why 1206 over 0805:**
1. More pulse margin, at the cost of a little board area.
2. Easier to hand-swap during the double pulse test, when you'll be tuning RON and ROFF. Order a few spare values (2.2, 3.3, 4.7, 6.8, 10 Ω).
3. It matches the earlier write-up (`ucc21750_circuit.md` Sec. 3.2).

**Keep each gate loop small and identical** (OUTH/OUTL → R → gate → Kelvin source → COM). A 1206 adds only about 1 nH of ESL, so package inductance is not a concern compared with trace length.

**Also avoid:**
- **Thin film:** precise, but much weaker against pulses.
- **0402 / 0603 standard parts:** they pass on average power but have little pulse margin.
- **Wirewound:** too much inductance.

### 10.4 Related small resistors (same circuit, for completeness)

| Part | Value | Package | Note |
|---|---|---|---|
| Kelvin-source return (per device) | ~1 Ω | 1206 anti-surge | Carries gate return current, same pulse duty as RON/ROFF |
| Gate pull-down (per device) | 10 kΩ | 0603 standard | Only ~mA, no pulse stress |

---

## 11. Kelvin-source (KS) return resistor: why, and its effect on the numbers

**Why have one.** Inside each QDPAK, the Kelvin source pin (pin 2) and the power source are bonded to the same die. If you tie the 3 KS pins together with plain copper, you get a loop:

> KS1 → trace → KS2 → device 2 power source → power copper → device 1 power source → KS1

During switching, the three power-source paths never have perfectly equal L·di/dt or I·R drops. Even a few volts of mismatch drives circulating current around that loop. That current flows through:
- the thin Kelvin bond wires, which are sized only for gate current, and
- the gate return path, where it shows up as gate-voltage noise and makes the paralleled devices switch unevenly.

A small resistor in each KS return limits that current. It is the same idea as using per-device gate resistors instead of a shared one.

**Can you use just a trace?** Yes, it can work, and some designs do it, especially with very symmetric layouts. The risk is that you only find out on the bench, as gate ringing or uneven heating. **Recommendation: put a 1206 footprint in every KS return.** Start with **1 Ω**, and populate it with 0 Ω later if the bench shows you don't need it.

**Effect on the calculations.** The gate current returns through R_KS, so R_KS adds to **both** R_on,tot and R_off,tot. Sections 3 and 4 did not include it. Re-run with R_KS included:

| ROFF | R_KS | R_on,tot | Ig,on | t_Miller | R_off,tot | Off-gate peak | Margin to 1.7 V |
|---|---|---|---|---|---|---|---|
| 3.3 Ω | 0 (trace) | 7.55 Ω | 1.06 A | 46 ns | 4.95 Ω | −0.47 V | 2.17 V |
| 3.3 Ω | 0.5 Ω | 8.05 Ω | 0.99 A | 49 ns | 5.45 Ω | −0.37 V | 2.07 V |
| 3.3 Ω | 1 Ω | 8.55 Ω | 0.94 A | 52 ns | 5.95 Ω | −0.29 V | 1.99 V |
| 2.2 Ω | 1 Ω | 8.55 Ω | 0.94 A | 52 ns | 4.85 Ω | −0.92 V | 2.62 V |

The Miller margin barely moves. R_KS also slows turn-on, which lowers the injected current, and the two effects nearly cancel.

The cost is turn-on speed. With 1 Ω, the Miller time goes from 46 to 52 ns, so Eon rises by roughly 10 to 15%, which is about +0.7 W per device at 600 V. **With R_KS = 1 Ω, RON = 4.7 Ω and ROFF = 3.3 Ω still stand.** If you want the turn-on speed back, drop RON to 3.9 Ω.
