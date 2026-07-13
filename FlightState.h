/*
    RUKET Flight Controller
    File: FlightState.h
    Version: 1.0.0
*/

#ifndef FLIGHT_STATE_H
#define FLIGHT_STATE_H

#include <Arduino.h>

struct FlightState
{
    //==================================================
    // Receiver Commands (From Flutter / LoRa / etc.)
    //==================================================

    float throttle = 0.0f;      // 0.0 - 1.0
    float rollCmd = 0.0f;       // -1.0 to 1.0
    float pitchCmd = 0.0f;      // -1.0 to 1.0
    float yawCmd = 0.0f;        // -1.0 to 1.0

    bool armed = false;
    bool altitudeHold = false;

    //==================================================
    // MPU6050 Raw Data
    //==================================================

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

    float temperature = 0.0f;
    float pressure = 0.0f;
    float altitude = 0.0f;

    bool bmpConnected = false;

    //==================================================
    // GPS
    //==================================================

    bool gpsConnected = false;
    bool gpsFix = false;

    float latitude = 0.0f;
    float longitude = 0.0f;

    float gpsAltitude = 0.0f;
    float groundSpeed = 0.0f;

    uint8_t satellites = 0;

    //==================================================
    // Motor Outputs
    //==================================================

    int motorFL = 1000;
    int motorFR = 1000;
    int motorRR = 1000;
    int motorRL = 1000;

    //==================================================
    // PID Outputs
    //==================================================

    float rollPID = 0.0f;
    float pitchPID = 0.0f;
    float yawPID = 0.0f;

    //==================================================
    // Communication
    //==================================================

    bool receiverConnected = false;
    uint32_t lastPacketTime = 0;

    //==================================================
    // System
    //==================================================

    bool initialized = false;
};

extern FlightState flightState;

#endif