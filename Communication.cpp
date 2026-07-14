#include "Communication.h"

#include <WiFi.h>
#include <WebSocketsServer.h>

#include "CommunicationConfig.h"
#include "CommunicationProtocol.h"
#include <ArduinoJson.h>
#include "FlightState.h"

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
            flightState.transmitterConnected = true;
            break;
        }

        case WStype_DISCONNECTED:
        {
            connected = false;
            flightState.transmitterConnected = false;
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
                    flightState.lastPacketTime = millis();
                }
            }
            else
            {
                if (parsePacket(message))
                {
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
    flightState.transmitterConnected = false;

    return true;
}

void updateCommunication()
{
    webSocket.loop();

    if (connected)
    {
        if (millis() - flightState.lastPacketTime > PACKET_TIMEOUT_MS)
        {
            connected = false;
            flightState.transmitterConnected = false;
        }
    }
}

bool transmitterConnected()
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

    if (strcmp(command, "arm") == 0)
    {
        flightState.armed = true;
    }
    else if (strcmp(command, "disarm") == 0)
    {
        flightState.armed = false;
    }
    else if (strcmp(command, "esc_calibration_start") == 0)
    {
        // TODO
    }
    else if (strcmp(command, "esc_calibration_continue") == 0)
    {
        // TODO
    }
    else if (strcmp(command, "esc_calibration_finish") == 0)
    {
        // TODO
    }
    else if (strcmp(command, "motor_test") == 0)
    {
        // TODO
    }
    else if (strcmp(command, "save_pid") == 0)
    {
        // TODO
    }
}