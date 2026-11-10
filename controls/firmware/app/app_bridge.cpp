#include "app_bridge.h"
#include "can_parser.hpp"
#include "control_inputs.hpp"
#include "motor_control.hpp"
#include "usart.h"
#include <cstdint>
#include <cstdio>

#include <atomic>
#include <mutex>

#define MAX_ADC_VAL 4095.0f
#define HALF_ADC_VAL (MAX_ADC_VAL / 2.0f)
#define TWO_PI 6.28318530718f

std::atomic<uint16_t> last_resolver_sample{0}; // Atomic variable to hold the last resolver sample
std::atomic<uint16_t> resolver_adc_sample{0};  // Atomic variable to hold the resolver ADC sample

extern "C" void app_ResolverAdcSample(uint16_t sample) { resolver_adc_sample.store(sample); }

extern "C" void app_ResolverAdcTask() {
    std::lock_guard<std::mutex> lock(mtx); // Lock this function to ensure it's thread-safe

    const uint16_t sample = resolver_adc_sample.load();
    const uint64_t current_time_us = getCurrentTimeUs();

    if (sample > MAX_ADC_VAL) {
        // Handle error: sample exceeds maximum ADC value
        return;
    }

    resolver_sample_time.store(current_time_us);
    resolver_angle_rad.store(sample / MAX_ADC_VAL * TWO_PI);
}

extern "C" void app_MotorCalcTask() { calculateChanges(); }

extern "C" void app_CanReaderTask() {

    float torque_val = 50.0f;
    torque_command_nm.store(torque_val);
}