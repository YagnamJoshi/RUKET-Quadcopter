/*
    RUKET Flight Controller
    File: ESCCalibration.h
    Version: 2.0.0
*/

#ifndef ESC_CALIBRATION_H
#define ESC_CALIBRATION_H

#include <Arduino.h>

enum ESCCalibrationState
{
    ESC_CAL_IDLE,

    ESC_CAL_WAIT_FOR_BATTERY,

    ESC_CAL_WAIT_FOR_FINISH,

    ESC_CAL_COMPLETE
};

void startESCCalibration();

void continueESCCalibration();

void finishESCCalibration();

void cancelESCCalibration();

bool escCalibrationRunning();

const char* getCalibrationMessage();

ESCCalibrationState getCalibrationState();

#endif