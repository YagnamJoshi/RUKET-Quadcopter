#ifndef FAILSAFE_CONFIG_H
#define FAILSAFE_CONFIG_H

#include <stdint.h>

/*
============================================================
                    Timeout Configuration
============================================================
*/

// Maximum time without receiving a valid packet before
// activating the failsafe.
constexpr uint32_t FAILSAFE_TIMEOUT_MS = 500;

/*
============================================================
                    Recovery Behaviour
============================================================
*/

// If enabled, the drone will immediately disarm when the
// failsafe activates.
constexpr bool AUTO_DISARM = true;

/*
============================================================
                Future Configuration Options
============================================================

// constexpr bool AUTO_LAND = false;
// constexpr bool RETURN_TO_HOME = false;
// constexpr bool FAIL_ON_IMU_ERROR = false;
// constexpr bool FAIL_ON_LOW_BATTERY = false;

*/

#endif