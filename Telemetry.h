#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <Arduino.h>

/*
============================================================
                    Public API
============================================================
*/

bool initTelemetry();

void updateTelemetry();

const String& getTelemetryPacket();

#endif