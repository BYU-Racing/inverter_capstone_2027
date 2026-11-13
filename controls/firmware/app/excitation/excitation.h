#ifndef RESOLVER_EXCITATION_H
#define RESOLVER_EXCITATION_H
#include "stm32g4xx_hal.h"
#ifdef __cplusplus
extern "C" {
#endif

#define EXCITATION_PWM_HZ 680000U
#define EXCITATION_SINE_HZ 10000U
#define EXCITATION_TABLE_SIZE 68U
#define _2PI 6.28318530718f

/* Owns PA0/TIM2_CH1 and DMA1_Channel2. Do not also start generated TIM2.
 * modulation: sine peak relative to half-scale duty, finite 0..0.95.
 * Example 0.20 gives 40..60% duty. This is NOT output voltage in volts.
 * Call after HAL_Init/SystemClock_Config; no RTOS or DMA IRQ required. */
HAL_StatusTypeDef Excitation_Start(float modulation);
void Excitation_Stop(void); /* stops TIM2/DMA and drives PA0 low */
uint32_t Excitation_DmaError(void);
#ifdef __cplusplus
}
#endif
#endif
