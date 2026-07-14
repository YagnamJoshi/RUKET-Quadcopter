/*
    RUKET Flight Controller
    File: Filters.cpp
    Version: 1.0.0
*/

#include "Filters.h"

//==================================================
// Low Pass Filter
//==================================================

float lowPassFilter(
    float input,
    float previousOutput,
    float alpha)
{
    return previousOutput +
           alpha *
           (input - previousOutput);
}

//==================================================
// Exponential Filter
//==================================================

float exponentialFilter(
    float input,
    float previousOutput,
    float alpha)
{
    return previousOutput +
           alpha *
           (input - previousOutput);
}

//==================================================
// Complementary Filter
//==================================================

float complementaryFilter(
    float gyroAngle,
    float accelAngle,
    float alpha)
{
    return alpha * gyroAngle +
           (1.0f - alpha) * accelAngle;
}

//==================================================
// Moving Average
//==================================================

float movingAverage(
    float buffer[],
    uint8_t size,
    float newValue)
{
    for (uint8_t i = size - 1; i > 0; i--)
    {
        buffer[i] = buffer[i - 1];
    }

    buffer[0] = newValue;

    float sum = 0.0f;

    for (uint8_t i = 0; i < size; i++)
    {
        sum += buffer[i];
    }

    return sum / size;
}