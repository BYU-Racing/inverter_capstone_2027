#include "app_bridge.h"
#include "can_parser.hpp"
#include "control_inputs.hpp"
#include "motor_control.hpp"
#include "tim.h"
#include <cstdint>
#include <cstdio>

#include <atomic>

#define MAX_ADC_VAL 4095.0f
#define HALF_ADC_VAL (MAX_ADC_VAL / 2.0f)
#define TWO_PI 6.28318530718f

std::atomic<uint16_t> resolver_adc_sample{0}; // Atomic variable to hold the resolver ADC sample

extern "C" void app_ResolverAdcSample(uint16_t sample) { resolver_adc_sample.store(sample); }

extern "C" void app_ResolverAdcTask() {
    // Lock this function to ensure it's thread-safe
    if (xSemaphoreTake(inputs_mutex, portMAX_DELAY) == pdTRUE) {
        const uint16_t sample = resolver_adc_sample.load();
        const uint32_t current_time_us = getU32TimeUs();

        if (sample > MAX_ADC_VAL) {
            // Handle error: sample exceeds maximum ADC value
            xSemaphoreGive(inputs_mutex);
            return;
        }

        resolver_sample_time.store(current_time_us);
        resolver_angle_rad.store(sample / MAX_ADC_VAL * TWO_PI);

        xSemaphoreGive(inputs_mutex);
    }
}

extern "C" void app_MotorCalcTask() { calculateChanges(); }

extern "C" void app_CanReaderTask() {

    float torque_val = 50.0f;
    if (xSemaphoreTake(inputs_mutex, portMAX_DELAY) == pdTRUE) {
        torque_command_nm.store(torque_val);
        xSemaphoreGive(inputs_mutex);
    }
}

extern "C" void app_initControlInputs() { initControlInputs(); }