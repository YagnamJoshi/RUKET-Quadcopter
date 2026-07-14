/*
    ============================================================
                        RUKET Flight Controller
                           MPU6050 Driver
    ------------------------------------------------------------
    File    : MPU6050.cpp
    Module  : Sensors
    Version : 2.0.0
    ============================================================
*/

#include "MPU6050.h"
#include "MPU6050Config.h"
#include "FlightState.h"

#include <Wire.h>
#include <math.h>

/*
============================================================
                    Internal State
============================================================
*/

namespace
{
    struct IMUData
    {
        //------------------------------------------------------
        // Connection
        //------------------------------------------------------

        bool connected = false;
        bool gyroCalibrated = false;
        uint32_t calibrationSamples = 0;

        //------------------------------------------------------
        // Raw Sensor Values
        //------------------------------------------------------

        int16_t rawAccelX = 0;
        int16_t rawAccelY = 0;
        int16_t rawAccelZ = 0;

        int16_t rawTemperature = 0;

        int16_t rawGyroX = 0;
        int16_t rawGyroY = 0;
        int16_t rawGyroZ = 0;

        //------------------------------------------------------
        // Converted Values
        //------------------------------------------------------

        float accelX = 0.0f;
        float accelY = 0.0f;
        float accelZ = 0.0f;

        float gyroX = 0.0f;
        float gyroY = 0.0f;
        float gyroZ = 0.0f;

        float temperature = 0.0f;

        //------------------------------------------------------
        // Timing
        //------------------------------------------------------

        uint32_t previousMicros = 0;
        float deltaTime = 0.0f;

        //------------------------------------------------------
        // Orientation
        //------------------------------------------------------

       //------------------------------------------------------
// Accelerometer Angles
//------------------------------------------------------

        float rollAccel = 0.0f;
        float pitchAccel = 0.0f;

        //------------------------------------------------------
        // Integrated Gyroscope
        //------------------------------------------------------

        float gyroYaw = 0.0f;

        //------------------------------------------------------
        // Final Orientation
        //------------------------------------------------------

        float roll = 0.0f;
        float pitch = 0.0f;
        float yaw = 0.0f;

        //------------------------------------------------------
        // Calibration
        //------------------------------------------------------

        float gyroOffsetX = 0.0f;
        float gyroOffsetY = 0.0f;
        float gyroOffsetZ = 0.0f;
    };

    IMUData imu;
}

/*
============================================================
                Low-Level I2C Functions
============================================================
*/

static bool writeByte(uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(MPU6050_ADDRESS);

    Wire.write(reg);
    Wire.write(value);

    return (Wire.endTransmission() == 0);
}

static bool readByte(uint8_t reg, uint8_t &value)
{
    Wire.beginTransmission(MPU6050_ADDRESS);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
        return false;

    if (Wire.requestFrom(MPU6050_ADDRESS, (uint8_t)1) != 1)
        return false;

    value = Wire.read();

    return true;
}

static bool readBytes(uint8_t reg,
                      uint8_t *buffer,
                      uint8_t length)
{
    Wire.beginTransmission(MPU6050_ADDRESS);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
        return false;

    if (Wire.requestFrom(MPU6050_ADDRESS, length) != length)
        return false;

    for (uint8_t i = 0; i < length; i++)
    {
        buffer[i] = Wire.read();
    }

    return true;
}

/*
============================================================
            Sensor Initialization Helpers
============================================================
*/

static bool wakeSensor()
{
    return writeByte(REG_PWR_MGMT_1, 0x00);
}

static bool configureAccelerometer()
{
    return writeByte(REG_ACCEL_CONFIG, ACCEL_RANGE);
}

static bool configureGyroscope()
{
    return writeByte(REG_GYRO_CONFIG, GYRO_RANGE);
}

static bool configureDLPF()
{
    return writeByte(REG_CONFIG, DLPF_SETTING);
}

static bool configureSampleRate()
{
    return writeByte(REG_SMPLRT_DIV, SAMPLE_RATE_DIVIDER);
}

/*
============================================================
                Raw Sensor Reading
============================================================
*/

static bool readRawData()
{
    uint8_t buffer[14];

    if (!readBytes(REG_ACCEL_XOUT_H, buffer, 14))
        return false;

    imu.rawAccelX = (int16_t)((buffer[0] << 8) | buffer[1]);
    imu.rawAccelY = (int16_t)((buffer[2] << 8) | buffer[3]);
    imu.rawAccelZ = (int16_t)((buffer[4] << 8) | buffer[5]);

    imu.rawTemperature = (int16_t)((buffer[6] << 8) | buffer[7]);

    imu.rawGyroX = (int16_t)((buffer[8] << 8) | buffer[9]);
    imu.rawGyroY = (int16_t)((buffer[10] << 8) | buffer[11]);
    imu.rawGyroZ = (int16_t)((buffer[12] << 8) | buffer[13]);

    return true;
}

/*
============================================================
                Unit Conversion
============================================================
*/

static void convertUnits()
{
    imu.accelX = (float)imu.rawAccelX / ACCEL_SCALE;
    imu.accelY = (float)imu.rawAccelY / ACCEL_SCALE;
    imu.accelZ = (float)imu.rawAccelZ / ACCEL_SCALE;

    imu.gyroX =
        ((float)imu.rawGyroX / GYRO_SCALE) - imu.gyroOffsetX;

    imu.gyroY =
        ((float)imu.rawGyroY / GYRO_SCALE) - imu.gyroOffsetY;

    imu.gyroZ =
        ((float)imu.rawGyroZ / GYRO_SCALE) - imu.gyroOffsetZ;

    imu.temperature =
        ((float)imu.rawTemperature / TEMPERATURE_SCALE)
        + TEMPERATURE_OFFSET;
}

/*
============================================================
            Accelerometer Angle Calculation
============================================================
*/

static void calculateAccelAngles()
{
    imu.rollAccel =
        atan2f(
            imu.accelY,
            imu.accelZ)
        * 180.0f / PI;

    imu.pitchAccel =
        atan2f(
            -imu.accelX,
            sqrtf(
                imu.accelY * imu.accelY +
                imu.accelZ * imu.accelZ))
        * 180.0f / PI;
}

/*
============================================================
                    Timing
============================================================
*/

static void updateDeltaTime()
{
    uint32_t now = micros();

    if (imu.previousMicros == 0)
    {
        imu.deltaTime = 0.0f;
    }
    else
    {
        imu.deltaTime =
            (float)(now - imu.previousMicros) / 1000000.0f;
    }

    imu.previousMicros = now;
}


/*
============================================================
                Gyroscope Integration
============================================================
*/

static void integrateGyroscope()
{
    imu.roll  += imu.gyroX * imu.deltaTime;
    imu.pitch += imu.gyroY * imu.deltaTime;
    imu.yaw   += imu.gyroZ * imu.deltaTime;
}

/*
============================================================
            Complementary Filter
============================================================
*/

static void applyComplementaryFilter()
{
    imu.roll =
        COMPLEMENTARY_FILTER_ALPHA * imu.roll +
        (1.0f - COMPLEMENTARY_FILTER_ALPHA) * imu.rollAccel;

    imu.pitch =
        COMPLEMENTARY_FILTER_ALPHA * imu.pitch +
        (1.0f - COMPLEMENTARY_FILTER_ALPHA) * imu.pitchAccel;

    // No magnetometer yet.
    // Yaw is gyro-only.
}

/*
============================================================
            Orientation Pipeline
============================================================
*/

static void calculateOrientation()
{
    calculateAccelAngles();

    integrateGyroscope();

    applyComplementaryFilter();
}
/*
============================================================
                FlightState Update
============================================================
*/

static void updateFlightState()
{
    flightState.imuConnected = imu.connected;

    flightState.accelX = imu.accelX;
    flightState.accelY = imu.accelY;
    flightState.accelZ = imu.accelZ;

    flightState.roll = imu.roll;
    flightState.pitch = imu.pitch;
    flightState.yaw = imu.yaw;

    flightState.temperature = imu.temperature;

    flightState.deltaTime = imu.deltaTime;

}

/*
============================================================
                    Initialization
============================================================
*/

bool initMPU6050()
{
    Wire.begin(
        MPU6050_SDA_PIN,
        MPU6050_SCL_PIN);

    if (!wakeSensor())
    {
        imu.connected = false;
        updateFlightState();
        return false;
    }

    if (!configureSampleRate())
    {
        imu.connected = false;
        updateFlightState();
        return false;
    }

    if (!configureDLPF())
    {
        imu.connected = false;
        updateFlightState();
        return false;
    }

    if (!configureGyroscope())
    {
        imu.connected = false;
        updateFlightState();
        return false;
    }

    if (!configureAccelerometer())
    {
        imu.connected = false;
        updateFlightState();
        return false;
    }

    if (!readRawData())
    {
        imu.connected = false;
        updateFlightState();
        return false;
    }

   updateDeltaTime();

    convertUnits();

    calculateAccelAngles();

    imu.roll = imu.rollAccel;
    imu.pitch = imu.pitchAccel;
    imu.yaw = 0.0f;


    imu.connected = true;

    updateFlightState();

    return true;
}

/*
============================================================
                Main Update
============================================================
*/

void updateMPU6050()
{
    if (!readRawData())
    {
        imu.connected = false;
        updateFlightState();
        return;
    }

    imu.connected = true;

    updateDeltaTime();

    convertUnits();

    calculateOrientation();

    updateFlightState();
}

/*
============================================================
                Calibration
============================================================
*/

void calibrateGyroscope()
{
    Serial.println();
    Serial.println("================================");
    Serial.println("Gyroscope Calibration");
    Serial.println("Keep the IMU completely still...");
    Serial.println("================================");

    imu.gyroOffsetX = 0.0f;
    imu.gyroOffsetY = 0.0f;
    imu.gyroOffsetZ = 0.0f;

    imu.calibrationSamples = 0;

    float sumX = 0.0f;
    float sumY = 0.0f;
    float sumZ = 0.0f;

    for(uint16_t i = 0; i < GYRO_CALIBRATION_SAMPLES; i++)
    {
        if(readRawData())
        {
            sumX += (float)imu.rawGyroX / GYRO_SCALE;
            sumY += (float)imu.rawGyroY / GYRO_SCALE;
            sumZ += (float)imu.rawGyroZ / GYRO_SCALE;

            imu.calibrationSamples++;
        }

        delay(2);
    }

    if(imu.calibrationSamples == 0)
    {
        Serial.println("Calibration Failed!");

        imu.gyroCalibrated = false;

        return;
    }

    imu.gyroOffsetX =
        sumX / imu.calibrationSamples;

    imu.gyroOffsetY =
        sumY / imu.calibrationSamples;

    imu.gyroOffsetZ =
        sumZ / imu.calibrationSamples;

    imu.gyroCalibrated = true;

    Serial.println("Calibration Complete");
    Serial.print("Offset X : ");
    Serial.println(imu.gyroOffsetX,4);

    Serial.print("Offset Y : ");
    Serial.println(imu.gyroOffsetY,4);

    Serial.print("Offset Z : ");
    Serial.println(imu.gyroOffsetZ,4);

    Serial.println();
}

/*
============================================================
                    Status
============================================================
*/

bool imuConnected()
{
    return imu.connected;
}

bool isGyroCalibrated()
{
    return imu.gyroCalibrated;
}