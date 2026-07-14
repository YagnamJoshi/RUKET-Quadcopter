/*
    RUKET Flight Controller
    File: Motors.h
    Version: 2.0.0
*/

#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

enum MotorID
{
    FRONT_LEFT = 0,
    FRONT_RIGHT,
    REAR_RIGHT,
    REAR_LEFT
};

void initMotors();

void updateMotors();

void armMotors();

void disarmMotors();

bool motorsArmed();

void stopMotors();

void setMotorOutputs(
    int frontLeft,
    int frontRight,
    int rearRight,
    int rearLeft);

void testMotor(
    MotorID motor,
    int pulseWidth);

int getMotorOutput(MotorID motor);

#endif