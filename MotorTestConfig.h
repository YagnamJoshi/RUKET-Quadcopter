#pragma once
#include "Config.h"
/*
============================================================
                    Motor Test Configuration
============================================================

Configuration values used by the Motor Test module.

The Motor Test module is ONLY intended for bench testing
without propellers installed.

============================================================
*/


//==========================================================
// Safety
//==========================================================

// Require the Web GUI safety checkbox before any motor
// can be driven.
constexpr bool MOTOR_TEST_REQUIRE_ENABLE = true;


//==========================================================
// Output Limits
//==========================================================

// Minimum pulse sent during testing.
constexpr int MOTOR_TEST_MIN_OUTPUT = ESC_MIN;

// Maximum pulse allowed during testing.
//
// Keeping this below ESC_MAX is recommended for safety.
constexpr int MOTOR_TEST_MAX_OUTPUT = 1600;


//==========================================================
// Default Output
//==========================================================

// Pulse sent when stopping a motor.
constexpr int MOTOR_TEST_STOP_OUTPUT = ESC_MIN;


//==========================================================
// Timeout
//==========================================================

// Automatically stop all motors if no new motor-test
// command is received within this period.
constexpr uint32_t MOTOR_TEST_TIMEOUT_MS = 1000;