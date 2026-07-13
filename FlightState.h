/*
    RUKET Flight Controller
    File: FlightState.h
    Version: 1.1.0
*/

#ifndef FLIGHTSTATE_H
#define FLIGHTSTATE_H

#include <Arduino.h>

struct FlightState
{
    //==================================================
    // Receiver (Flutter / LoRa / ESP-NOW)
    //==================================================

    float throttle = 0.0f;          // 0.0 -> 1.0
    float rollCmd = 0.0f;           // -1.0 -> 1.0
    float pitchCmd = 0.0f;          // -1.0 -> 1.0
    float yawCmd = 0.0f;            // -1.0 -> 1.0

    bool armed = false;
    bool altitudeHold = false;

    //==================================================
    // MPU6050 Raw Values
    //==================================================

    bool imuConnected = false;

    float accelX = 0.0f;
    float accelY = 0.0f;
    float accelZ = 0.0f;

    float gyroX = 0.0f;
    float gyroY = 0.0f;
    float gyroZ = 0.0f;

    //==================================================
    // Estimated Orientation
    //==================================================

    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f;

    //==================================================
    // BMP280
    //==================================================

    bool bmpConnected = false;

    float temperature = 0.0f;
    float pressure = 0.0f;
    float altitude = 0.0f;

    //==================================================
    // GPS
    //==================================================

    bool gpsConnected = false;
    bool gpsFix = false;

    double latitude = 0.0;
    double longitude = 0.0;

    float gpsAltitude = 0.0f;
    float groundSpeed = 0.0f;
    float course = 0.0f;

    uint8_t satellites = 0;

    //==================================================
    // PID Corrections
    //==================================================

    float rollPID = 0.0f;
    float pitchPID = 0.0f;
    float yawPID = 0.0f;

    //==================================================
    // Battery (Future)
    //==================================================

    float batteryVoltage = 0.0f;
    float batteryPercentage = 0.0f;

    bool batteryLow = false;

    //==================================================
    // Communication
    //==================================================

    bool receiverConnected = false;

    uint32_t lastPacketTime = 0;

    //==================================================
    // Loop Timing
    //==================================================

    uint32_t currentTime = 0;
    uint32_t previousLoopTime = 0;

    float deltaTime = 0.0f;

    //==================================================
    // System
    //==================================================

    bool initialized = false;
};

extern FlightState flightState;

#endif