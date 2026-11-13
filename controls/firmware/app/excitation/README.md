# Resolver excitation: first bench build

This standalone STM32G474RET6 image drives **PA0 / TIM2_CH1 / AFE_PWM**.
The resolver board receives this at **EXC_PWM_IN**. The pin carries PWM;
the resolver board filters and amplifies it to produce the excitation sine.

## Build

From `controls/firmware`:

```sh
make -f Makefile.excitation
```

Flash `build-excitation/resolver_excitation.elf` with your usual STM32 programmer.
This is a complete replacement bench image, not an additional task in the normal
firmware. The normal Makefile and CubeMX-generated configuration are unchanged.
Do not add `main_excitation.c` to the normal application build: it has its own
main, SysTick handler and clock setup. This target deliberately does not start
the normal application or watchdog. It assumes a normal reset/boot and no
independently enabled watchdog requiring service.

## Timing and initial amplitude

- Timer clock: 170 MHz, validated before start (nominal HSI/PLL clock).
- TIM2 prescaler: 0; ARR: 249; PWM rate: 680 kHz (1.471 us period).
- Table: 68 entries; sine repetition: 10 kHz (100 us period).
- DMA1 Channel 2, request TIM2_UP, circular, 32-bit memory/peripheral transfers.
- A TIM2 update requests one transfer into CCR1 each PWM period. CCR1 preload
  makes a duty change apply at a period boundary; no per-sample IRQ is used.
- Startup primes the active CCR with entry 0, preload with entry 1, and starts
  DMA at entry 2. This avoids duplicating/skipping a table entry at startup.
- Initial modulation is **0.20**: CCR values 100..150 out of 250 counts,
  giving **40..60% duty**. The mean duty is 50%.
- At nominal 3.3 V logic level, an ideal unity-gain low-pass would produce
  approximately 1.65 V midpoint and 0.33 V peak sine before board gain/loading.
  This does not specify the actual resolver winding voltage.
- Frequencies inherit the internal oscillator's tolerance; these are nominal
  rates, not a measurement or crystal-accuracy guarantee.

Change `Excitation_Start(0.20f)` in `main_excitation.c` for a different amplitude,
then rebuild. Valid modulation is finite 0..0.95. Zero modulation still outputs
50% PWM; it does not stop excitation. `Excitation_Stop()` stops TIM2/DMA and
forces PA0 low. Stop before changing modulation; do not rewrite the table while
DMA is running. This module owns TIM2 and DMA1 Channel 2 exclusively.

## First measurement

1. Run the control board and probe PA0 relative to control-board ground. Expect
   approximately 0..3.3 V pulses at 680 kHz, duty cycling 40..60% every 100 us.
2. At the resolver board, compare EXC_PWM_IN with PA0. Then measure the
   conditioned excitation **differentially between EXC_OUT+ and EXC_OUT-** with
   suitable differential measurement equipment. Neither output is necessarily
   ground; do not ground an excitation output through a scope ground clip.
3. Check 10 kHz repetition, differential amplitude, symmetry, clipping and
   residual PWM ripple. Confirm the actual fitted R7/C14 values: the schematic
   still marks both `???`. Do not infer their installed values from this code.
4. Select the final modulation from the actual resolver's excitation voltage
   specification and measured board gain/loading. This initial reduced setting
   is for measurement and is not claimed to meet the resolver specification.

Debugger variables: `excitation_running` becomes 1 after startup;
`excitation_fault` becomes 1 if startup or polled DMA transfer-error detection
fails. These do not prove a physical waveform exists; confirm with a scope.

## Scope of verification

Cross-compilation/linking against this repository's HAL/CMSIS succeeds.
The arithmetic check script validates duty range, table frequency and preload/
DMA sequence. These checks do not validate the physical filter, output voltage,
DMA bus latency, or a waveform on hardware. No board has been flashed here.

## Later integration

Use excitation.c/.h from the normal app after its clock setup, with one owner
for TIM2/DMA1 Channel 2. Reconcile CubeMX-generated initialization before doing
that. ADC acquisition/synchronization and decoder sample-count changes are
separate work; this bench image contains no ADC or decoder setup.
