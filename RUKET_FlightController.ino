/*
============================================================
                    RUKET Flight Controller
============================================================

Main Entry Point

This file should remain as small as possible.

Responsibilities:
- Initialize all modules
- Execute the main update loop

No flight logic should ever be placed here.

============================================================
*/

#include "Config.h"

#include "Communication.h"
#include "WebGUI.h"
#include "Telemetry.h"

#include "MPU6050.h"
#include "BMP280.h"

#include "Motors.h"
#include "ESCCalibration.h"
#include "Mixer.h"
#include "PID.h"
#include "Failsafe.h"
#include "MotorTest.h"
#include "FlightState.h"

void setup()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("========================================");
    Serial.println("      RUKET Flight Controller");
    Serial.println("========================================");

    flightState.initialized = false;

    /*
    ============================================================
                        Communication
    ============================================================
    */

    initCommunication();
    initWebGUI();

    /*
    ============================================================
                            Sensors
    ============================================================
    */

    initMPU6050();
    initBMP280();

    /*
    ============================================================
                        Flight Control
    ============================================================
    */

    initMotors();
    initMotorTest();
    initPID();
    initFailsafe();
    initTelemetry();

    /*
    ============================================================
                            System
    ============================================================
    */

    flightState.initialized = true;

    Serial.println("System Initialization Complete.");
}

void loop()
{
    const uint32_t now = micros();

    flightState.deltaTime =
        (now - flightState.previousLoopTime) / 1000000.0f;

    flightState.previousLoopTime = now;
    flightState.currentTime = millis();

    updateCommunication();
    updateWebGUI();

    updateMPU6050();
    updateBMP280();

    updateFailsafe();

    updateMotorTest();

    updatePID();

    updateMixer();

    updateMotors();      // ALWAYS LAST

    updateTelemetry();
// Serial.print("Armed: ");
// Serial.print(flightState.armed);

// Serial.print("  Throttle: ");
// Serial.println(flightState.throttle);
//     Serial.print("Throttle: ");
// Serial.print(flightState.throttle);

// Serial.print(" Roll: ");
// Serial.print(flightState.rollCmd);

// Serial.print(" Pitch: ");
// Serial.print(flightState.pitchCmd);

// Serial.print(" Yaw: ");
// Serial.print(flightState.yawCmd);

// Serial.print(" Armed: ");
// Serial.print(flightState.armed);

// Serial.print(" AltHold: ");
// Serial.println(flightState.altitudeHold);
}