#include "app_bridge.h"
#include "motor_control.hpp"

extern "C" void app_ResolverAdcTask() {}

extern "C" void app_MotorCalcTask() { calculateChanges(); }

extern "C" void app_CanReaderTask() {}