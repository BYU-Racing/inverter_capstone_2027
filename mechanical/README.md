[← Book home](../README.md)

# Mechanical & thermal

Enclosure, cooling, busbars and mounting.

## Requirements

| ID | Requirement | Target |
|---|---|---|
| `M-1` | Mounting | Uses existing vehicle mounting holes |
| `M-2` | Waterproofing | Passes FSAE rain test |
| `M-3` | MOSFET temperature | < 150 °C at 80 kW continuous |
| `M-4` | HV interface | Works with current HV system |
| `M-5` | Weight | < 30 lb |
| `M-6` | Everything else | < 100 °C at 80 kW continuous |

## Cooling

- **Top-side-cooled MOSFETs**: heat goes up into a cooling plate, not through the FR-4.
- **Off-the-shelf cooling plates**, suggested at our industry design review. DigiKey has small plates that look right for our layout.
- Each of the three side-mounted HV boards sits against its own cooling surface.
- **Thermal budget:** at ≈ 40 W per MOSFET, the path from MOSFET case to coolant must be **≤ ≈ 1.9 K/W per device** with 60 °C coolant ([calculation](../power/README.md#total-and-junction-temperature)).

| Item | Details |
|---|---|
| Cooling plate part and thermal resistance | **ADD DETAILS HERE** |
| Thermal interface material and electrical isolation layer | **ADD DETAILS HERE** |
| Coolant, flow rate, inlet temperature | **ADD DETAILS HERE** |
| Thermal model results | **ADD DETAILS HERE** |

## Enclosure

| Item | Details |
|---|---|
| Material and construction | **ADD DETAILS HERE** |
| Sealing and connectors (rain test) | **ADD DETAILS HERE** |
| HV clearance to case (900 V) | **ADD DETAILS HERE** |
| Mounting to existing points | **ADD DETAILS HERE** |
| Weight estimate | **ADD DETAILS HERE** |

**ADD DETAILS HERE:** enclosure renders (save to `mechanical/images/`).

## Busbars

Options are on the [Power stage](../power/README.md#busbar-options-open) page. **ADD DETAILS HERE:** chosen design, material, cross-section, CAD renders.

## In this folder

**ADD DETAILS HERE:** list the CAD files (native and STEP) and what each one is.
