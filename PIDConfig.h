#ifndef PID_CONFIG_H
#define PID_CONFIG_H

/*
============================================================
                    Roll PID Gains
============================================================
*/

constexpr float ROLL_P = 4.5f;
constexpr float ROLL_I = 0.02f;
constexpr float ROLL_D = 0.18f;

/*
============================================================
                    Pitch PID Gains
============================================================
*/

constexpr float PITCH_P = 4.5f;
constexpr float PITCH_I = 0.02f;
constexpr float PITCH_D = 0.18f;

/*
============================================================
                    Yaw PID Gains
============================================================
*/

constexpr float YAW_P = 3.0f;
constexpr float YAW_I = 0.02f;
constexpr float YAW_D = 0.00f;

/*
============================================================
                    PID Limits
============================================================
*/

// Maximum absolute PID output
constexpr float PID_OUTPUT_LIMIT = 400.0f;

// Maximum absolute integral accumulator
constexpr float PID_INTEGRAL_LIMIT = 200.0f;

#endif