#pragma once

#include <Arduino.h>

/*
============================================================
                    MPU6050 Configuration
============================================================

This file contains ONLY configuration values for the MPU6050.

No logic should ever be placed here.

Changing sensor ranges, filter settings or calibration
parameters should only require editing this file.

============================================================
*/


//==========================================================
// I2C
//==========================================================

constexpr uint8_t MPU6050_ADDRESS = 0x68;

constexpr uint8_t MPU6050_SDA_PIN = 21;
constexpr uint8_t MPU6050_SCL_PIN = 22;


//==========================================================
// Registers
//==========================================================

constexpr uint8_t REG_SMPLRT_DIV      = 0x19;
constexpr uint8_t REG_CONFIG          = 0x1A;
constexpr uint8_t REG_GYRO_CONFIG     = 0x1B;
constexpr uint8_t REG_ACCEL_CONFIG    = 0x1C;

constexpr uint8_t REG_ACCEL_XOUT_H    = 0x3B;
constexpr uint8_t REG_TEMP_OUT_H      = 0x41;
constexpr uint8_t REG_GYRO_XOUT_H     = 0x43;

constexpr uint8_t REG_PWR_MGMT_1      = 0x6B;
constexpr uint8_t REG_WHO_AM_I        = 0x75;


//==========================================================
// Sensor Ranges
//==========================================================

// Accelerometer
constexpr uint8_t ACCEL_RANGE_2G  = 0x00;
constexpr uint8_t ACCEL_RANGE_4G  = 0x08;
constexpr uint8_t ACCEL_RANGE_8G  = 0x10;
constexpr uint8_t ACCEL_RANGE_16G = 0x18;

// Gyroscope
constexpr uint8_t GYRO_RANGE_250DPS  = 0x00;
constexpr uint8_t GYRO_RANGE_500DPS  = 0x08;
constexpr uint8_t GYRO_RANGE_1000DPS = 0x10;
constexpr uint8_t GYRO_RANGE_2000DPS = 0x18;


//==========================================================
// Active Configuration
//==========================================================

constexpr uint8_t ACCEL_RANGE = ACCEL_RANGE_2G;
constexpr uint8_t GYRO_RANGE  = GYRO_RANGE_250DPS;


//==========================================================
// Conversion Factors
//==========================================================

// ±2g
constexpr float ACCEL_SCALE = 16384.0f;

// ±250°/s
constexpr float GYRO_SCALE = 131.0f;

// Temperature
constexpr float TEMPERATURE_SCALE  = 340.0f;
constexpr float TEMPERATURE_OFFSET = 36.53f;


//==========================================================
// Sample Rate
//==========================================================

// Gyroscope Output Rate:
// 8kHz when DLPF disabled
// 1kHz when DLPF enabled

constexpr uint8_t SAMPLE_RATE_DIVIDER = 0;


//==========================================================
// Digital Low Pass Filter
//==========================================================

// 0 = 260Hz
// 1 = 184Hz
// 2 = 94Hz
// 3 = 44Hz
// 4 = 21Hz
// 5 = 10Hz
// 6 = 5Hz

constexpr uint8_t DLPF_SETTING = 3;


//==========================================================
// Calibration
//==========================================================

constexpr uint16_t GYRO_CALIBRATION_SAMPLES = 1000;


//==========================================================
// Complementary Filter
//==========================================================

constexpr float COMPLEMENTARY_FILTER_ALPHA = 0.98f;


//==========================================================
// Safety
//==========================================================

// If no successful sensor read occurs within this period,
// the IMU will be considered disconnected.

constexpr uint32_t IMU_TIMEOUT_MS = 100;