/*
    RUKET Flight Controller
    File: MathUtils.h
    Version: 1.0.0
*/

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <Arduino.h>

// Mapping
float mapFloat(float value,
               float inMin,
               float inMax,
               float outMin,
               float outMax);

// Deadband
float applyDeadband(float value, float deadband);

// Constrain
float constrainFloat(float value,
                     float minimum,
                     float maximum);

// Angle helpers
float wrap180(float angle);

float wrap360(float angle);

// Unit conversions
float degreesToRadians(float degrees);

float radiansToDegrees(float radians);

#endif