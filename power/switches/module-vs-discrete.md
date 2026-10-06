<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](../docs/start-here/README.md) · [Decisions](../docs/decisions/README.md) · [Glossary](../docs/reference/glossary.md)

# Module vs discrete

**Decision (2026-09-30):** build our own HV MOSFET stage from discrete NSF017120T1A0-QHP devices.

## Option A: off-the-shelf module (Infineon FS03MR12A7MA2B, 1200 V / 310 A SiC)

| Pros | Cons |
|---|---|
| Automotive rated | Over $500; expensive to replace if we blow it up |
| Drop-in design | Worry about stock and availability |
| Probably better thermal performance | Whole design revolves around one package |
| Planned availability to 2040 | LV pin insertion cycle rating is low |
| No mechanical busbar design | |
| Good isolation | |

## Option B: homemade discrete MOSFET stage

| Pros | Cons |
|---|---|
| Pick exact MOSFETs and specs | Lots of design time |
| Much more modular | Probably slightly worse thermals than a module |
| Custom case around our design | Case and cooling need more isolation work |
| Much cheaper to replace a failed MOSFET | Possibly higher initial cost |
| Can still be automotive rated | |

## Why discrete

We found good stock of the NSF017120T1A0-QHP and bought about 60 of them. Cost and modularity are much better with the discrete design.

At an industry design review, the reviewers suggested an off-the-shelf Wolfspeed half-bridge module as lower risk for our timeline. Those modules cost over $3k (and even the Infineon option is over $500), which is outside our budget. We already have HV board mock-ups ready to order, so we are continuing with discrete. Our faculty advisor expects we may move to a module after testing the discrete design; the team agreed to stay discrete unless testing shows we need to change.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Power stage](README.md) | [MOSFET selection](switches/README.md) |
