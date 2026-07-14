/*
    RUKET Flight Controller
    File: ESCCalibration.cpp
    Version: 2.0.0
*/

#include "ESCCalibration.h"

#include "Motors.h"
#include "../Config.h"

static ESCCalibrationState state = ESC_CAL_IDLE;

void startESCCalibration()
{
    armMotors();

    setMotorOutputs(
        ESC_MAX,
        ESC_MAX,
        ESC_MAX,
        ESC_MAX);

    updateMotors();

    state = ESC_CAL_WAIT_FOR_BATTERY;
}

void continueESCCalibration()
{
    if (state != ESC_CAL_WAIT_FOR_BATTERY)
        return;

    setMotorOutputs(
        ESC_MIN,
        ESC_MIN,
        ESC_MIN,
        ESC_MIN);

    updateMotors();

    state = ESC_CAL_WAIT_FOR_FINISH;
}

void finishESCCalibration()
{
    if (state != ESC_CAL_MIN_THROTTLE)
        return;

    disarmMotors();

    state = ESC_CAL_COMPLETE;
}

void cancelESCCalibration()
{
    disarmMotors();

    state = ESC_CAL_IDLE;
}

bool escCalibrationRunning()
{
    return state != ESC_CAL_IDLE &&
           state != ESC_CAL_COMPLETE;
}

ESCCalibrationState getCalibrationState()
{
    return state;
}

const char* getCalibrationMessage()
{
    switch (state)
    {
        case ESC_CAL_IDLE:
            return "Calibration not started.";

        case ESC_CAL_WAIT_FOR_BATTERY:
            return "Disconnect the battery if connected. Click 'Start Calibration', then connect the battery. Wait for the calibration beeps and press 'Continue'.";

        case ESC_CAL_MIN_THROTTLE:
            return "Minimum throttle is being sent. Wait for the confirmation tones, then press 'Finish'.";

        case ESC_CAL_COMPLETE:
            return "ESC calibration completed successfully.";

        case ESC_CAL_WAIT_FOR_FINISH:
            return "Minimum throttle is being sent. Wait for the confirmation tones, then press 'Finish'.";

        default:
            return "Unknown calibration state.";
    }
}