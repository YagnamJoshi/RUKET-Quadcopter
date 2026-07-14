#pragma once

#include <Arduino.h>

#include "Motors.h"

/*
============================================================
                        Motor Test
============================================================

Safe bench testing of individual motors.

Responsibilities

- Drive one motor at a time.
- Automatically stop inactive motors.
- Apply safety limits.
- Timeout if communication is lost.

This module NEVER mixes flight controls.

============================================================
*/


//==========================================================
// Initialization
//==========================================================

bool initMotorTest();


//==========================================================
// Update
//==========================================================

void updateMotorTest();


//==========================================================
// Enable / Disable
//==========================================================

void enableMotorTest(bool enable);

bool motorTestEnabled();


//==========================================================
// Individual Motor Control
//==========================================================

void setTestMotor(
    MotorID motor,
    int pulseWidth);


//==========================================================
// Stop
//==========================================================

void stopMotorTest();