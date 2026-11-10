// File: controls/firmware/app/control_inputs.hpp
// Author: Blake Hill
// Creates atomic variables shared by tasks for resolve angle and torque command

#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>

static_assert(std::atomic<float>::is_always_lock_free, "Controls inputs need to be lock-free");

extern std::atomic<float> resolver_angle_rad; // Atomic variable to hold the resolver angle
extern std::atomic<uint64_t> resolver_sample_time; // Atomic variable to hold the timestamp of the resolver angle

extern std::atomic<float> torque_command_nm;  // Atomic variable to hold the torque command

static uint64_t getCurrentTimeUs(); // Gets the current time in 64 bits

std::mutex mtx; // Mutex for reading/writing input vars
