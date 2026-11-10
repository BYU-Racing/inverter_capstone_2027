#include "control_inputs.hpp"
#include <limits>
#include "tim.h"

std::atomic<float> resolver_angle_rad{
    std::numeric_limits<float>::quiet_NaN()
}; // Initialize with NaN to indicate uninitialized state
std::atomic<uint64_t> resolver_sample_time{0};

std::atomic<float> torque_command_nm{0.0f};

static uint64_t getCurrentTimeUs(){
    const uint16_t cur_time = static_cast<uint16_t>(__HAL_TIM_GET_COUNTER(&htim17));

    static uint16_t last_time = cur_time;
    static uint64_t total_us = 0;

    const uint16_t elapsed = static_cast<uint16_t>(cur_time - last_time);

    last_time = cur_time;
    total_us += elapsed;

    return total_us;
}