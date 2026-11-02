#include "motor_control.hpp"
#include "tim.h"     // TIM1
#include <algorithm> // For std::max and std::min
#include <cmath>     // For sinf
#include <cstdint>   // For uint16_t

static float modulation_index = INV_MODULATION_MAX;
static uint16_t pwm_duty_cycle_A = 0;
static uint16_t pwm_duty_cycle_B = 0;

void calculateChanges(float &resolver_angle) {
    float phase_A = getPhaseA(resolver_angle);
    float phase_B = getPhaseB(resolver_angle);
    float phase_C = getPhaseC(resolver_angle);

    float sin_A = baseSinusoid(phase_A);
    float sin_B = baseSinusoid(phase_B);
    float sin_C = baseSinusoid(phase_C);

    float common_mode_inj = calcCommonModeInj(sin_A, sin_B, sin_C);

    float sin_svm_A = spaceVectorSin(sin_A, common_mode_inj);
    float sin_svm_B = spaceVectorSin(sin_B, common_mode_inj);
    float sin_svm_C = spaceVectorSin(sin_C, common_mode_inj);

    pwm_duty_cycle_A = getPWMDutyCycle(sin_svm_A, TIM1);
    pwm_duty_cycle_B = getPWMDutyCycle(sin_svm_B, TIM1);
}

uint16_t getPWMDutyCycle(float sin_svm, TIM_TypeDef *tim) {
    float duty_cycle = 0.5f + 0.5f * sin_svm;
    return (uint16_t)(duty_cycle * (static_cast<float>(tim->ARR) + 1.0f));
}

float spaceVectorSin(float base_sin, float common_mode_inj) { return base_sin - common_mode_inj; }

float calcCommonModeInj(float sin_A, float sin_B, float sin_C) {
    float max = std::max(sin_A, std::max(sin_B, sin_C));
    float min = std::min(sin_A, std::min(sin_B, sin_C));
    return (max + min) / 2.0f;
}

float baseSinusoid(float &phase) { return float(sinf(phase) * modulation_index); }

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