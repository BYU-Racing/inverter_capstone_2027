#include "control_inputs.hpp"
#include <limits>

std::atomic<float> resolver_angle_rad{
    std::numeric_limits<float>::quiet_NaN()
}; // Initialize with NaN to indicate uninitialized state

std::atomic<float> torque_command_nm{0.0f};