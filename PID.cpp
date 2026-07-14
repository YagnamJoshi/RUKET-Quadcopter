#include "PID.h"

#include <Arduino.h>

#include "PIDConfig.h"
#include "FlightState.h"

/*
============================================================
                Private Structures
============================================================
*/

struct PIDController
{
    float kp;
    float ki;
    float kd;

    float previousError;
    float integral;
};

/*
============================================================
                Private Function Prototypes
============================================================
*/

static float computePID(
    PIDController &controller,
    float setpoint,
    float measurement,
    float deltaTime
);

static void resetPID(PIDController &controller);

static float clamp(
    float value,
    float minimum,
    float maximum
);

/*
============================================================
                Private Variables
============================================================
*/

static PIDController rollPID =
{
    ROLL_P,
    ROLL_I,
    ROLL_D,
    0.0f,
    0.0f
};

static PIDController pitchPID =
{
    PITCH_P,
    PITCH_I,
    PITCH_D,
    0.0f,
    0.0f
};

static PIDController yawPID =
{
    YAW_P,
    YAW_I,
    YAW_D,
    0.0f,
    0.0f
};

/*
============================================================
                    Public Functions
============================================================
*/

bool initPID()
{
    resetPID(rollPID);
    resetPID(pitchPID);
    resetPID(yawPID);

    flightState.rollPID = 0.0f;
    flightState.pitchPID = 0.0f;
    flightState.yawPID = 0.0f;

    return true;
}

/*
============================================================
                Private Helper Functions
============================================================
*/

static void resetPID(PIDController &controller)
{
    controller.previousError = 0.0f;
    controller.integral = 0.0f;
}

static float clamp(
    float value,
    float minimum,
    float maximum
)
{
    if (value < minimum)
    {
        return minimum;
    }

    if (value > maximum)
    {
        return maximum;
    }

    return value;
}

/*
============================================================
                    PID Computation
============================================================
*/

static float computePID(
    PIDController &controller,
    float setpoint,
    float measurement,
    float deltaTime
)
{
    const float error = setpoint - measurement;

    // Integral term
    controller.integral += error * deltaTime;
    controller.integral = clamp(
        controller.integral,
        -PID_INTEGRAL_LIMIT,
         PID_INTEGRAL_LIMIT
    );

    // Derivative term
    float derivative = 0.0f;

    if (deltaTime > 0.0f)
    {
        derivative =
            (error - controller.previousError) / deltaTime;
    }

    controller.previousError = error;

    float output =
          controller.kp * error
        + controller.ki * controller.integral
        + controller.kd * derivative;

    output = clamp(
        output,
        -PID_OUTPUT_LIMIT,
         PID_OUTPUT_LIMIT
    );

    return output;
}

/*
============================================================
                    Update PID
============================================================
*/

void updatePID()
{
    if (!flightState.armed)
    {
        resetPID(rollPID);
        resetPID(pitchPID);
        resetPID(yawPID);

        flightState.rollPID = 0.0f;
        flightState.pitchPID = 0.0f;
        flightState.yawPID = 0.0f;

        return;
    }

    const float dt = flightState.deltaTime;

    flightState.rollPID = computePID(
        rollPID,
        flightState.rollCmd,
        flightState.roll,
        dt
    );

    flightState.pitchPID = computePID(
        pitchPID,
        flightState.pitchCmd,
        flightState.pitch,
        dt
    );

    flightState.yawPID = computePID(
        yawPID,
        flightState.yawCmd,
        flightState.yaw,
        dt
    );
}