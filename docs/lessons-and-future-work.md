<!-- book-nav -->
[📖 Book home](../README.md) · [Start here](start-here/README.md) · [Decisions](decisions/README.md) · [Glossary](reference/glossary.md)

# Lessons & future work

Write down what you learned while it's fresh. The next team will thank you.

## Lessons learned so far

- **Check part availability before designing around it.** Stock of the NSF017120T1A0-QHP is what made the discrete design possible; a module that goes out of stock can sink the project.
- **Industry reviewers are worth it.** One review changed our gate driver (DESAT over OC) and pointed us at off-the-shelf cooling plates.
- **Pick the protection scheme before the part.** We started on the UCC21710 (OC pin) and switched to the UCC21750 (DESAT) because OC needs a shunt in the power path.

## Open questions for the next team

- Resolver: dedicated IC or custom?
- Busbars: soldered/bolted, copper-core PCB, or SMT busbars?
- Should a later revision move to an off-the-shelf half-bridge module once the discrete design is characterized? Our faculty advisor expects that might happen.
- Is a 48 MHz STM32 enough for FOC at 20–50 kHz, or do we need a faster part?

## Ideas for future revisions

- Characterize real switching losses with double pulse tests and update [calculations](../power/calculations.md).
- Add phase current sensing redundancy and a hardware overcurrent comparator.
- Move to a laminated busbar for lower DC link loop inductance.
- Log inverter data over CAN to the car's data logger.

> [!TIP]
> **Keep this page alive**
>
> Add a dated entry every time something goes wrong or surprises you.

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Design reviews & meetings](decisions/reviews.md) | [Reference](reference/README.md) |
