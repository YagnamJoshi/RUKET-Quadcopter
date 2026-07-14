#pragma once

#include <Arduino.h>
#include <Adafruit_BMP280.h>

/*
============================================================
                    BMP280 Configuration
============================================================

This file contains ONLY configuration values for the BMP280.

No logic should ever be placed here.

Changing sensor ranges, filter settings or altitude
parameters should only require editing this file.

============================================================
*/


//==========================================================
// I2C
//==========================================================

constexpr uint8_t BMP280_I2C_ADDRESS = 0x76;


//==========================================================
// Oversampling
//==========================================================

// Temperature Oversampling
constexpr auto BMP280_TEMP_OVERSAMPLING =
    Adafruit_BMP280::SAMPLING_X2;

// Pressure Oversampling
constexpr auto BMP280_PRESSURE_OVERSAMPLING =
    Adafruit_BMP280::SAMPLING_X16;


//==========================================================
// IIR Filter
//==========================================================

constexpr auto BMP280_FILTER =
    Adafruit_BMP280::FILTER_X16;


//==========================================================
// Standby Time
//==========================================================

constexpr auto BMP280_STANDBY =
    Adafruit_BMP280::STANDBY_MS_500;


//==========================================================
// Altitude Calculation
//==========================================================

// Standard atmospheric pressure at sea level (hPa)
constexpr float BMP280_SEA_LEVEL_PRESSURE = 1013.25f;


//==========================================================
// Altitude Low Pass Filter
//==========================================================

// 0.0 = Maximum smoothing (very slow response)
// 1.0 = No filtering
//
// Recommended:
// 0.10 - Very smooth
// 0.15 - Smooth (recommended)
// 0.20 - Balanced
// 0.30 - Fast response

constexpr float BMP280_ALTITUDE_FILTER_ALPHA = 0.15f;