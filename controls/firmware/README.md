# Inverter Control Firmware

Embedded motor-control firmware for the BYU Racing inverter capstone project, targeting the **STM32G474RET6**.

The firmware is designed to implement Field-Oriented Control (FOC) of a three-phase motor using phase-current measurements, resolver position feedback, and synchronized PWM generation. It also provides operating-state management, CAN communication, and fault handling.

## Project Status

**Stage: architecture definition and initial development.**

This README describes the intended software organization and development plan. Modules are not considered operational until their implementation and validation are documented.

Build instructions, peripheral assignments, and test results will be added as hardware and firmware integration progresses.

## Target MCU

**STMicroelectronics STM32G474RET6**

The selected MCU provides processing, analog, and timer peripherals suited to real-time inverter control.

| Feature | Specification |
|---------|---------------|
| CPU | 32-bit Arm Cortex-M4, up to 170 MHz |
| Mathematical support | Single-precision FPU and DSP instructions |
| Hardware accelerators | CORDIC and FMAC |
| Flash | 512 KB |
| SRAM | 128 KB total |
| ADCs | Five 12-bit ADCs |
| Motor-control timers | Three advanced motor-control timers |
| High-resolution timing | HRTIM |
| PWM protection | Hardware dead-time generation and break inputs |
| CAN | Three FDCAN controllers |
| Data transfer | DMA |
| Execution monitoring | Independent and window watchdogs |

Peripheral selection and pin assignments will be documented for the final board configuration. Available MCU features do not imply that every peripheral will be used.

Reference: [ST STM32G474RE product documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32g474re.html).

## Directory Structure

```text
firmware/
├── app/          Motor-control coordination and operating states
├── config/       Inverter limits and motor parameters
├── control/      FOC algorithms and mathematical transformations
├── drivers/      Hardware peripheral interfaces
├── platform/     MCU startup, clocks, and platform integration
├── safety/       Fault tracking and shutdown coordination
├── main.c        Initialization and application entry point
└── README.md
```

## Software Architecture

The application layer coordinates measurements, control calculations, and hardware updates. Control algorithms operate on explicit inputs and outputs, while drivers handle peripheral access.

```mermaid
flowchart TD
    MAIN["main.c"] --> APP["app: motor control and state machine"]
    APP --> CONTROL["control: FOC algorithms"]
    APP --> DRIVERS["drivers: peripheral interfaces"]
    APP <--> SAFETY["safety: fault manager"]
    SAFETY --> DRIVERS
    DRIVERS --> PLATFORM["platform: STM32 integration"]
    PLATFORM --> MCU["STM32G474RET6"]
```

The diagram shows software responsibilities. Hardware fault signals must also be able to disable PWM through the configured protection path without waiting for application execution.

## Module Responsibilities

### Application — `app/`

Coordinates motor operation and controls transitions between operating states.

| Module | Responsibility |
|--------|----------------|
| `motor_control` | Acquire measurements through drivers, execute FOC, and request PWM updates when operation is permitted. |
| `state_machine` | Manage operating states, transition conditions, and permissions to enable inverter switching. |

Proposed states include initialization, idle, running, and fault. Final states and transition conditions will be defined during implementation.

### Configuration — `config/`

Centralizes hardware settings, motor parameters, and operating limits.

| File | Contents |
|------|----------|
| `inverter_config.h` | PWM settings, measurement scaling, inverter limits, and board-specific configuration. |
| `motor_config.h` | Motor parameters, pole-pair count, and motor-specific control settings. |

Parameters must include units and be checked against the connected hardware before powered testing.

### Control Algorithms — `control/`

Implements control mathematics independently of hardware registers and vendor HAL calls.

| Module | Responsibility |
|--------|----------------|
| `clarke` | Convert phase currents into stationary α/β coordinates. |
| `park` | Implement the Park and inverse Park transforms between α/β and d/q coordinates. |
| `pi_controller` | Implement PI regulation with output limits and anti-windup behavior. |
| `svpwm` | Convert α/β voltage commands and DC-bus voltage into three-phase duty cycles. |
| `foc` | Combine transforms, current regulation, and modulation into one control calculation. |

Interfaces should explicitly define units, coordinate conventions, limits, and the control-loop sample period.

### Hardware Drivers — `drivers/`

Encapsulates peripheral configuration and hardware access.

| Module | Responsibility |
|--------|----------------|
| `adc` | Acquire phase-current, DC-bus voltage, and other analog measurements. |
| `can` | Provide CAN message transmission and reception. |
| `gpio` | Manage digital inputs and outputs, including status and enable signals. |
| `pwm` | Configure switching timing, update duty cycles, and control PWM output enable. |
| `resolver` | Interface with the selected resolver acquisition hardware and provide position feedback and status. |
| `watchdog` | Configure and service watchdog peripherals according to application health requirements. |

The resolver acquisition and signal-processing approach will be documented once its hardware interface is finalized.

### Safety — `safety/`

| Module | Responsibility |
|--------|----------------|
| `fault_manager` | Track active and latched faults, request shutdown, and enforce fault-clear conditions. |

Fault handling takes priority over normal motor operation. Fault recovery must occur through defined state transitions; clearing a fault must not automatically restart the motor.

### Platform Support — `platform/`

Contains or integrates MCU-specific support:

- Startup code and interrupt-vector definitions.
- System clock configuration.
- Linker scripts and memory layout.
- Vendor HAL, low-level libraries, and generated initialization code.

The location and ownership of generated files will be documented when the build system is established.

### Entry Point — `main.c`

Initializes the platform and application modules, establishes a safe startup state, and starts application execution.

The intended execution model separates time-critical control work from background tasks:

| Execution context | Intended work |
|-------------------|---------------|
| Synchronized control interrupt | Process measurements, execute FOC, and prepare PWM updates. |
| Main loop or background execution | Process communications, diagnostics, and supervisory tasks. |
| Hardware protection path | Disable switching in response to configured critical faults. |

The interrupt source, priorities, and control frequency remain to be defined.

## FOC Control Sequence

Each control iteration is intended to:

1. Read synchronized phase-current measurements and rotor position.
2. Apply measurement scaling, offsets, and validity checks.
3. Determine the rotor electrical angle.
4. Apply the Clarke transform to obtain α/β currents.
5. Apply the Park transform to obtain d/q currents.
6. Calculate errors between commanded and measured d/q currents.
7. Execute the PI current controllers to obtain d/q voltage commands.
8. Apply voltage limits and the inverse Park transform.
9. Calculate phase duty cycles using SVPWM.
10. Submit duty cycles for the configured PWM update event.

Electrical-angle calculation must account for motor pole pairs, resolver configuration, rotation direction, and calibrated position offset.

ADC triggering, measurement availability, control execution, and PWM updates must follow a defined timing schedule. Execution time must be measured against that schedule before closed-loop operation.

## Development Guidelines

- Keep control algorithms independent of hardware access.
- Use the application layer to coordinate control and driver modules.
- Keep interrupt execution bounded and nonblocking.
- Define units and valid ranges at module interfaces.
- Document data shared between interrupts and background execution.
- Define current polarity, phase order, and angle conventions consistently.
- Enable switching only when the operating state and fault status permit it.
- Keep configuration values centralized and traceable to hardware requirements.

## Build, Flash, and Debug

Instructions are pending toolchain and platform integration.

This section will document:

- Required tools and versions.
- Target board and MCU configuration.
- Build commands and output files.
- Programming and debugging connections.
- Flashing and debugging procedures.

## Development Milestones

These milestones define the proposed sequence of work; they do not indicate completion.

| Stage | Deliverables |
|-------|--------------|
| 1. Platform bring-up | Establish toolchain, build, flashing, debugging, clocks, and GPIO operation. |
| 2. Safe output control | Verify startup output states, PWM disable, basic fault handling, and hardware shutdown. |
| 3. PWM generation | Verify frequency, polarity, complementary outputs, and dead time with the power stage disabled. |
| 4. Measurement acquisition | Implement ADC acquisition, current and voltage calibration, and PWM-synchronized sampling. |
| 5. Position feedback | Integrate resolver feedback and verify direction, scaling, validity, and angle offset. |
| 6. Communications | Implement CAN commands, status reporting, and command-timeout behavior. |
| 7. Algorithm verification | Verify Clarke/Park transforms, PI controllers, voltage limiting, and SVPWM independently. |
| 8. Controlled motor bring-up | Validate phase order and perform limited open-loop testing under approved test conditions. |
| 9. Closed-loop current control | Integrate FOC, tune current controllers, and verify execution timing. |
| 10. Supervisory control | Add torque-command handling and speed control as required. |
| 11. Integrated validation | Verify protection behavior, operating limits, thermal performance, and repeatability. |

Fault protection is developed and tested throughout integration.

## Validation

Validation will cover:

- Transform accuracy using known input vectors and round-trip checks.
- PI saturation, anti-windup, and recovery behavior.
- ADC scaling, offsets, and sampling alignment.
- Resolver direction, electrical-angle alignment, and invalid-feedback handling.
- PWM frequency, polarity, dead time, and shutdown behavior.
- State transitions, command timeouts, and fault recovery.
- Worst-case control execution time and missed-deadline behavior.
- Motor operation under staged voltage, current, and speed limits.

Test records should identify the firmware revision, hardware configuration, procedure, acceptance criteria, and results.

## Branch Naming

Use lowercase, hyphen-separated names:

| Prefix | Purpose | Example |
|--------|---------|---------|
| `feature/` | New functionality | `feature/adc-trigger` |
| `fix/` | Bug fixes | `fix/pwm-timing` |
| `test/` | Tests and validation support | `test/park-transform` |
| `docs/` | Documentation changes | `docs/software-architecture` |

## Safety

This firmware is intended to control a high-power three-phase inverter.

Powered testing must follow the team's electrical safety procedures and staged low-voltage bring-up process. Verify output-disable behavior, hardware protection, and configured operating limits before energizing the power stage.