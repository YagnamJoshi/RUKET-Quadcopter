/*
    RUKET Flight Controller
    File: Motors.cpp
    Version: 2.0.0
*/

#include "Motors.h"

#include <ESP32Servo.h>

#include "../Config.h"

Servo motorFL;
Servo motorFR;
Servo motorRR;
Servo motorRL;

//==================================================
// Internal State
//==================================================

static bool armed = false;

static int motorOutput[4] =
{
    ESC_MIN,
    ESC_MIN,
    ESC_MIN,
    ESC_MIN
};

//==================================================
// Internal Helpers
//==================================================

static inline int limitOutput(int value)
{
    return constrain(value, ESC_MIN, ESC_MAX);
}

static void writeMotor(
    MotorID motor,
    int pulse)
{
    pulse = limitOutput(pulse);

    switch (motor)
    {
        case FRONT_LEFT:
            motorFL.writeMicroseconds(pulse);
            break;

        case FRONT_RIGHT:
            motorFR.writeMicroseconds(pulse);
            break;

        case REAR_RIGHT:
            motorRR.writeMicroseconds(pulse);
            break;

        case REAR_LEFT:
            motorRL.writeMicroseconds(pulse);
            break;
    }
}

static void writeAllMotors(int pulse)
{
    pulse = limitOutput(pulse);

    motorFL.writeMicroseconds(pulse);
    motorFR.writeMicroseconds(pulse);
    motorRR.writeMicroseconds(pulse);
    motorRL.writeMicroseconds(pulse);
}

//==================================================
// Public Functions
//==================================================

void initMotors()
{
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    motorFL.setPeriodHertz(ESC_FREQUENCY);
    motorFR.setPeriodHertz(ESC_FREQUENCY);
    motorRR.setPeriodHertz(ESC_FREQUENCY);
    motorRL.setPeriodHertz(ESC_FREQUENCY);

    motorFL.attach(
        MOTOR_FRONT_LEFT,
        ESC_MIN,
        ESC_MAX);

    motorFR.attach(
        MOTOR_FRONT_RIGHT,
        ESC_MIN,
        ESC_MAX);

    motorRR.attach(
        MOTOR_REAR_RIGHT,
        ESC_MIN,
        ESC_MAX);

    motorRL.attach(
        MOTOR_REAR_LEFT,
        ESC_MIN,
        ESC_MAX);

    stopMotors();
}

void armMotors()
{
    armed = true;

    // Set internal outputs to idle
    motorOutput[FRONT_LEFT]  = ESC_IDLE;
    motorOutput[FRONT_RIGHT] = ESC_IDLE;
    motorOutput[REAR_RIGHT]  = ESC_IDLE;
    motorOutput[REAR_LEFT]   = ESC_IDLE;

    // Immediately command all ESCs to idle speed
    writeAllMotors(ESC_IDLE);
}

void disarmMotors()
{
    armed = false;

    stopMotors();
}

bool motorsArmed()
{
    return armed;
}

void stopMotors()
{
    writeAllMotors(ESC_MIN);

    motorOutput[FRONT_LEFT]  = ESC_MIN;
    motorOutput[FRONT_RIGHT] = ESC_MIN;
    motorOutput[REAR_RIGHT]  = ESC_MIN;
    motorOutput[REAR_LEFT]   = ESC_MIN;
}

void setMotorOutputs(
    int frontLeft,
    int frontRight,
    int rearRight,
    int rearLeft)
{
    motorOutput[FRONT_LEFT]  = limitOutput(frontLeft);
    motorOutput[FRONT_RIGHT] = limitOutput(frontRight);
    motorOutput[REAR_RIGHT]  = limitOutput(rearRight);
    motorOutput[REAR_LEFT]   = limitOutput(rearLeft);
}

void updateMotors()
{
    if (!armed)
    {
        stopMotors();
        return;
    }

    writeMotor(FRONT_LEFT,  motorOutput[FRONT_LEFT]);
    writeMotor(FRONT_RIGHT, motorOutput[FRONT_RIGHT]);
    writeMotor(REAR_RIGHT,  motorOutput[REAR_RIGHT]);
    writeMotor(REAR_LEFT,   motorOutput[REAR_LEFT]);
}

void testMotor(
    MotorID motor,
    int pulseWidth)
{
    pulseWidth = limitOutput(pulseWidth);

    writeMotor(motor, pulseWidth);
}

int getMotorOutput(MotorID motor)
{
    return motorOutput[motor];
}