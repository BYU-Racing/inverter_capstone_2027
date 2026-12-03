[← Book home](../README.md)

# Bring-up & testing

Testing is staged so each step de-risks the next. Don't move to the next stage until the current one passes.

```mermaid
flowchart LR
  A[Board inspection] --> B[LV power only]
  B --> C[High voltage low current test]
  C --> D[High current low voltage test]
  D --> E[Double pulse test]
  E --> F[Inductive load<br/>3-phase inductor]
  F --> G[Dummy load]
  G --> H[Locked rotor]
  H --> I[Emrax 228<br/>up to 80 kW]
```

## Stage checklists

The checks below are a suggested starting point. Replace them with the team's real procedure as it's written.

### 1. Board inspection (unpowered)

- [ ] Solder joints on the QDPAK MOSFETs; no bridges on gate driver pins
- [ ] DC+ to DC−, DC+ to phase, and phase to DC− are not shorted
- [ ] LV side to HV side is open (insulation test at **ADD DETAILS HERE** V)
- [ ] Each MOSFET's gate to Kelvin source reads its gate network, not a short

### 2. LV power only (no HV)

- [ ] LV rails correct from a current-limited supply
- [ ] Each isolated bias supply reads +18 V / −5 V relative to its Kelvin source
- [ ] Gate driver RDY goes high
- [ ] Clean +18 / −5 V gate edges on each MOSFET with PWM running
- [ ] Dead time measured between high and low side gates: **ADD DETAILS HERE** ns
- [ ] Commanding both high and low side on keeps both off (interlock)
- [ ] Forced DESAT trip gives soft turn-off and FLT reaches the MCU; RST/EN clears it

### 3. Double pulse test

Recommended at our industry design review. Characterizes one switch at real voltage and current.

- Measure: VDS, ID, VGS waveforms; turn-on and turn-off energy; overshoot and ringing
- Setup (inductor value, bus voltage, current, probes): **ADD DETAILS HERE**
- Results: **ADD DETAILS HERE** (link to test report)

### 4. Inductive load

Drive a three-phase inductor from the inverter. A **600 V, 5 A supply** covers most inductive testing before moving to the battery pack.

- Setup: **ADD DETAILS HERE**
- Results: **ADD DETAILS HERE**

### 5–7. Dummy load, locked rotor, Emrax 228

**ADD DETAILS HERE:** procedure, operating points, data logged, pass criteria (KSMs 1, 2, 3, 7, 9).

## Test results

| Date | Test | KSM / requirement | Result | Report |
|---|---|---|---|---|
| **ADD DETAILS HERE** | | | | |

<details>
<summary>Test report template (click to expand)</summary>

```markdown
# Test report: <test name>

Date: · Tested by: · Hardware revs: · Firmware commit: · Requirement/KSM: · Result: Pass / Fail

## Purpose
## Setup (equipment, wiring, limits)
## Procedure
## Results (waveform screenshots, measured vs expected)
## Conclusions and next steps
```

</details>
