[← Book home](../../README.md) · [Gate driver](README.md)

# UCC21750-Q1 Gate Driver Circuit (one switch = 3x NSF017120T1A0-QHP)

> [!NOTE]
> Pin-by-pin reference circuit for one switch, written 2026-10-05 from the datasheets. These are **starting values** to verify on the bench. The KiCad schematic still shows the UCC21710.

Sources: `UCC21750-Q1 gate driver datasheet.pdf` (TI SLUSDH9D, Nov 2023), `NSF017120T1A0-QHP datasheet.pdf`, and the TIDM-02014 reference design, all in this project. Section numbers below are from the UCC21750-Q1 datasheet.

Assumptions: +18 V / -5 V gate rails, 3.3 V MCU logic, 600 V max bus, 200 A peak per switch (~67 A per device), fsw 20 to 40 kHz (still TBD). You need **6 copies** of this circuit (one per switch position), each with its own isolated bias supply.

---

## 1. Block view

```
 LV side (MCU, 3.3 V)        |iso|        HV side (floats on Kelvin source)
                             |   |
 3V3 ─ VCC(15)               |   |  VDD(5) ─ +18 V  (isolated supply)
 GND ─ GND(9)                |   |  COM(3) ─ Kelvin source node (0 V ref)
 PWM_this  ─ IN+(10)         |   |  VEE(8) ─ -5 V
 PWM_other ─ IN-(11)         |   |  OUTH(4) ─┬─ RON1 ─┐
 EN/RST    ─ RST/EN(14)      |   |           ├─ RON2 ─┼─ to each gate (per device)
 nFAULT    ─ FLT(13)         |   |           └─ RON3 ─┘
 nREADY    ─ RDY(12)         |   |  OUTL(6) ─┬─ ROFF1/2/3 (per device, same gates)
 TEMP_PWM  ─ APWM(16)        |   |  DESAT(2) ─ RBLK/diodes ─ drain of this switch
                             |   |  AIN(1)  ─ NTC near the MOSFETs
                             |   |  CLMPI(7) ─ VEE (unused, see 3.5)
```

---

## 2. Input (low-voltage) side

| Pin | Connect to | Parts | Why |
|---|---|---|---|
| VCC (15) | 3.3 V | 1 µF + 0.1 µF X7R to GND, at the pin | Sec. 10 |
| GND (9) | LV ground plane | | Ground plane under input traces only, Sec. 11 |
| IN+ (10) | This switch's PWM | Optional RC: 0 Ω + DNP 100 pF footprint | 40 ns internal deglitch; add filter only if noise shows up |
| IN- (11) | The **other** switch's PWM in the same leg | Same optional RC | Hardware shoot-through interlock: output stays low when both inputs are high (Sec. 9.2.2.2). Free safety, keep our MCU dead time too |
| RST/EN (14) | MCU GPIO (push-pull) | 100 pF to GND | Internal 50 kΩ pull-down keeps the driver **off until the MCU enables it**, which is what you want at power-up. Don't add a pull-up |
| FLT (13) | MCU input + timer break input | 5 kΩ pull-up to 3.3 V, 100 pF to GND | Open drain, so all 6 can be wire-ORed onto one net. Routing it to the STM32 timer BKIN pin kills PWM in hardware |
| RDY (12) | MCU input | 5 kΩ pull-up to 3.3 V, 100 pF to GND | Open drain, goes low on VCC or VDD UVLO. Can also be wire-ORed |
| APWM (16) | MCU timer input-capture pin | none (or RC to ADC, see 3.6) | 400 kHz PWM carrying the temperature |

**Fault reset:** after DESAT trips, FLT stays latched. Wait at least 1 ms (tFLTMUTE), then pull RST/EN low for > 800 ns and release. Avoid the "auto reset" trick of tying RST/EN to IN+ (Sec. 9.2.2.4), since it re-fires into a short every PWM cycle.

---

## 3. Output (high-voltage) side

### 3.1 Supplies and decoupling (Sec. 10)

| Rail | Value | Caps (at the pins) |
|---|---|---|
| VDD to COM | +18 V | 10 µF + 0.1 µF, 50 V X7R 1206 |
| VEE to COM | -5 V | 10 µF + 0.1 µF, 25 V+ X7R |
| COM | Kelvin source node | |

Ceramics lose capacitance under DC bias; a 10 µF 25 V part at 18 V may be ~4 µF. Use 50 V parts on VDD or put two in parallel. VDD UVLO is 12.0 V on / 10.7 V off (typ), so 18 V has plenty of margin.

### 3.2 Gate resistors, one pair per device

| Part | Start value | Notes |
|---|---|---|
| RON (OUTH to gate) | **4.7 Ω** per device | Matches the Nexperia switching-loss test condition, so its Eon/Eoff curves (Fig. 15, 16) apply directly |
| ROFF (OUTL to gate) | **4.7 Ω** per device | Tune later. Lower = faster turn-off, more VDS overshoot |
| Package | 1206, pulse-rated (anti-surge thick film) | |

Check against the driver's 10 A limit (datasheet Eq. 1, with ROH_EFF ≈ 0.7 Ω, ROL ≈ 0.3 Ω, 3 parallel devices so RON_eq = 1.57 Ω, RG_int_eq = 0.25 Ω):

- Peak source: 23 V / (0.7 + 1.57 + 0.25) Ω ≈ **9.1 A**
- Peak sink: 23 V / (0.3 + 1.57 + 0.25) Ω ≈ 10.8 A, which the driver limits to **10 A**

Driver dissipation (Eq. 4, 5, Qg = 3 × 196 nC = 590 nC): about 0.06 W switching + 0.1 W quiescent at 20 kHz, 0.11 + 0.1 W at 40 kHz. Junction rise is under 10 °C, so no thermal problem.

Gate drive power from the bias supply: 590 nC × 23 V × fsw = 0.27 W at 20 kHz, 0.54 W at 40 kHz, plus ~0.1 W quiescent.

### 3.3 Kelvin source return and per-device gate protection

For each of the 3 devices:

- **Gate pull-down:** 10 kΩ gate to Kelvin source. Holds the gate off if the driver is unpowered.
- **Gate clamp:** asymmetric TVS or back-to-back Zeners, gate to Kelvin source, roughly +20 V / -8 V. Must stay inside the MOSFET's -10/+22 V abs max.
- **Kelvin source return:** connect each device's KS pin (pin 2) to the driver COM through a small resistor, **~1 Ω start value**. With three paralleled devices, tying the Kelvin pins together directly makes a loop through the power source paths, and load current can circulate in the gate return. The small resistor breaks that loop.

Our `gate_drivers.kicad_sch` already brings out separate `High_gate1..3` / `High_KS1..3` and `Low_*` labels, which fits this per-device scheme.

### 3.4 DESAT short-circuit protection (Sec. 7.5, 8.3.7, 9.2.2.6)

One DESAT circuit per switch, sensing the shared drain of the three devices (DC+ for a high side, the phase node for a low side).

```
 Drain ──|<── D_HV1 ──|<── D_HV2 ── R_DESAT ──┬── DESAT (pin 2)
        (cathodes toward drain)               ├── C_BLK ── COM
                                              ├── D_SCH (Schottky, anode COM, cathode DESAT)
                                              └── D_Z   (15 V Zener, anode COM, cathode DESAT)
```

| Part | Start value | Purpose |
|---|---|---|
| D_HV1, D_HV2 | 2× 1000 V ultrafast (e.g. US1M class), in series | Block the bus when the switch is off. Two in series gives margin at 600 V plus overshoot |
| R_DESAT | **4.7 kΩ** | Limits inrush (TI recommends it) and lowers the trip point |
| C_BLK | **22 pF** C0G, footprint OK up to 100 pF | Sets blanking time |
| D_SCH | small Schottky | Stops DESAT going below COM (negative ringing) |
| D_Z | 15 V Zener | Stops DESAT going above VDD+0.3 V abs max |

**Trip point.** The driver trips when DESAT > 9.15 V (8.5 to 9.8 V), with a 500 µA (430 to 570 µA) charge current:

VDS_trip = V_DESAT − 2·Vf − I_CHG·R_DESAT ≈ 9.15 − 1.4 − 2.35 ≈ **5.4 V typical**, about **4.2 V worst-case low**.

At hot RDSon (30 mΩ at 175 °C) 4.2 V is ~140 A per device, ~420 A per switch, which is 2× our 200 A peak, so normal operation shouldn't nuisance-trip. DESAT is short-circuit protection, not precise overcurrent; our phase-current sensors and the MCU handle normal overcurrent limits. The diode Vf at 500 µA (assumed ~0.7 V each) depends on the part; recompute once it's chosen.

**Timing.** Blanking: t = C_BLK × V_DESAT / I_CHG = 22 pF × 9.15 V / 500 µA ≈ **0.4 µs** (0.5 µs worst), plus 200 ns internal leading-edge blanking at turn-on. Then ~140 ns deglitch, ~200 ns to OUTL, then a **400 mA soft turn-off**, which needs on the order of 1 µs to pull 590 nC of gate charge down. Total fault-to-off is roughly **2 µs**.

That is close to what SiC MOSFETs typically survive, and the Nexperia datasheet does not list a short-circuit withstand time. **Ask Nexperia for the SCWT** (or test it), and plan to bench-tune C_BLK downward (10 to 15 pF) once you see our real turn-on waveform.

### 3.5 Miller clamp (CLMPI, pin 7): leave unused, tie to VEE

CLMPI connects straight to a gate, but you have three gates behind three resistors. Wiring it to all three would short the gates together and bypass the per-device resistors that prevent parallel oscillation.

With a -5 V off rail you don't need it: Crss = 5 pF per device at 50 V/ns injects ~0.25 A, which raises the gate by ~1.4 V through 4.7 + 0.75 Ω. That takes the gate from -5 V to about -3.6 V, far below the 1.7 V minimum threshold. Tie CLMPI to VEE (datasheet allows this). If you want the option later, add DNP Schottky diodes from each gate (anode) to CLMPI (cathode).

### 3.6 Temperature sensing with AIN/APWM (Sec. 8.3.10, 9.2.2.7)

The QDPAK has no built-in temperature sensor, so put an NTC on the board next to the three MOSFETs, referenced to that switch's COM.

| Part | Value |
|---|---|
| NTC | 4.7 kΩ (datasheet example NTCS0805E3472FMT) in series with 3 kΩ, from AIN to COM |
| Rfilt / Cfilt | 10 Ω / 10 nF at the AIN pin |

The internal 200 µA source biases it: V_AIN ≈ 1.5 V at 25 °C down to 0.6 V at 135 °C. APWM duty = 100 − 20 × V_AIN (%), so 70% to 88% over that range. The valid AIN range is 0.6 to 4.5 V, so above ~135 °C it saturates; pick a different NTC/series resistor if you need to read hotter. Accuracy is ±3% duty, ±1% with a 25 °C calibration.

**Option:** on one low-side driver, AIN can measure the DC bus instead (resistor divider from DC+ to DC-, Sec. 9.2.2.7.2, Fig. 9-12). That gives you an isolated bus-voltage reading for free. Remember the 200 µA source adds to the divider voltage.

If a driver's AIN is unused, tie it to COM.

---

## 4. Isolated bias supply (one per switch, 6 total)

Needs ~0.5 to 0.7 W at 40 kHz, so a 1 to 2 W part. From the TIDM-02014 reference design:

- **UCC14240-Q1:** 24 V input, >1.5 W, resistor-programmable VDD/VEE, regulated to ±1.3%, has enable and power-good pins. **Basic** isolation (3 kVRMS) only.
- **UCC14341-Q1:** the newer **reinforced** version, 15 V input.

Check which one matches our GLV bus voltage and the FSAE TS/GLV isolation rules. The reference design uses a pre-regulator (LM5158-Q1 SEPIC, 8 to 16 V in, 24 V out) feeding three UCC14240s. Off-the-shelf modules (Murata MGJ2, RECOM) in +18/-5 V are the simpler alternative.

---

## 5. Layout checklist (Sec. 11)

1. Driver as close as possible to the MOSFETs; keep each gate loop (OUTH/OUTL → R → gate → KS → COM) small and **identical for all three devices**.
2. Decoupling caps right at VDD/VEE/VCC pins.
3. COM goes to the Kelvin source, never to the power source copper.
4. **No copper under the driver body**; TI recommends a board slot under the package. The SOIC-16 DW gives >8 mm creepage; don't let pads or vias shrink it.
5. Ground plane on the input side. On the output side: a plane is OK for low-side drivers, but **not** recommended for high-side drivers (their COM is the switch node).
6. Without an output plane, route the DESAT and AIN returns to COM separately from the gate-current return.

---

## 6. Changes to our existing schematic (gate_drivers.kicad_sch)

It currently has 2× UCC21710QDWRQ1 (U1, U2). The UCC21750-Q1 is the same SOIC-16 DW package and pinout family, but pin 2 is **DESAT** (the 21710 has OC there). So:

- Swap the symbol/value to UCC21750QDWRQ1. The existing footprint should still fit, but confirm it against the package drawing in the datasheet.
- Add a drain-sense net for each driver's DESAT circuit: DC+ for the high side, the phase node for the low side.
- Add everything in sections 2 to 4 above.


## 7. Things to verify on the bench or with vendors

Results: **ADD DETAILS HERE**


1. Nexperia short-circuit withstand time (sets how small C_BLK must be).
2. DESAT diode Vf at 500 µA for the part you pick (shifts the trip point).
3. Real turn-on waveform at 4.7 Ω: adjust C_BLK, then RON/ROFF for overshoot vs. loss.
4. A UCC21750 EVM (UCC21750QDWEVM-025) is a cheap way to practice DESAT tuning before our board exists.
