#include "Telemetry.h"

#include <Arduino.h>

#include "TelemetryConfig.h"
#include "FlightState.h"
#include "ESCCalibration.h"
/*
============================================================
                    Private Variables
============================================================
*/

static String telemetryPacket = "{}";

static uint32_t lastTelemetryUpdate = 0;

/*
============================================================
                Private Function Prototypes
============================================================
*/

static void buildTelemetryPacket();

/*
============================================================
                    Public Functions
============================================================
*/

bool initTelemetry()
{
    telemetryPacket.reserve(512);

    buildTelemetryPacket();

    lastTelemetryUpdate = millis();

    return true;
}

void updateTelemetry()
{
    const uint32_t interval = 1000UL / TELEMETRY_RATE_HZ;

    if (millis() - lastTelemetryUpdate < interval)
    {
        return;
    }

    lastTelemetryUpdate = millis();

    buildTelemetryPacket();
}

const String& getTelemetryPacket()
{
    return telemetryPacket;
}

/*
============================================================
                Private Functions
============================================================
*/

static void buildTelemetryPacket()
{
    telemetryPacket = "{";

    /*
    ============================================================
                        Flight State
    ============================================================
    */

    telemetryPacket += "\"armed\":";
    telemetryPacket += (flightState.armed ? "true" : "false");

    telemetryPacket += ",\"receiver\":";
    telemetryPacket += (flightState.receiverConnected ? "true" : "false");

    /*
    ============================================================
                            IMU
    ============================================================
    */

    telemetryPacket += ",\"roll\":";
    telemetryPacket += String(flightState.roll, 2);

    telemetryPacket += ",\"pitch\":";
    telemetryPacket += String(flightState.pitch, 2);

    telemetryPacket += ",\"yaw\":";
    telemetryPacket += String(flightState.yaw, 2);

    /*
    ============================================================
                        BMP280
    ============================================================
    */

    telemetryPacket += ",\"altitude\":";
    telemetryPacket += String(flightState.altitude, 2);

    telemetryPacket += ",\"temperature\":";
    telemetryPacket += String(flightState.temperature, 2);

    telemetryPacket += ",\"pressure\":";
    telemetryPacket += String(flightState.pressure, 0);

        /*
    ============================================================
                            PID
    ============================================================
    */

#if SEND_PID

    telemetryPacket += ",\"rollPID\":";
    telemetryPacket += String(flightState.rollPID, 2);

    telemetryPacket += ",\"pitchPID\":";
    telemetryPacket += String(flightState.pitchPID, 2);

    telemetryPacket += ",\"yawPID\":";
    telemetryPacket += String(flightState.yawPID, 2);

#endif

    /*
    ============================================================
                            GPS
    ============================================================
    */

#if SEND_GPS

    telemetryPacket += ",\"latitude\":";
    telemetryPacket += String(flightState.latitude, 6);

    telemetryPacket += ",\"longitude\":";
    telemetryPacket += String(flightState.longitude, 6);

    telemetryPacket += ",\"satellites\":";
    telemetryPacket += String(flightState.satellites);

    telemetryPacket += ",\"speed\":";
    telemetryPacket += String(flightState.groundSpeed, 2);

#endif

    /*
    ============================================================
                        Battery
    ============================================================
    */

#if SEND_BATTERY

telemetryPacket += ",\"batteryVoltage\":";
telemetryPacket += String(flightState.batteryVoltage, 2);

telemetryPacket += ",\"batteryPercent\":";
telemetryPacket += String(flightState.batteryPercentage, 0);



#endif
/*
============================================================
                    ESC Calibration
============================================================
*/

telemetryPacket += ",\"escState\":";
telemetryPacket += String((int)getCalibrationState());

telemetryPacket += ",\"escMessage\":\"";
telemetryPacket += getCalibrationMessage();
telemetryPacket += "\"";
    /*
    ============================================================
                            End Packet
    ============================================================
    */

    telemetryPacket += "}";
}