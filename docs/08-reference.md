[← Book home](../README.md)

# Reference

## Datasheets & reference designs

Linked, not stored in the repo. Team copies are in Box.

| Document                                                             | Link                                                                                                                    |
| -------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| **TI TIDM-02014 SiC traction inverter reference design**             | [Design page](https://www.ti.com/tool/TIDM-02014) · [User guide (PDF)](https://www.ti.com/lit/ug/tiduf23a/tiduf23a.pdf) |
| Nexperia NSF017120T1A0-QHP (1200 V 17 mΩ SiC, QDPAK top-side cooled) | [nexperia.com](https://www.nexperia.com/) (search the part number)                                                      |
| TI UCC21750-Q1 isolated gate driver with DESAT                       | [Product page](https://www.ti.com/product/UCC21750-Q1)                                                                  |
| TI UCC14140-Q1 isolated DC-DC converter                              | [Product page](https://www.ti.com/product/UCC14140-Q1)                                                                  |
| Emrax 228 motor manual                                               | [Emrax 228](https://emrax.com/e-motors/emrax-228/#1482059527961-2c92c2ea-c5c5)                                          |
| STM32 datasheet                                                      | [STM32G474RET6](https://www.digikey.com/en/products/detail/stmicroelectronics/STM32G474RET6/10326780)                   |
| Cooling plate datasheet                                              | **ADD DETAILS HERE**                                                                                                    |

## Bill of materials ??

**ADD DETAILS HERE:** export the full BOM from KiCad, add suppliers, costs and alternates, and link the CSV here.

| Function           | Part                             | Qty         | Notes               |
| ------------------ | -------------------------------- | ----------- | ------------------- |
| SiC MOSFET         | Nexperia NSF017120T1A0-QHP       | 18 + spares | ~60 purchased       |
| Gate driver        | TI UCC21750-Q1 (UCC21750QDWRQ1)  | 6           | Two per half-bridge |
| Gate bias supply   | TI UCC14140-Q1 (UCC14140QDWNRQ1) | 6           | Two per half-bridge |
| MCU                | STM32G474RET6                    | 1           | One per Inverter    |
| DC link capacitors | **ADD DETAILS HERE**             |             | Film, ≥ 900 V       |
| Cooling plates     | **ADD DETAILS HERE**             |             |                     |
| Current sensors    | **ADD DETAILS HERE**             |             |                     |
| Resolver interface | **ADD DETAILS HERE**             |             |                     |

## Glossary

| Term              | Meaning                                                                                                    |
| ----------------- | ---------------------------------------------------------------------------------------------------------- |
| SiC               | Silicon carbide. Wide-bandgap semiconductor with lower switching loss than silicon at high voltage         |
| DESAT             | Desaturation detection: the gate driver turns the switch off if VDS rises too high while it's on (a short) |
| Kelvin source     | Separate source pin used only as the gate drive return                                                     |
| FOC               | Field-oriented control: regulates motor current in the rotor's reference frame                             |
| Resolver          | Analog rotary position sensor; needs excitation and demodulation                                           |
| AFE               | Analog front end: the circuit between a sensor and the ADC                                                 |
| Double pulse test | Two pulses into an inductor to measure switching energy and overshoot                                      |
| DC link           | Capacitor bank across the DC bus that supplies switching ripple current                                    |
| DC-DC             | Module that converts a DC voltage to another DC voltage                                                    |
| TS / GLV          | Tractive system (HV) / grounded low voltage (car's 12 V system)                                            |
| HV                | High Voltage. OSHA says HV is > 60V, BYU says HV is > 50V.                                                 |
| KSM               | Key success measure                                                                                        |
| CDR               | Conceptual Design Review                                                                                   |
| ESF               | FSAE Electrical Systems Form                                                                               |

## Editing this book

- Every folder has a `README.md`; GitHub shows it under the file list.
- Images go in an `images/` folder next to the page that uses them.
- Use relative links (`../power/README.md`).
- Name outside reviewers by role, not by person or company.
- Search for **ADD DETAILS HERE** to find gaps.
- Small edits: open the file on github.com and click the pencil.

**Formatting:** callouts (`> [!NOTE]`, `> [!WARNING]`), math (`$P = I^2 R$`), Mermaid diagrams (` ```mermaid `) and checklists (`- [ ]`) all render on GitHub.

**Board images** come straight from KiCad:

```bash
bash scripts/export_kicad.sh power/switches/HV_mosfets_V1 HV_mosfets_V1 power/switches/images
```

Needs KiCad 10's `kicad-cli` on your PATH (on Windows: Git Bash with `C:\Program Files\KiCad\10.0\bin` on PATH), or Docker.
