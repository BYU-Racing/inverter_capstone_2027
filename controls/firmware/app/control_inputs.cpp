#include "control_inputs.hpp"
#include "tim.h"
#include <limits>

std::atomic<float> resolver_angle_rad{
    std::numeric_limits<float>::quiet_NaN()
}; // Initialize with NaN to indicate uninitialized state
std::atomic<uint32_t> resolver_sample_time{0};

std::atomic<float> torque_command_nm{0.0f};

uint32_t getU32TimeUs() { return static_cast<uint32_t>(__HAL_TIM_GET_COUNTER(&htim5)); }

static StaticSemaphore_t mutex_storage;
SemaphoreHandle_t inputs_mutex = nullptr;

void initControlInputs() {
    inputs_mutex = xSemaphoreCreateMutexStatic(&mutex_storage);
    configASSERT(inputs_mutex != nullptr);
}