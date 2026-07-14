#pragma once

#include <Arduino.h>

/*
=========================================================
    MPU6050 Public Interface
=========================================================
*/

bool initMPU6050();

void updateMPU6050();

void calibrateGyroscope();

bool imuConnected();

bool isGyroCalibrated();