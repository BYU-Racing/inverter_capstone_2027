#ifndef A5E37A57_A935_46DF_A57D_4C4369799F7B
#define A5E37A57_A935_46DF_A57D_4C4369799F7B

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void app_ResolverAdcSample(uint16_t sample); // Bridge func for resolver adc sample

void app_ResolverAdcTask(); // Bridge func for resolver adc task
void app_MotorCalcTask();   // Bridge func for motor calc task
void app_CanReaderTask();   // Bridge func for can reader task

#ifdef __cplusplus
}
#endif

#endif /* A5E37A57_A935_46DF_A57D_4C4369799F7B */
