<!-- book-nav -->
[📖 Book home](../../README.md) · [Start here](../start-here/README.md) · [Decisions](README.md) · [Glossary](../reference/glossary.md)

# Design reviews & meetings

Reviewers outside the team are kept anonymous in this book. The names are in the team's private meeting notes.

## Industry design review (2026-10)

| Topic | Feedback | What we did |
|---|---|---|
| Gate driver | Liked the UCC21750-Q1, which they have used before. Recommended DESAT over the OC pin, since OC needs a shunt. They moved away from the UCC5880-Q1 because of circuit problems and called it overkill for a first design. | Chose UCC21750-Q1 |
| Gate driver layout | 10–20 mm from driver to MOSFET counts as "very close". Use planes for the isolated sides of the driver. | Layout rule |
| Cooling | Use off-the-shelf cooling plates. | Evaluating small DigiKey plates |
| MCU | STM32 is a good choice if the team knows it and uses it across the car. | Kept STM32 |
| Power stage | Buy an off-the-shelf Wolfspeed half-bridge module to lower schedule risk. | Declined: modules cost over $3k; 60 discrete MOSFETs already bought. Revisit after testing. |
| Resolver | 50/50 between a resolver IC and a custom circuit. The IC is an easier drop-in. | Open |
| Testing | Do double pulse testing (waveforms, switching loss, overshoot) and inductive load testing on a three-phase inductor. A 600 V, 5 A supply covers most inductive testing before using the pack. | In [test plan](../testing.md) |

## Meeting notes template

Copy this for each review or sponsor meeting.

```markdown
### <Review name> (YYYY-MM-DD)

Attendees: <team members>; <reviewer roles, not names>

| Topic | Feedback | What we did |
|---|---|---|
|  |  |  |

Action items:
- [ ] <owner>: <action> (due YYYY-MM-DD)
```

<!-- book-nav -->
---

| ← Previous | Next → |
|:---|---:|
| [Decision log](README.md) | [Lessons & future work](../lessons-and-future-work.md) |
