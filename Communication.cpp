#include "Communication.h"

#include <WiFi.h>
#include <WebSocketsServer.h>

#include "CommunicationConfig.h"
#include "CommunicationProtocol.h"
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
            if (parsePacket((const char*)payload))
            {
                flightState.lastPacketTime = millis();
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