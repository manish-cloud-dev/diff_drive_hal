#pragma once
#include <Arduino.h>

// HARDWARE NOTES (STM32F103C8 "Blue Pill" - 3.3V Logic with select 5V-tolerant pins):
// 1. Pins PA8-PA10, PB6-PB15 are 5V-tolerant ("FT" in datasheet), making PB12/PB13 safe for HC-SR04.
// 2. Avoid PA11/PA12 if using native USB CDC Serial.
// 3. Default Wire I2C1 uses PB7 (SDA) and PB6 (SCL).
// 4. Hardware Serial1 uses PA9 (TX) and PA10 (RX).

namespace Pins {
    // L298N (PA0, PA1, PA2, PA3 have hardware TIM2 PWM)
    constexpr uint8_t L298N_ENA = PA0;
    constexpr uint8_t L298N_IN1 = PA4;
    constexpr uint8_t L298N_IN2 = PA5;
    constexpr uint8_t L298N_ENB = PA1;
    constexpr uint8_t L298N_IN3 = PA6;
    constexpr uint8_t L298N_IN4 = PA7;

    // Cytron MDD3A (All 4 channels on TIM2 PWM)
    constexpr uint8_t CYTRON_M1A = PA0;
    constexpr uint8_t CYTRON_M1B = PA1;
    constexpr uint8_t CYTRON_M2A = PA2;
    constexpr uint8_t CYTRON_M2B = PA3;

    // Bluetooth (Hardware Serial1)
    #define BT_HW_SERIAL Serial1
    constexpr uint8_t BT_TX = PA9;
    constexpr uint8_t BT_RX = PA10;

    // HC-SR04 Ultrasonic (PB12/PB13 are 5V tolerant)
    constexpr uint8_t SONAR_TRIG = PB12;
    constexpr uint8_t SONAR_ECHO = PB13;

    // Mode Selector Button
    constexpr uint8_t MODE_BTN = PB14;
}
