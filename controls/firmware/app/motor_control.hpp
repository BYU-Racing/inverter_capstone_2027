// MARK: #defines
#pragma once

#include "inverter_config.h"
#include "tim.h" // TIM1
#include <cstdint>

#define INV_TWO_PI 6.28318530718f
#define INV_PHASE_SHIFT_120_RAD 2.09439510239f
#define INV_PHASE_SHIFT_240_RAD 4.18879020479f

#define INV_FOC_PHASE_ADD (INV_TWO_PI / FREQ_HZ)

void calculateChanges(); // Calculate motor control changes

// Get PWM duty cycle from SVM sin and set pos and neg duty cycles
void setPWMDutyCycle(float sin_svm, TIM_TypeDef *tim, uint16_t &duty_cycle);
// Calculate space vector sinusoid value for FOC
float spaceVectorSin(float base_sin, float common_mode_inj);
// Calculate common mode injection for FOC
float calcCommonModeInj(float sin_A, float sin_B, float sin_C);
float baseSinusoid(float phase); // Calculate base sinusoid value for FOC
float getPhaseA(float phase_A);  // Get phase A for FOC
float getPhaseB(float phase_B);  // Get phase B for FOC
float getPhaseC(float phase_C);  // Get phase C for FOC