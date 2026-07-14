#ifndef PID_H
#define PID_H

/*
============================================================
                        Public API
============================================================
*/

/**
 * @brief Initializes the PID controller module.
 *
 * Resets all PID controller states.
 *
 * @return true Always returns true.
 */
bool initPID();

/**
 * @brief Updates the Roll, Pitch and Yaw PID controllers.
 *
 * Reads:
 *  - flightState.rollCmd
 *  - flightState.pitchCmd
 *  - flightState.yawCmd
 *  - flightState.roll
 *  - flightState.pitch
 *  - flightState.yaw
 *  - flightState.deltaTime
 *
 * Writes:
 *  - flightState.rollPID
 *  - flightState.pitchPID
 *  - flightState.yawPID
 */
void updatePID();

#endif