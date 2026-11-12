// File: controls/firmware/app/control_inputs.hpp
// Author: Blake Hill
// Creates atomic variables shared by tasks for resolve angle and torque command

#pragma once

#include "FreeRTOS.h"
#include "semphr.h"
#include <atomic>
#include <cstdint>

static_assert(std::atomic<float>::is_always_lock_free, "Controls inputs need to be lock-free");

extern std::atomic<float> resolver_angle_rad;      // Atomic variable to hold resolver angle
extern std::atomic<uint32_t> resolver_sample_time; // Atomic timestamp of the resolver angle

extern std::atomic<float> torque_command_nm; // Atomic variable to hold the torque command

uint32_t getU32TimeUs(); // Gets the elapsed time since last resolver sample

extern SemaphoreHandle_t inputs_mutex;
void initControlInputs();