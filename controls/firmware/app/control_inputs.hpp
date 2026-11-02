// File: controls/firmware/app/control_inputs.hpp
// Author: Blake Hill
// Creates atomic variables shared by tasks for resolve angle and torque command

#ifndef C4CCB78C_ADAD_4D8D_9355_10B7F518EEE2
#define C4CCB78C_ADAD_4D8D_9355_10B7F518EEE2

#include <atomic>

static_assert(std::atomic<float>::is_always_lock_free, "Controls inputs need to be lock-free");

extern std::atomic<float> resolver_angle_rad; // Atomic variable to hold the resolver angle
extern std::atomic<float> torque_command_nm;  // Atomic variable to hold the torque command

#endif /* C4CCB78C_ADAD_4D8D_9355_10B7F518EEE2 */
