# HV MOSFET Board: Drain to Source Creepage and Clearance (600 V)

## Quick answer:

For a board with **only tractive system (HV) circuitry on it**, the FSAE EV.6.5.7 spacing table does not apply. Spacing between HV nodes is set by IPC-2221B and IEC 60664-1.

| Location | Creepage (CPG) | Clearance (CLR) |
|---|---|---|
| **Outer layers, uncoated (design rule)** | **3.2 mm** | **3.0 mm** |
| Outer layers, conformal coated (only if space forces it) | 1.1 mm minimum | 1.1 mm minimum |
| Internal layers | N/A | 0.5 mm minimum |

- CPG 3.2 mm comes from IEC 60664-1 (630 V, PD2, printed boards). CLR 3.0 mm comes from IPC-2221B Table 6-1, column B2, at 600 V.
- If your laminate does not qualify for the IEC printed-board column, CPG goes to 6.3 mm. Check the CTI.
- If the board also carries any GLV circuitry (for example, the primary side of the gate driver isolators), the FSAE table applies across that barrier. See Section 4.

---

**Scope:** Spacing between drain and source copper on the inverter power stage PCB (SiC MOSFETs, 600 V DC bus).
**Insulation type:** Functional. Drain and source are both in the tractive system, so basic or reinforced insulation is not required between them. (TS to GLV is a different case. See Section 4.)
**Design voltage:** 600 V DC.

---

## 1. Summary: Spacing to Use at 600 V

| Location | IPC-2221B | IEC 60664-1 (PD2) | **Use** |
|---|---|---|---|
| Outer layers, uncoated | 3.0 mm (B2) | 3.2 mm creepage (printed wiring) | **3.2 mm** |
| Outer layers, conformal coated | 1.1 mm (B4 / A5) | See IEC 60664-3 for coated boards | **1.1 mm minimum, 3.2 mm preferred** |
| Internal layers | 0.5 mm (B1) | N/A (solid insulation) | **0.5 mm minimum** |
| Clearance through air | 3.0 mm (B2 covers air and surface) | About 0.2 mm (functional, PD2) | Covered by the 3.2 mm surface rule |

Creepage drives the outer layer spacing. Clearance on its own comes out much smaller at this voltage.

---

## 2. IPC-2221B Table 6-1 (Electrical Conductor Spacing)

**How it works:** Use the 301 to 500 V row, then add the per-volt value for every volt above 500 V. IPC values are based on **peak** DC or AC voltage between the conductors.

| Column | Meaning | 301-500 V | Per volt above 500 V | **At 600 V** |
|---|---|---|---|---|
| B1 | Internal conductors | 0.25 mm | 0.0025 mm/V | 0.25 + (100 x 0.0025) = **0.50 mm** |
| B2 | External, uncoated, sea level to 3050 m | 2.5 mm | 0.005 mm/V | 2.5 + (100 x 0.005) = **3.0 mm** |
| B4 | External, permanent polymer coating | 0.8 mm | 0.00305 mm/V | 0.8 + (100 x 0.00305) = **1.1 mm** |
| A5 | External, conformal coating over assembly | 0.8 mm | 0.00305 mm/V | 0.8 + (100 x 0.00305) = **1.1 mm** |

Notes:
- B2 applies up to 3050 m. Provo (about 1400 m) and FSAE Michigan are both well below that, so B3 (high altitude) does not apply.
- Columns A6 and A7 cover external component leads and terminations (uncoated and coated). Check those rows for the MOSFET pins themselves.
- IPC-2221C (2025) is now out. Confirm whether your team or school copy is B or C. The Table 6-1 method is the same.

**References**
- IPC-2221B, *Generic Standard on Printed Board Design*, Section 6.3 and Table 6-1 (purchase from IPC: https://www.ipc.org)
- Worked 600 V B1 example (0.25 mm + 100 V x 0.0025 mm = 0.50 mm), Siemens: https://blogs.sw.siemens.com/electronic-systems-design/2025/04/29/pcb-high-voltage-spacing-what-every-engineer-should-know/
- Same worked example, Altair PollEx IPC rule page: https://help.altair.com/pollex/topics/pollex/verification/dfe_ipc_material_r.htm
- Table 6-1 values (301-500 V row and per-volt row): https://protoexpress.com/?p=848
- Explanation of the over-500 V per-volt method, Altium: https://resources.altium.com/p/using-an-ipc-2221-calculator-for-high-voltage-design

---

## 3. IEC 60664-1 (Insulation Coordination)

### 3.1 Creepage (Table F.5 in the 2020 edition, Table F.4 in the 2007 edition)

Creepage is sized by **RMS working voltage** (use the DC value for DC), pollution degree, and material group (CTI). Use the **630 V** row for a 600 V bus.

| Working voltage | PD1, printed boards | **PD2, printed boards** | PD2, other materials (I / II / III) |
|---|---|---|---|
| 630 V | 1.8 mm | **3.2 mm** | 3.2 / 4.5 / 6.3 mm |

**Pollution degree:** PD2 (non-conductive pollution, with occasional condensation). This is the right assumption for a sealed enclosure in a car, because the enclosure stops water and dirt but not condensation.

**Material group (CTI):**

| Group | CTI |
|---|---|
| I | 600 or more |
| II | 400 to 599 |
| IIIa | 175 to 399 |
| IIIb | 100 to 174, or not specified |

Most FR4 is group IIIa. Get the CTI from your laminate datasheet or fab house. Read the notes under the table in your copy of the standard: the reduced "printed boards" column has restrictions on when it can be used under PD2. If your board does not qualify, the "other materials, group III" column applies, which is **6.3 mm** at 630 V.

### 3.2 Clearance

Clearance through air for functional insulation is small at 600 V. The steady-state / recurring peak table gives about 0.2 mm at 800 V peak for PD2. The 3.2 mm creepage requirement covers this, so clearance does not set your layout.

**References**
- IEC 60664-1:2020, *Insulation coordination for equipment within low-voltage supply systems, Part 1: Principles, requirements and tests* (purchase from IEC webstore: https://webstore.iec.ch)
- Creepage table values (630 V row: printed boards PD1 1.8 mm, PD2 3.2 mm; other materials 3.2 / 4.5 / 6.3 mm), EMA: https://www.ema-eda.com/ema-resources/blog/pcb-clearance-and-creepage-distance-table/
- CTI material groups and IEC 60664-1 creepage explanation, TI SLUP419 *Demystifying Clearance and Creepage Distance for High-Voltage End Equipment*: https://www.ti.com/lit/pdf/slup419
- IEC 60664-1:2020 applied to an automotive power module, Infineon: https://community.infineon.com/t5/Knowledge-Base-Articles/Insulation-Coordination-in-Automotive-Power-Module-IEC60664-1-2020/ta-p/865520
- Clearance table values for steady-state and recurring peak voltages, MINMAX: https://www.minmaxpower.com/en/resource/clearance-creepage-pcb-design

---

## 4. FSAE Rule EV.6.5.7 (TS to GLV on the Same PCB)

EV.6.5.7 is triggered only when TS and GLV are on the same circuit board. Therefore:

- **On a TS-only board, the rule does not apply.** It sets no minimum between two TS nodes (drain to source, DC+ to DC-, phase to phase). The FSAE requirement that still applies is that all TS components must be rated for the maximum TS voltage (EV.5.2.1 in the annotated text). Your board spacing is how you show that rating, so use Sections 2 and 3.
- **The gate driver secondary side counts as TS.** It is referenced to the MOSFET source, so it can sit on a TS-only board with no FSAE spacing requirement.
- **If anything GLV is on the board, the rule applies across that boundary.** That includes the isolator primary side, the PWM inputs from the controller, the GLV supply input to the isolated DC/DC converters, and any temperature sensing that goes back to GLV. Use the table below at the isolation barrier, and keep the TS and GLV areas clearly marked.
- **The 4 mm value only counts under conformal coating.** On an uncoated board the TS to GLV requirement is 12.7 mm over the surface, or 9.5 mm through air with a cut in the board.

Inspectors will check this rule.

| Voltage | Over surface | Through air (cut in board) | Under conformal coating |
|---|---|---|---|
| 300-600 V DC | 12.7 mm | 9.5 mm | 4 mm |

EV.6.5.7 also requires TS and GLV areas on the same board to be separate, clearly defined, and clearly marked. EV.6.5.8 requires the team to be able to show spacing on team-built equipment (spare boards or photos if the board is not accessible).

**References**
- Formula SAE Rules 2026, Version 1.0 (official PDF from FSAE Online): https://www.fsaeonline.com/cdsweb/gen/DownloadDocument.aspx?DocumentID=278fd4d7-aa27-4e33-bc4a-090148e662a0
- Annotated EV.6 text with the spacing table (UNCA): https://sites.google.com/unca.edu/electrical/annotated-rules/ev-6-electrical-system

The annotated page does not state its rules year. Confirm the rule number and values in the official 2026 PDF before putting them in the ESF.

---

## 5. Layout Checks Beyond the Tables

- **Package creepage.** The QDPAK drain tab to source/Kelvin pin spacing is fixed by the package and may be less than 3.2 mm. Check the Nexperia package drawing. If it is short, use conformal coating or a routed slot between the pads.
- **Cold plate and busbars.** Check spacing from drain copper and busbars to the cold plate, enclosure, and mounting hardware. If the cold plate is tied to chassis or GLV ground, that gap is TS to GLV and Section 4 applies, not Section 1.
- **Switching overshoot.** IPC is based on peak voltage. If drain-source overshoot pushes the peak well above 600 V, recompute Table 6-1 at the measured peak (for example, B2 at 800 V is 4.0 mm).
- **Board edge and mounting holes.** Count paths around the board edge and to plated or metal mounting hardware.

---

*Values were checked against the linked sources. Confirm them against your own copies of IPC-2221B and IEC 60664-1 before you lock the design rules.*
