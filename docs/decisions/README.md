<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](README.md) · [Glossary](../reference/glossary.md)

# Decision log

One row per major decision. Newest first. Link to the page with the full trade study.

| Date | Decision | Status | Why | Details |
|---|---|---|---|---|
| 2026-10 | Gate driver: UCC21750-Q1 (DESAT) over UCC21710-Q1 (OC) and UCC5880-Q1 | ✅ decided | DESAT avoids a shunt; reviewers have used it; 5880 is overkill | [Gate drivers](../../power/gate_driver/README.md) |
| 2026-10 | MCU: STM32 | ✅ decided | Team familiarity, used across the car; design reviewers agreed | [Controls](../../controls/README.md) |
| 2026-10 | Cooling: off-the-shelf cooling plates | ❓ open | design review suggestion; small DigiKey plates look right | [Thermal](../../mechanical/README.md) |
| 2026-10 | Stay discrete vs Wolfspeed module | 🔁 revisit | Modules > $3k; 60 MOSFETs already bought | [Module vs discrete](../../power/module-vs-discrete.md) |
| 2026-10 | Resolver: IC vs custom | ❓ open | reviewers 50/50; IC is easier drop-in | [Controls](../../controls/README.md) |
| 2026-09-30 | HV stage: discrete NSF017120T1A0-QHP, 3 parallel per switch | ✅ decided | Stock found, cost, modularity | [Module vs discrete](../../power/module-vs-discrete.md) |
| 2026-09-30 | 3 side-mounted HV PCBs, LV board clips in | ✅ decided | Thermals, cost, modular in-house design | [Architecture](../architecture.md) |
| 2026-09 | PCB: FR-4 with top-side-cooled MOSFETs | ✅ decided | Cheap, thick dielectric, thick copper | [PCB & busbars](../../power/pcb-and-busbars.md) |
| — | Busbars: soldered/bolted vs copper core vs SMT | ❓ open | | [PCB & busbars](../../power/pcb-and-busbars.md) |

Design review feedback and meeting notes are on [Design reviews & meetings](reviews.md).

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Testing & validation](../testing.md) | [Design reviews & meetings](reviews.md) |
