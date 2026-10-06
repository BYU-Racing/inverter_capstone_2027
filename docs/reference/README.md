<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](../decisions/README.md) · [Glossary](glossary.md)

# Reference

## Datasheets & reference designs

Datasheets are linked, not stored in the repo. Team copies are in the Box folder.

| Document | Link |
|---|---|
| Nexperia NSF017120T1A0-QHP, 1200 V 17 mΩ SiC MOSFET (QDPAK, top-side cooled) | [nexperia.com](https://www.nexperia.com/) (search the part number) |
| TI UCC21750-Q1 isolated SiC gate driver with DESAT | [Product page](https://www.ti.com/product/UCC21750-Q1) |
| TI UCC21710-Q1 (previous candidate, OC pin) | [Product page](https://www.ti.com/product/UCC21710-Q1) |
| TI TIDM-02014 SiC traction inverter reference design | [Design page](https://www.ti.com/tool/TIDM-02014) · [User guide (PDF)](https://www.ti.com/lit/ug/tiduf23a/tiduf23a.pdf) |
| Infineon FS03MR12A7MA2B (module considered and rejected) | [infineon.com](https://www.infineon.com/) |

## Where things live

| Files | Location in the repo |
|---|---|
| HV half-bridge board (KiCad) | [`power/switches/`](../../power/switches/README.md) |
| Gate driver design notes | [`power/gate_driver/`](../../power/gate_driver/README.md) |
| LTspice switching simulation | `power/switches/` (`HV_switching.asc`) |
| Control board (KiCad) | [`controls/control_board/`](../../controls/control_board/README.md) |
| Firmware | [`controls/firmware/`](../../controls/firmware/README.md) |
| Resolver AFE (KiCad, LTspice) | [`controls/resolver_afe/`](../../controls/resolver_afe/README.md) |
| Mechanical CAD | [`mechanical/`](../../mechanical/README.md) |
| KiCad image export script | [`scripts/export_kicad.sh`](../../scripts/export_kicad.sh) |

## Tools

- [KiCad 10](https://www.kicad.org/)
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)
- [LTspice](https://www.analog.com/en/resources/design-tools-and-calculators/ltspice-simulator.html)

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Lessons & future work](../lessons-and-future-work.md) | [Glossary](glossary.md) |
