#include "CommunicationProtocol.h"

#include <stdlib.h>
#include <string.h>

#include "FlightState.h"

/*
============================================================
                    Packet Format
============================================================

Packet Structure:

throttle,roll,pitch,yaw,armed,altitudeHold

Example:

0.530,-0.120,0.220,0.010,1,0

Updates:

flightState.throttle
flightState.rollCmd
flightState.pitchCmd
flightState.yawCmd
flightState.armed
flightState.altitudeHold

Returns:
true  -> Packet parsed successfully
false -> Invalid packet

============================================================
*/

bool parsePacket(const char* packet)
{
    if (packet == nullptr)
    {
        return false;
    }

    // Create a writable copy for strtok()
    char buffer[64];

    strncpy(buffer, packet, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    char* token;

    // Throttle
    token = strtok(buffer, ",");
    if (token == nullptr) return false;
    flightState.throttle = atof(token);

    // Roll
    token = strtok(nullptr, ",");
    if (token == nullptr) return false;
    flightState.rollCmd = atof(token);

    // Pitch
    token = strtok(nullptr, ",");
    if (token == nullptr) return false;
    flightState.pitchCmd = atof(token);

    // Yaw
    token = strtok(nullptr, ",");
    if (token == nullptr) return false;
    flightState.yawCmd = atof(token);

    // Armed
    token = strtok(nullptr, ",");
    if (token == nullptr) return false;
    flightState.armed = (atoi(token) != 0);

    // Altitude Hold
    token = strtok(nullptr, ",");
    if (token == nullptr) return false;
    flightState.altitudeHold = (atoi(token) != 0);

    // Reject packets with extra fields
    if (strtok(nullptr, ",") != nullptr)
    {
        return false;
    }

    return true;
    
}