#pragma once

/*
============================================================
                Communication Protocol
============================================================

Parses incoming packets and updates FlightState.

Example packet:

0.53,-0.12,0.22,0.01,1,0

↓

throttle
roll
pitch
yaw
armed
altitudeHold

Returns true if the packet is valid.

============================================================
*/

bool parsePacket(const char* packet);