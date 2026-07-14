#include "Failsafe.h"

#include <Arduino.h>

#include "FailsafeConfig.h"
#include "FlightState.h"

/*
============================================================
                    Private Enums
============================================================
*/

enum FailsafeState
{
    FAILSAFE_OK,
    FAILSAFE_SIGNAL_LOST,
    FAILSAFE_RECOVERED
};

enum FailsafeReason
{
    FS_NONE,
    FS_PACKET_TIMEOUT,
    FS_RECEIVER_DISCONNECTED
};

/*
============================================================
                    Private Variables
============================================================
*/

static FailsafeState failsafeState = FAILSAFE_OK;
static FailsafeReason failsafeReason = FS_NONE;

static bool active = false;

/*
============================================================
                Private Function Prototypes
============================================================
*/

static bool checkReceiverTimeout();

static void activateFailsafe(FailsafeReason reason);

static void recoverFailsafe();

/*
============================================================
                Private Functions
============================================================
*/

static bool checkReceiverTimeout()
{
    if (!flightState.receiverConnected)
    {
        return true;
    }

    return (millis() - flightState.lastPacketTime) >
           FAILSAFE_TIMEOUT_MS;
}

static void activateFailsafe(FailsafeReason reason)
{
    if (active)
    {
        return;
    }

    active = true;

    failsafeState = FAILSAFE_SIGNAL_LOST;
    failsafeReason = reason;

    flightState.throttle = 0.0f;

    if (AUTO_DISARM)
    {
        flightState.armed = false;
    }

    flightState.altitudeHold = false;
}

static void recoverFailsafe()
{
    if (!active)
    {
        return;
    }

    active = false;

    failsafeState = FAILSAFE_RECOVERED;
    failsafeReason = FS_NONE;

    // Do NOT automatically re-arm.
    // The pilot must arm again manually.
}

/*
============================================================
                    Public API
============================================================
*/

bool initFailsafe()
{
    active = false;

    failsafeState = FAILSAFE_OK;
    failsafeReason = FS_NONE;

    return true;
}

bool failsafeActive()
{
    return active;
}

void updateFailsafe()
{
    const bool timeout = checkReceiverTimeout();

    if (timeout)
    {
        if (flightState.receiverConnected)
        {
            activateFailsafe(FS_PACKET_TIMEOUT);
        }
        else
        {
            activateFailsafe(FS_RECEIVER_DISCONNECTED);
        }

        return;
    }

    if (active)
    {
        recoverFailsafe();
    }

    if (failsafeState == FAILSAFE_RECOVERED)
    {
        failsafeState = FAILSAFE_OK;
    }
}