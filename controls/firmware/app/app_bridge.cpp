/*
 * ============================================================================
 *  BYU Racing - Inverter Controller : C <-> C++ bridge
 * ============================================================================
 *
 *  CubeMX generates C. The application is C++. This file is the only place
 *  the two meet: every function here is extern "C" so the generated C code
 *  (main.c, app_freertos.c) can call it. Declarations live in app_bridge.h.
 *
 *  Keep this file thin. It should only hand data across the boundary and
 *  call into the C++ modules; real logic belongs in those modules.
 *
 *  Who calls what
 *  --------------
 *  Function                 Called from                 Context
 *  -----------------------  --------------------------  -----------------------
 *  app_ResolverAdcSample()  ADC1 DMA half/full IRQ      INTERRUPT - keep tiny
 *  app_ResolverAdcTask()    motorCalcTask, each tick    task (highest prio)
 *  app_MotorCalcTask()      motorCalcTask, each tick    task (highest prio)
 *  app_CanReaderTask()      canReaderTask, every 1 ms   task
 *
 *  Data flow
 *  ---------
 *    ADC1 IRQ --> resolver_adc_sample --> app_ResolverAdcTask()
 *                                           --> resolver_angle_rad
 *                                           --> resolver_sample_time
 *    CAN ------> app_CanReaderTask() --> torque_command_nm
 *    calculateChanges() (motor_control.cpp) reads the values above and
 *    drives the PWM.
 *
 *  Shared values (resolver_angle_rad, resolver_sample_time,
 *  torque_command_nm) are std::atomic and declared in control_inputs.hpp.
 *  Task updates use inputs_mutex to keep the angle/timestamp pair consistent.
 *  app_initControlInputs() initializes that mutex before acquisition starts.
 * ============================================================================
 */

#include "app_bridge.h"
#include "control_inputs.hpp"  /* shared atomics: angle, time, torque cmd   */
#include "motor_control.hpp"   /* calculateChanges(), getU32TimeUs()     */

#include <atomic>
#include <cstdint>

// MARK: Constants

namespace {

/* 12-bit ADC: raw samples are 0 .. 4095. */
constexpr uint16_t kAdcMaxCount   = 4095U;
constexpr float    kTwoPi         = 6.28318530718f;

/*
 * TEST STUB VALUE - NOT FROM CAN.
 * app_CanReaderTask() currently commands this torque unconditionally,
 * from power-up, with no message on the bus. Set to 0 or replace with
 * real CAN decoding before connecting a motor that can move.
 */
constexpr float    kCanStubTorqueNm = 50.0f;

// MARK: State

/* Newest raw resolver sample. Written in the ADC IRQ, read by the task.
 * uint16_t atomics are lock-free on Cortex-M4, so this is ISR-safe. */
std::atomic<uint16_t> resolver_adc_sample{0};

}  // namespace

// MARK: ISR Entry Points

/**
 * @brief  Store the newest resolver ADC sample.
 * @note   Runs in the ADC1 DMA interrupt (see main.c). Do nothing here
 *         except hand the value over.
 */
extern "C" void app_ResolverAdcSample(uint16_t sample) {
    resolver_adc_sample.store(sample, std::memory_order_relaxed);
}

// MARK: Task Entry Points

/**
 * @brief  Convert the latest resolver sample into rotor angle.
 *         Runs once per control tick, just before app_MotorCalcTask().
 *
 * @warning PLACEHOLDER MATH. This maps one ADC value linearly onto
 *          0..2*pi, which is how you'd read a potentiometer, not a
 *          resolver. A real resolver needs its sin AND cos windings
 *          sampled at the excitation peak, then atan2(sin, cos) (the
 *          CORDIC can do this) or a tracking observer.
 *
 * @note   Out-of-range samples are dropped silently and the previous
 *         angle is kept. Nothing reports the fault yet.
 */
extern "C" void app_ResolverAdcTask() {
    // Lock this function to ensure it's thread-safe
    if (xSemaphoreTake(inputs_mutex, portMAX_DELAY) == pdTRUE) {
        const uint16_t sample = resolver_adc_sample.load();
        const uint32_t current_time_us = getU32TimeUs();

        if (sample > kAdcMaxCount) {
            // Handle error: sample exceeds maximum ADC value
            xSemaphoreGive(inputs_mutex);
            return;
        }

        resolver_sample_time.store(current_time_us);
        resolver_angle_rad.store(static_cast<float>(sample) / static_cast<float>(kAdcMaxCount) * kTwoPi);

        xSemaphoreGive(inputs_mutex);
    }
}

/**
 * @brief  Run one iteration of the motor control loop.
 *         Implemented in motor_control.cpp (calculateChanges()).
 */
extern "C" void app_MotorCalcTask() {
    calculateChanges();
}

/**
 * @brief  Read vehicle CAN and publish the torque request.
 *
 * @warning TEST STUB. Does not read CAN. Always publishes
 *          kCanStubTorqueNm. See the warning at that constant.
 */
extern "C" void app_CanReaderTask() {

    if (xSemaphoreTake(inputs_mutex, portMAX_DELAY) == pdTRUE) {
        torque_command_nm.store(kCanStubTorqueNm);
        xSemaphoreGive(inputs_mutex);
    }
}

extern "C" void app_initControlInputs() { initControlInputs(); }
