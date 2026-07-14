#include "Mixer.h"

#include <Arduino.h>

#include "MixerConfig.h"
#include "FlightState.h"
#include "Motors.h"
#include "MotorTest.h"
#include "ESCCalibration.h"
/*
============================================================
                Private Function Prototypes
============================================================
*/

static void normalizeMotorOutputs(
    float &motorFL,
    float &motorFR,
    float &motorRR,
    float &motorRL
);

static void limitMotorOutputs(
    float &motorFL,
    float &motorFR,
    float &motorRR,
    float &motorRL
);

static float mapFloat(
    float value,
    float inMin,
    float inMax,
    float outMin,
    float outMax
);

/*
============================================================
                    Mixer Update
============================================================
*/

void updateMixer()
{

    if (escCalibrationRunning())
    {
        return;
    }

    if (motorTestEnabled())
    {
        return;
    }
    /*
    ============================================================
                        Safety
    ============================================================
    */
    if (motorTestEnabled())
    {
        return;
    }

    if (!flightState.armed)
    {
        stopMotors();
        return;
    }

    /*
    ============================================================
                        Inputs
    ============================================================
    */

    const float roll =
        flightState.rollPID * MIXER_ROLL_SIGN;

    const float pitch =
        flightState.pitchPID * MIXER_PITCH_SIGN;

    const float yaw =
        flightState.yawPID * MIXER_YAW_SIGN;

    /*
    ============================================================
                    Throttle Mapping
    ============================================================
    */

    const float throttle = mapFloat(
        flightState.throttle,
        0.0f,
        1.0f,
        MIXER_MIN_OUTPUT,
        MIXER_MAX_OUTPUT
    );

    /*
        Mixer

        (continued...)
    */

    /*
    ============================================================
                            Mixer
    ============================================================
    */

    float motorFL = throttle + pitch + roll - yaw;
    float motorFR = throttle + pitch - roll + yaw;
    float motorRR = throttle - pitch - roll - yaw;
    float motorRL = throttle - pitch + roll + yaw;

    /*
    ============================================================
                    Output Limiting
    ============================================================
    */

    normalizeMotorOutputs(
        motorFL,
        motorFR,
        motorRR,
        motorRL
    );

    limitMotorOutputs(
        motorFL,
        motorFR,
        motorRR,
        motorRL
    );

    /*
    ============================================================
                        Motor Output
    ============================================================
    */

    setMotorOutputs(
        motorFL,
        motorFR,
        motorRR,
        motorRL
    );
}

/*
============================================================
            Normalize Motor Outputs
============================================================
*/

static void normalizeMotorOutputs(
    float &motorFL,
    float &motorFR,
    float &motorRR,
    float &motorRL
)
{
    /*
        Reserved for future saturation compensation.

        For now, this function intentionally does nothing.
    */

    (void)motorFL;
    (void)motorFR;
    (void)motorRR;
    (void)motorRL;
}

/*
============================================================
                Limit Motor Outputs
============================================================
*/

static void limitMotorOutputs(
    float &motorFL,
    float &motorFR,
    float &motorRR,
    float &motorRL
)
{
    motorFL = constrain(motorFL, MIXER_MIN_OUTPUT, MIXER_MAX_OUTPUT);
    motorFR = constrain(motorFR, MIXER_MIN_OUTPUT, MIXER_MAX_OUTPUT);
    motorRR = constrain(motorRR, MIXER_MIN_OUTPUT, MIXER_MAX_OUTPUT);
    motorRL = constrain(motorRL, MIXER_MIN_OUTPUT, MIXER_MAX_OUTPUT);
}

/*
============================================================
                    Map Float
============================================================
*/

static float mapFloat(
    float value,
    float inMin,
    float inMax,
    float outMin,
    float outMax
)
{
    return (value - inMin) *
           (outMax - outMin) /
           (inMax - inMin) +
           outMin;
}