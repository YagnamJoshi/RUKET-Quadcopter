#include <Wire.h>
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp;

void setup()
{
    Serial.begin(115200);

    while (!Serial)
        ;

    Wire.begin(21, 22);

    Serial.println();
    Serial.println("==================================");
    Serial.println("BMP280 Test");
    Serial.println("==================================");

    if (!bmp.begin(0x76))
    {
        Serial.println("BMP280 NOT FOUND!");

        while (true)
            delay(1000);
    }

    Serial.println("BMP280 Connected!");

    bmp.setSampling(
        Adafruit_BMP280::MODE_NORMAL,
        Adafruit_BMP280::SAMPLING_X2,
        Adafruit_BMP280::SAMPLING_X16,
        Adafruit_BMP280::FILTER_X16,
        Adafruit_BMP280::STANDBY_MS_500);

    Serial.println("Sampling Configured");
    Serial.println();
}

void loop()
{
    float temperature = bmp.readTemperature();
    float pressure = bmp.readPressure();
    float altitude = bmp.readAltitude(1013.25);

    Serial.print("Temperature : ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Pressure    : ");
    Serial.print(pressure);
    Serial.println(" Pa");

    Serial.print("Altitude    : ");
    Serial.print(altitude);
    Serial.println(" m");

    Serial.println("----------------------------------");

    delay(1000);
}