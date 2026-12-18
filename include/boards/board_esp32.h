#pragma once
#include <Arduino.h>

// HARDWARE NOTES (ESP32 - 3.3V Logic):
// 1. Avoid strapping pins (GPIO 0, 2, 12, 15) for motor outputs to prevent boot failures.
// 2. GPIO 34-39 are input-only and lack internal pull-ups.
// 3. HC-SR04 ECHO is 5V: Use a voltage divider before feeding into GPIO 35.
// 4. Default Wire I2C uses GPIO 21 (SDA) and GPIO 22 (SCL).

namespace Pins {
    // L298N
    constexpr uint8_t L298N_ENA = 25;
    constexpr uint8_t L298N_IN1 = 26;
    constexpr uint8_t L298N_IN2 = 27;
    constexpr uint8_t L298N_ENB = 14;
    constexpr uint8_t L298N_IN3 = 32;
    constexpr uint8_t L298N_IN4 = 33;

    // Cytron MDD3A
    constexpr uint8_t CYTRON_M1A = 25;
    constexpr uint8_t CYTRON_M1B = 26;
    constexpr uint8_t CYTRON_M2A = 27;
    constexpr uint8_t CYTRON_M2B = 14;

    // Bluetooth (Hardware Serial2 on GPIO 16/17)
    #define BT_HW_SERIAL Serial2
    constexpr uint8_t BT_RX = 16;
    constexpr uint8_t BT_TX = 17;

    // HC-SR04 Ultrasonic
    constexpr uint8_t SONAR_TRIG = 18;
    constexpr uint8_t SONAR_ECHO = 35; // Input-only pin (use voltage divider)

    // Mode Selector Button
    constexpr uint8_t MODE_BTN = 19;
}
