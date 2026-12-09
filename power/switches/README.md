[← Book home](../../README.md) · [Power stage](../README.md)

# Switches & HV board

## MOSFET

**Nexperia NSF017120T1A0-QHP**: 1200 V, 17 mΩ SiC MOSFET in a top-side-cooled QDPAK package with a Kelvin source pin. **3 in parallel per switch**, 6 switches, **18 total**.

| Parameter | Per device | 3 in parallel |
|---|---|---|
| VDS rating | 1200 V | 1200 V (≥ 900 V, `HV-2`) |
| RDS(on) at 25 °C / 175 °C | 17 / 30 mΩ | ≈ 5.7 / 10 mΩ |
| Recommended VGS | +15…+18 V on, −5…0 V off | same |
| Abs max VGS | −10 / +22 V | same |
| QG(tot) at −5/+18 V | 196 nC | ≈ 590 nC |
| Rth(j-c) | 0.32 K/W max | |
| Short-circuit withstand time | **ADD DETAILS HERE** (not in datasheet, ask Nexperia) | |

Top-side cooling means the heat goes up into a cooling plate instead of through the FR-4 ([why](../README.md#pcb-material-and-busbars)). Estimated loss is ≈ 40 W per MOSFET at 20 kHz, full current and hot ([calculations](../README.md#loss-and-sizing-calculations)).

## HV half-bridge board

One half bridge per board, three boards per inverter. High-side switch Q13–Q15, low-side switch Q16–Q18, gate drivers U1 and U2, and connector J4 for the LV board.

> [!WARNING]
> These images are from `HV_mosfets_V1`, the first mock-up. U1 and U2 are still UCC21710 footprints; the design has moved to the UCC21750-Q1.

![HV board, isometric 3D render](imagesV1/pcb-iso.png)

*Isometric view. Wide copper pours carry DC+, the phase output and DC−, with bolt holes for busbars.*

![HV board, top 3D render](imagesV1/pcb-top.png)

*Top view. High side on the top row, low side on the bottom row, gate drivers and J4 on the right.*

### Layout

![HV board copper and silkscreen](imagesV1/pcb-layout.svg)

### Schematics

![HV board power stage schematic](imagesV1/HV_mosfets_V1.svg)

![HV board gate driver schematic](imagesV1/HV_mosfets_V1-Gate-Drivers.svg)

[📄 Full schematic (PDF)](imagesV1/HV_mosfets_V1-schematic.pdf)

### Board details

| | |
|---|---|
| Revision | V1 (mock-up) |
| Layers, thickness, copper weight | **ADD DETAILS HERE** |
| Board size | **ADD DETAILS HERE** |
| Fab house, order date | **ADD DETAILS HERE** |
| 900 V clearance / creepage plan (`HV-3`) | **ADD DETAILS HERE** |
| Current vs. time rating curve (`HV-4`, KSM 6) | **ADD DETAILS HERE** |

**ADD DETAILS HERE:** photos of the assembled board, and a revision history (rev, date, changes).

## In this folder

| Path | What's in it |
|---|---|
| `HV_mosfets_V1/` | KiCad project (**ADD DETAILS HERE** if it lives elsewhere) |
| `images/` | Renders and schematics, regenerated with [`scripts/export_kicad.sh`](../../scripts/export_kicad.sh) |
