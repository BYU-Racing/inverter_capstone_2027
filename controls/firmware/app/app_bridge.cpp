#include "app_bridge.h"
#include "control_inputs.hpp"
#include "motor_control.hpp"
#include "usart.h"
#include <cstdint>
#include <cstdio>

#include <atomic>

#define MAX_ADC_VAL 4095.0f
#define HALF_ADC_VAL (MAX_ADC_VAL / 2.0f)
#define TWO_PI 6.28318530718f

std::atomic<uint16_t> last_resolver_sample{0}; // Atomic variable to hold the last resolver sample
std::atomic<uint16_t> resolver_adc_sample{0};  // Atomic variable to hold the resolver ADC sample
// static uint32_t last_send_time{0};             // Atomic variable to hold the last send time

extern "C" void app_ResolverAdcSample(uint16_t sample) {
    // Load atomic variable for resolver adc sample
    uint16_t last_samp = resolver_adc_sample.load();
    float filt_samp = static_cast<float>(sample) * 0.25f + static_cast<float>(last_samp) * 0.75f;
    // filt_samp = filt_samp * 0.99f + HALF_ADC_VAL * 0.01f;

    last_resolver_sample.store(last_samp);
    resolver_adc_sample.store(filt_samp);
}

extern "C" void app_ResolverAdcTask() {
    const uint16_t sample = resolver_adc_sample.load();
    // const uint32_t current_time = HAL_GetTick();

    if (sample > MAX_ADC_VAL) {
        // Handle error: sample exceeds maximum ADC value
        return;
    }

    // if (current_time - last_send_time >= 50) {
    //     char msg[50];
    //     const int len =
    //         snprintf(msg, sizeof(msg), "Res ADC Samp: %u\n", static_cast<unsigned int>(sample));
    //     if (len > 0 && static_cast<size_t>(len) < sizeof(msg)) {
    //         HAL_UART_Transmit(&hlpuart1, reinterpret_cast<uint8_t *>(msg), (uint16_t)len, 10);
    //     }
    //     last_send_time = current_time;
    // }

    resolver_angle_rad.store(sample / MAX_ADC_VAL * TWO_PI);
}

extern "C" void app_MotorCalcTask() { calculateChanges(); }

extern "C" void app_CanReaderTask() {
    float torque_val = 50.0f;
    torque_command_nm.store(torque_val);
}