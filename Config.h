/*
    RUKET Flight Controller
    File: Config.h
    Version: 1.0
*/

#ifndef CONFIG_H
#define CONFIG_H

// =====================================================
//                    BOARD SETTINGS
// =====================================================

#define BOARD_NAME          "RUKET Flight Controller"
#define FIRMWARE_VERSION    "1.0"

// =====================================================
//                    WIFI SETTINGS
// =====================================================

#define WIFI_SSID           "RUKET"
#define WIFI_PASSWORD       "12345678"

#define WEBSOCKET_PORT      81

// =====================================================
//                    I2C BUS
// =====================================================

#define I2C_SDA_PIN         21
#define I2C_SCL_PIN         22

// =====================================================
//                    GPS
// =====================================================

// ESP32 UART2
#define GPS_RX_PIN          16      // ESP32 RX2 <- GPS TX
#define GPS_TX_PIN          17      // ESP32 TX2 -> GPS RX

#define GPS_BAUDRATE        9600

// =====================================================
//                    LoRa (SX1278)
// =====================================================

// SPI
#define LORA_SCK_PIN        19
#define LORA_MISO_PIN       18
#define LORA_MOSI_PIN       23

#define LORA_CS_PIN         5
#define LORA_RST_PIN        14

// Optional interrupt pin
// Leave -1 if unused
#define LORA_DIO0_PIN       -1

#define LORA_FREQUENCY      433E6

// =====================================================
//                    MOTORS
// =====================================================

// Clockwise from Front Left
#define MOTOR_FRONT_LEFT    32
#define MOTOR_FRONT_RIGHT   33
#define MOTOR_REAR_RIGHT    26
#define MOTOR_REAR_LEFT     25

// PWM
#define ESC_FREQUENCY       50
#define ESC_RESOLUTION      16

#define MOTOR_FL_CHANNEL    0
#define MOTOR_FR_CHANNEL    1
#define MOTOR_RR_CHANNEL    2
#define MOTOR_RL_CHANNEL    3

// ESC Pulse Width (microseconds)
#define ESC_MIN             1000
#define ESC_MAX             2000
#define ESC_ARM             1000
#define ESC_IDLE            1050

// =====================================================
//                    CONTROL LOOP
// =====================================================

#define CONTROL_LOOP_HZ     250

#define COMMUNICATION_HZ    50

#define TELEMETRY_HZ        10

// =====================================================
//                    FAILSAFE
// =====================================================

#define FAILSAFE_TIMEOUT_MS 500

// =====================================================
//                    JOYSTICK
// =====================================================

#define STICK_DEADBAND      0.05f

// =====================================================
//                    PID LIMITS
// =====================================================

#define PID_OUTPUT_LIMIT    250.0f

#define INTEGRAL_LIMIT      100.0f

// =====================================================
//                    ALTITUDE HOLD
// =====================================================

#define ALTITUDE_MAX_SPEED  1.0f

// =====================================================
//                    BATTERY
// =====================================================

// Future use
#define LOW_BATTERY_WARNING 10.8f
#define LOW_BATTERY_CRITICAL 10.2f

#endif