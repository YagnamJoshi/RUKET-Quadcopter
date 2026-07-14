#pragma once

/*
============================================================
                        BMP280
============================================================

Public interface for the BMP280 sensor.

Responsibilities:
- Initialize the sensor
- Update sensor readings
- Report connection status
- Reset altitude reference

All sensor values are written directly to FlightState.

============================================================
*/


//==========================================================
// Initialization
//==========================================================

bool initBMP280();


//==========================================================
// Update
//==========================================================

void updateBMP280();


//==========================================================
// Status
//==========================================================

bool bmpConnected();


//==========================================================
// Altitude Reference
//==========================================================

// Sets the current altitude as 0 m.
void resetAltitudeReference();