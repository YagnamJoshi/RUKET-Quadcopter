/*
    RUKET Flight Controller
    File: Filters.h
    Version: 1.0.0
*/

#ifndef FILTERS_H
#define FILTERS_H

#include <Arduino.h>

//==================================================
// First Order Low Pass Filter
//==================================================

float lowPassFilter(
    float input,
    float previousOutput,
    float alpha);

//==================================================
// Exponential Moving Average
//==================================================

float exponentialFilter(
    float input,
    float previousOutput,
    float alpha);

//==================================================
// Complementary Filter
//==================================================

float complementaryFilter(
    float gyroAngle,
    float accelAngle,
    float alpha);

//==================================================
// Moving Average Filter
//==================================================

float movingAverage(
    float buffer[],
    uint8_t size,
    float newValue);

#endif