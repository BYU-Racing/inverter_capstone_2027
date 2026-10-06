<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](start-here/README.md) · [Decisions](decisions/README.md) · [Glossary](reference/glossary.md)

# Bill of materials

> [!IMPORTANT]
> **TODO**
>
> Generate from KiCad (`kicad-cli sch export bom`) and add suppliers, costs and approved alternates. Keep the master copy in the repo as CSV and link it here.

## Key parts so far

| Function | Part | Qty per inverter | Notes |
|---|---|---|---|
| SiC MOSFET | Nexperia NSF017120T1A0-QHP | 18 (+ spares) | ~60 purchased |
| Gate driver | TI UCC21750-Q1 (UCC21750QDWRQ1) | 6 | One per switch |
| Isolated gate bias supply | TBD (e.g. TI UCC14240-Q1, or a +18/−5 V module) | 6 | One per switch |
| MCU | STM32 (part TBD) | 1 | LV board |
| Cooling plate | TBD (off-the-shelf) | TBD | |
| DC link capacitors | TBD, film, ≥ 900 V | TBD | Sized for ≈ 92 A RMS ripple |

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Glossary](reference/glossary.md) | [Editing this book](reference/contributing.md) |
