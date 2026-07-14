#include "FlightState.h"
#include "MPU6050.h"

void setup()
{
    Serial.begin(115200);

    Serial.println();
    Serial.println("RUKET IMU TEST");

    if(initMPU6050())
    {
        Serial.println("MPU6050 Ready");

        calibrateGyroscope();
    }
    else
    {
        Serial.println("MPU6050 Failed");
    }
}

void loop()
{
    updateMPU6050();

    Serial.print("Accel X : ");
    Serial.print(flightState.accelX,3);

    Serial.print("   Y : ");
    Serial.print(flightState.accelY,3);

    Serial.print("   Z : ");
    Serial.println(flightState.accelZ,3);

    delay(200);
}