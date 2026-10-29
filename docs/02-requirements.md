[← Book home](../README.md)

# Requirements

Three layers, in priority order: **FSAE rules** (or the car can't compete), **key success measures** agreed with our sponsors, and the detailed **requirements matrix**. Other pages tag requirements by ID (`HV-2`, `LV-4`, KSM 12).

## FSAE rules that drive the design

| Rule topic              | Requirement                              | Impact on the inverter                      | 2027 FSAE Rule |
| ----------------------- | ---------------------------------------- | ------------------------------------------- | -------------- |
| Maximum power           | ≤ 80 kW from the accumulator             | Sized for 80 kW; power limit in firmware    | EV.3.3.1       |
| Maximum TS voltage      | ≤ 600 VDC                                | HV parts and clearances designed for 900 V  | EV.3.3.2       |
| TS isolation            | TS galvanically isolated from GLV        | Isolated LV board, gate drivers and sensing | EV.7.5.1       |
| Rain test               | Pass the rain test                       | Waterproof enclosure, sealed connectors     | EV.7.1.3       |
| Electrical Systems Form | Motor controller documented and approved | This book supports the ESF                  | EV.2.1         |

[2027 FSAE Rules](https://www.fsaeonline.com/cdsweb/gen/DownloadDocument.aspx?DocumentID=da79bcb4-0935-4f7b-83d7-0dbb8ce68d38)

## Key success measures

| # | Category | Measure | Target | Verification |
|---|---|---|---|---|
| 1 | Performance | Continuous power | 80 kW | Full power test, logged DC V and I |
| 2 | Thermal | MOSFET temperature | < 150 °C at 80 kW | Thermal model, then logged temperature |
| 3 | Thermal | Everything else | < 100 °C at 80 kW | Thermocouples, thermal camera |
| 4 | HV | Component voltage rating | ≥ 900 V | BOM and datasheet audit |
| 5 | HV | Clearance and creepage | Designed for 900 V | PCB DRC, inspection |
| 6 | Performance | Current | 200 A max, with current vs. time curve | Derating analysis, staged tests |
| 7 | Performance | Switching frequency | Configurable 20–50 kHz | Firmware config, scope |
| 8 | Protection | Bus over/under voltage | Detects and safely disables output | Fault injection at bench voltage |
| 9 | Control | Motor control | STM32 FOC with resolver runs the Emrax 228 | Bring-up, dummy load, locked rotor, motor |
| 10 | Control | Sensing | Thermal, voltage, current to MCU and CAN | Calibration against reference |
| 11 | Integration | Communication | CAN; USB-C for programming | Test on vehicle CAN |
| 12 | HV | HV/LV isolation | LV board galvanically isolated | Insulation resistance test, ESF review |
| 13 | Mechanical | Weight | < 30 lb | Scale |
| 14 | Mechanical | Waterproofing | Passes rain test | Water spray test |
| 15 | Integration | Vehicle fit | Existing mounts and HV interface | Fit check |
| 16 | Business | Serviceability | Board-level replaceable, all deliverables done | Docs review, tests run by an outsider |

Sponsor approval of KSMs: **ADD DETAILS HERE** (date, link to approval email).

## Requirements matrix

| ID | Subsystem | Requirement | Target |
|---|---|---|---|
| M-1 | Mechanical | Mounting | Uses existing vehicle mounting holes |
| M-2 | Mechanical | Waterproofing | Passes rain test |
| M-3 | Mechanical | MOSFET temperature | < 150 °C at 80 kW continuous |
| M-4 | Mechanical | HV interface | Works with current HV system |
| M-5 | Mechanical | Weight | < 30 lb |
| M-6 | Mechanical | Other temperatures | < 100 °C at 80 kW continuous |
| HV-1 | HV board | Over/under voltage protection | Across full 80 kW range |
| HV-2 | HV board | Voltage rating | 900 V on all HV components |
| HV-3 | HV board | Clearance | Designed for 900 V |
| HV-4 | HV board | Current | 200 A max, with current vs. time curve |
| HV-5 | HV board | Power limit | 80 kW |
| HV-6 | HV board | Switching frequency | 20–50 kHz |
| LV-1 | LV board | Microcontroller | STM32 (is 48 MHz enough? **ADD DETAILS HERE**) |
| LV-2 | LV board | Motor control | Reads resolver, outputs PWM (FOC) |
| LV-3 | LV board | Communication | CAN, USB-C |
| LV-4 | LV board | Isolation | Isolated from HV per FSAE rules |
| LV-5 | LV board | Sensing | Thermal, voltage, current |
| LV-6 | LV board | Position feedback | Resolver |

The master copy is the team's requirements spreadsheet. Keep this table in sync.
