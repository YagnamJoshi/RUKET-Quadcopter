#pragma once

/*
============================================================
                    Communication
============================================================

Handles communication with the transmitter.

Responsibilities:
- Initialize communication hardware
- Receive incoming control packets
- Update FlightState through the protocol parser
- Monitor transmitter connection status

Does NOT know:
- Motors
- PID
- Sensors
- GPS
- Flight controller

============================================================
*/

bool initCommunication();

void updateCommunication();

bool transmitterConnected();