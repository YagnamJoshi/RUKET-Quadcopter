/*
============================================================
                    MotorTest.cpp
============================================================
*/

#include "MotorTest.h"

#include <Arduino.h>

#include "MotorTestConfig.h"
#include "Motors.h"
#include "Config.h"

/*
============================================================
                    Private Variables
============================================================
*/

static bool enabled = false;

static uint32_t lastCommandTime = 0;

/*
============================================================
                Private Function Prototypes
============================================================
*/

static int clampOutput(int value);

/*
============================================================
                    Initialization
============================================================
*/

bool initMotorTest()
{
    enabled = false;
    lastCommandTime = millis();

    stopMotorTest();

    return true;
}

/*
============================================================
                    Update
============================================================
*/

void updateMotorTest()
{
    if (!enabled)
    {
        return;
    }

    if (millis() - lastCommandTime > MOTOR_TEST_TIMEOUT_MS)
    {
        stopMotorTest();
    }
}

/*
============================================================
                Enable / Disable
============================================================
*/

void enableMotorTest(bool enable)
{
    enabled = enable;

    if (enabled)
    {
        armMotors();
    }
    else
    {
        stopMotorTest();
        disarmMotors();
    }
}

bool motorTestEnabled()
{
    return enabled;
}

/*
============================================================
                Individual Motor Test
============================================================
*/

void setTestMotor(
    MotorID motor,
    int pulseWidth)
{
#if MOTOR_TEST_REQUIRE_ENABLE

    if (!enabled)
    {
        return;
    }

#endif

    lastCommandTime = millis();

    pulseWidth = clampOutput(pulseWidth);

    /*
    --------------------------------------------------------
        Stop every motor first
    --------------------------------------------------------
    */

    setMotorOutputs(
        MOTOR_TEST_STOP_OUTPUT,
        MOTOR_TEST_STOP_OUTPUT,
        MOTOR_TEST_STOP_OUTPUT,
        MOTOR_TEST_STOP_OUTPUT
    );

    /*
    --------------------------------------------------------
        Drive only the selected motor
    --------------------------------------------------------
    */

    switch (motor)
    {
        case FRONT_LEFT:

            setMotorOutputs(
                pulseWidth,
                MOTOR_TEST_STOP_OUTPUT,
                MOTOR_TEST_STOP_OUTPUT,
                MOTOR_TEST_STOP_OUTPUT);

            break;

        case FRONT_RIGHT:

            setMotorOutputs(
                MOTOR_TEST_STOP_OUTPUT,
                pulseWidth,
                MOTOR_TEST_STOP_OUTPUT,
                MOTOR_TEST_STOP_OUTPUT);

            break;

        case REAR_RIGHT:

            setMotorOutputs(
                MOTOR_TEST_STOP_OUTPUT,
                MOTOR_TEST_STOP_OUTPUT,
                pulseWidth,
                MOTOR_TEST_STOP_OUTPUT);

            break;

        case REAR_LEFT:

            setMotorOutputs(
                MOTOR_TEST_STOP_OUTPUT,
                MOTOR_TEST_STOP_OUTPUT,
                MOTOR_TEST_STOP_OUTPUT,
                pulseWidth);

            break;

        default:
            break;
    }

    updateMotors();
}

/*
============================================================
                    Stop
============================================================
*/

void stopMotorTest()
{
    setMotorOutputs(
        MOTOR_TEST_STOP_OUTPUT,
        MOTOR_TEST_STOP_OUTPUT,
        MOTOR_TEST_STOP_OUTPUT,
        MOTOR_TEST_STOP_OUTPUT);

    updateMotors();
}

/*
============================================================
                    Helpers
============================================================
*/

static int clampOutput(int value)
{
    if (value < MOTOR_TEST_MIN_OUTPUT)
    {
        return MOTOR_TEST_MIN_OUTPUT;
    }

    if (value > MOTOR_TEST_MAX_OUTPUT)
    {
        return MOTOR_TEST_MAX_OUTPUT;
    }

    return value;
}