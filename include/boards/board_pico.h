#pragma once
#include <Arduino.h>

// HARDWARE NOTES (Raspberry Pi Pico - RP2040, 3.3V Logic):
// 1. ALL GPIO pins are strictly 3.3V tolerant!
//    - HC-SR04 ECHO outputs 5V: MUST use a 1k/2k voltage divider on SONAR_ECHO!
//    - HC-05 UART is 3.3V native: direct connection to GP0/GP1 is safe.
// 2. Default Wire (I2C0) uses GP4 (SDA) and GP5 (SCL).

namespace Pins {
    // L298N
    constexpr uint8_t L298N_ENA = 6;
    constexpr uint8_t L298N_IN1 = 7;
    constexpr uint8_t L298N_IN2 = 8;
    constexpr uint8_t L298N_ENB = 9;
    constexpr uint8_t L298N_IN3 = 10;
    constexpr uint8_t L298N_IN4 = 11;

    // Cytron MDD3A
    constexpr uint8_t CYTRON_M1A = 6;
    constexpr uint8_t CYTRON_M1B = 7;
    constexpr uint8_t CYTRON_M2A = 8;
    constexpr uint8_t CYTRON_M2B = 9;

    // Bluetooth (Hardware Serial1 on GP0/GP1)
    #define BT_HW_SERIAL Serial1
    constexpr uint8_t BT_TX = 0;
    constexpr uint8_t BT_RX = 1;

    // HC-SR04 Ultrasonic (Use 5V->3.3V level shifter/divider on ECHO)
    constexpr uint8_t SONAR_TRIG = 14;
    constexpr uint8_t SONAR_ECHO = 15;

    // Mode Selector Button
    constexpr uint8_t MODE_BTN = 16;
}
