#ifndef TELEMETRY_CONFIG_H
#define TELEMETRY_CONFIG_H

#include <Arduino.h>

/*
============================================================
                Telemetry Update Rate
============================================================
*/

constexpr uint16_t TELEMETRY_RATE_HZ = 50;

/*
============================================================
                Optional Packet Sections
============================================================
*/

constexpr bool SEND_PID = true;

constexpr bool SEND_GPS = true;

constexpr bool SEND_BATTERY = true;

#endif