#include "Communication.h"

#include <WiFi.h>
#include <WebSocketsServer.h>

#include "CommunicationConfig.h"
#include "CommunicationProtocol.h"
#include <ArduinoJson.h>
#include "FlightState.h"
#include "ESCCalibration.h"
#include "Motors.h"
#include "PIDConfig.h"
#include "Telemetry.h"
#include "MotorTest.h"

/*
============================================================
                    Private Variables
============================================================
*/

static WebSocketsServer webSocket(WEBSOCKET_PORT);

static bool connected = false;

/*
============================================================
                    WebSocket Events
============================================================
*/
static void processJsonCommand(const JsonDocument& doc);
static void onWebSocketEvent(
    uint8_t client,
    WStype_t type,
    uint8_t* payload,
    size_t length)
{
    switch (type)
    {
        case WStype_CONNECTED:
        {
            connected = true;
            break;
        }

        case WStype_DISCONNECTED:
        {
            connected = false;
            flightState.receiverConnected = false;
            break;
        }

        case WStype_TEXT:
        {
            const char* message = (const char*)payload;

            if (length > 0 && message[0] == '{')
            {
                JsonDocument doc;

                if (deserializeJson(doc, message) == DeserializationError::Ok)
                {
                    processJsonCommand(doc);
                    flightState.receiverConnected = true;
                    flightState.lastPacketTime = millis();
                }
            }
            else
            {
                if (parsePacket(message))
                {
                    flightState.receiverConnected = true;
                    flightState.lastPacketTime = millis();
                }
            }

            break;
        }

        default:
            break;
    }
}

/*
============================================================
                    Public Functions
============================================================
*/

bool initCommunication()
{
    WiFi.mode(WIFI_AP);

    if (!WiFi.softAP(WIFI_SSID, WIFI_PASSWORD))
    {
        return false;
    }

    webSocket.begin();
    webSocket.onEvent(onWebSocketEvent);

    connected = false;
    flightState.receiverConnected = false;

    return true;
}
void updateCommunication()
{
    webSocket.loop();

    /*
    ============================================================
                    Always Broadcast Telemetry
    ============================================================
    */

    if (connected)
    {
        String packet = getTelemetryPacket();
        webSocket.broadcastTXT(packet);
    }

    /*
    ============================================================
                    Receiver Timeout
    ============================================================
    */

    if (flightState.receiverConnected)
    {
        if (millis() - flightState.lastPacketTime > PACKET_TIMEOUT_MS)
        {
            flightState.receiverConnected = false;
        }
    }
}

bool receiverConnected()
{
    return connected;
}

static void processJsonCommand(const JsonDocument& doc)
{
    if (!doc["command"].is<const char*>())
    {
        return;
    }

    const char* command = doc["command"];

    /*
    ============================================================
                        ARM / DISARM
    ============================================================
    */

    if (strcmp(command, "arm") == 0)
    {
        flightState.armed = true;
        return;
    }

    if (strcmp(command, "disarm") == 0)
    {
        flightState.armed = false;
        return;
    }

    /*
    ============================================================
                    ESC Calibration
    ============================================================
    */

    if (strcmp(command, "esc_calibration_start") == 0)
    {
        startESCCalibration();
        return;
    }

    if (strcmp(command, "esc_calibration_continue") == 0)
    {
        continueESCCalibration();
        return;
    }

    if (strcmp(command, "esc_calibration_finish") == 0)
    {
        finishESCCalibration();
        return;
    }

    /*
    ============================================================
                        Motor Test
    ============================================================
    */

    if (strcmp(command, "motor_test") == 0)
    {
        if (!doc["motor"].is<int>() ||
            !doc["value"].is<int>())
        {
            return;
        }

        int motor = doc["motor"];
        int value = doc["value"];

        if (motor < FRONT_LEFT || motor > REAR_LEFT)
        {
            return;
        }

        setTestMotor(
    static_cast<MotorID>(motor),
    value
);

        return;
    }

    /*
    ============================================================
                        Save PID
    ============================================================
    */

    if (strcmp(command, "save_pid") == 0)
    {
        /*
            Placeholder.

            Later this will write the received PID values
            into the PID module and store them in
            ESP32 Preferences so they persist after reboot.
        */

        return;
    }
    /*
============================================================
                Enable Motor Test
============================================================
*/

if (strcmp(command, "motor_test_enable") == 0)
{
    if (!doc["enabled"].is<bool>())
    {
        return;
    }

    enableMotorTest(doc["enabled"]);

    return;
}
}