#include "motor_control.hpp"
#include "control_inputs.hpp"
#include "tim.h"

#include <algorithm> // For std::max and std::min
#include <cmath>     // For sinf

static float modulation_index = 0.0f;
static uint16_t pwm_duty_cycle_A = 0;
static uint16_t pwm_duty_cycle_B = 0;

// MARK: Main Ctrl Loop
void calculateChanges() {
    // Load atomic variables for resolver angle and torque command
    if (xSemaphoreTake(inputs_mutex, portMAX_DELAY) != pdTRUE) {
        return;
    }
    const uint64_t resolver_time = resolver_sample_time.load();
    const float resolver_angle = resolver_angle_rad.load();
    const float torque_command = torque_command_nm.load();

    xSemaphoreGive(inputs_mutex);

    uint32_t time_dif = getU32TimeUs() - resolver_time;

    // Get mod index based on torque command, clamped to max modulation index
    modulation_index = std::clamp(torque_command / MAX_TORQUE_NM, 0.0f, INV_MODULATION_MAX);

    // Get individual phase angles based on resolver angle
    float phase_A = getPhaseA(resolver_angle);
    float phase_B = getPhaseB(resolver_angle);
    float phase_C = getPhaseC(resolver_angle);

    // Convert to sin values for each phase
    float sin_A = baseSinusoid(phase_A);
    float sin_B = baseSinusoid(phase_B);
    float sin_C = baseSinusoid(phase_C);

    // For SVM, common mode injection = max sin - min sin divided by 2
    float common_mode_inj = calcCommonModeInj(sin_A, sin_B, sin_C);

    // SVM sin value for each phase = base sin - common mode injection
    float sin_svm_A = spaceVectorSin(sin_A, common_mode_inj);
    float sin_svm_B = spaceVectorSin(sin_B, common_mode_inj);
    // float sin_svm_C = spaceVectorSin(sin_C, common_mode_inj);

    // Calculate PWM duty cycles for the 2 phases we need
    setPWMDutyCycle(sin_svm_A, TIM1, pwm_duty_cycle_A);
    setPWMDutyCycle(sin_svm_B, TIM1, pwm_duty_cycle_B);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pwm_duty_cycle_A);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, pwm_duty_cycle_B);
}

void setPWMDutyCycle(float sin_svm, TIM_TypeDef *tim, uint16_t &duty_cycle) {
    float duty_fraction = 0.5f + 0.5f * sin_svm;
    float arr_plus_one = static_cast<float>(tim->ARR) + 1.0f;
    duty_cycle = (uint16_t)(duty_fraction * arr_plus_one);
}

float spaceVectorSin(float base_sin, float common_mode_inj) { return base_sin - common_mode_inj; }

float calcCommonModeInj(float sin_A, float sin_B, float sin_C) {
    float max = std::max(sin_A, std::max(sin_B, sin_C));
    float min = std::min(sin_A, std::min(sin_B, sin_C));
    return (max + min) / 2.0f;
}

float baseSinusoid(float phase) { return float(sinf(phase) * modulation_index); }

float getPhaseA(float phase_A) {
    phase_A += INV_FOC_PHASE_ADD;
    if (phase_A > INV_TWO_PI) {
        phase_A -= INV_TWO_PI;
    }
    return phase_A;
}

float getPhaseB(float phase_B) {
    phase_B += INV_FOC_PHASE_ADD + INV_PHASE_SHIFT_120_RAD;
    if (phase_B > INV_TWO_PI) {
        phase_B -= INV_TWO_PI;
    }
    return phase_B;
}

float getPhaseC(float phase_C) {
    phase_C += INV_FOC_PHASE_ADD + INV_PHASE_SHIFT_240_RAD;
    if (phase_C > INV_TWO_PI) {
        phase_C -= INV_TWO_PI;
    }
    return phase_C;
}
