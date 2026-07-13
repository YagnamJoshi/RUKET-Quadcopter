/*
    RUKET Flight Controller
    File: MathUtils.cpp
    Version: 1.0.0
*/

#include "MathUtils.h"

float mapFloat(float value,
               float inMin,
               float inMax,
               float outMin,
               float outMax)
{
    return (value - inMin) *
           (outMax - outMin) /
           (inMax - inMin) +
           outMin;
}

float applyDeadband(float value, float deadband)
{
    if (fabs(value) < deadband)
        return 0.0f;

    return value;
}

float constrainFloat(float value,
                     float minimum,
                     float maximum)
{
    if (value < minimum)
        return minimum;

    if (value > maximum)
        return maximum;

    return value;
}

float wrap180(float angle)
{
    while (angle > 180.0f)
        angle -= 360.0f;

    while (angle < -180.0f)
        angle += 360.0f;

    return angle;
}

float wrap360(float angle)
{
    while (angle >= 360.0f)
        angle -= 360.0f;

    while (angle < 0.0f)
        angle += 360.0f;

    return angle;
}

float degreesToRadians(float degrees)
{
    return degrees * DEG_TO_RAD;
}

float radiansToDegrees(float radians)
{
    return radians * RAD_TO_DEG;
}