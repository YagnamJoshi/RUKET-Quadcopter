#include "BMP280.h"

#include <Wire.h>
#include <Adafruit_BMP280.h>

#include "BMP280Config.h"
#include "FlightState.h"
#include "Filters.h"

/*
============================================================
                    Private Variables
============================================================
*/

static Adafruit_BMP280 bmp;

static bool connected = false;

static float altitudeReference = 0.0f;

// Low-pass filter for altitude
// Previous filtered altitude
static float filteredAltitude = 0.0f;


/*
============================================================
                    Initialization
============================================================
*/

bool initBMP280()
{
    connected = bmp.begin(BMP280_I2C_ADDRESS);

    flightState.bmpConnected = connected;

    if (!connected)
    {
        return false;
    }

    bmp.setSampling(
        Adafruit_BMP280::MODE_NORMAL,
        BMP280_TEMP_OVERSAMPLING,
        BMP280_PRESSURE_OVERSAMPLING,
        BMP280_FILTER,
        BMP280_STANDBY);
altitudeReference = bmp.readAltitude(BMP280_SEA_LEVEL_PRESSURE);

// Initialize filter with current altitude
filteredAltitude = 0.0f;
flightState.temperature = 0.0f;
flightState.pressure = 0.0f;
flightState.altitude = 0.0f;
    return true;
}


/*
============================================================
                    Status
============================================================
*/

bool bmpConnected()
{
    return connected;
}

/*
============================================================
                    Sensor Update
============================================================
*/

void updateBMP280()
{
    if (!connected)
    {
        flightState.bmpConnected = false;
        return;
    }

    // Read temperature (°C)
    float temperature = bmp.readTemperature();

    // Read pressure (Pa)
    float pressure = bmp.readPressure();

    // Read altitude above sea level (m)
    float altitude = bmp.readAltitude(BMP280_SEA_LEVEL_PRESSURE);

    // Validate readings
    if (isnan(temperature) ||
        isnan(pressure) ||
        isnan(altitude))
    {
        connected = false;
        flightState.bmpConnected = false;
        return;
    }

    // Convert to altitude relative to the reference point
    altitude -= altitudeReference;

    // Low-pass filter
    filteredAltitude = lowPassFilter(
        altitude,
        filteredAltitude,
        BMP280_ALTITUDE_FILTER_ALPHA);

    // Update FlightState
    flightState.bmpConnected = true;
    flightState.temperature = temperature;
    flightState.pressure = pressure;
    flightState.altitude = filteredAltitude;
}

void resetAltitudeReference()
{
    if (!connected)
    {
        return;
    }

    altitudeReference = bmp.readAltitude(BMP280_SEA_LEVEL_PRESSURE);
    filteredAltitude = 0.0f;
}