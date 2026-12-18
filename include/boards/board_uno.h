#pragma once
#include <Arduino.h>

// HARDWARE NOTES (Arduino Uno - ATmega328P, 5V Logic):
// 1. Timer0 (Pins 5 & 6) runs ~980Hz PWM; Timer1 (9 & 10) & Timer2 (3 & 11) run ~490Hz.
//    Avoid Pin 9/10 for PWM if using Servo library (disables Timer1 PWM).
// 2. HC-05 RX is 3.3V logic! Use a 1k/2k voltage divider on UNO Pin 11 (BT_TX).
// 3. I2C (MPU6050) is fixed on A4 (SDA) and A5 (SCL).

namespace Pins {
    // L298N
    constexpr uint8_t L298N_ENA = 5;  // PWM (Timer0)
    constexpr uint8_t L298N_IN1 = 2;
    constexpr uint8_t L298N_IN2 = 3;
    constexpr uint8_t L298N_ENB = 6;  // PWM (Timer0)
    constexpr uint8_t L298N_IN3 = 4;
    constexpr uint8_t L298N_IN4 = 7;

    // Cytron MDD3A (Requires 4 hardware PWM pins: 3, 5, 6, 11)
    constexpr uint8_t CYTRON_M1A = 5;
    constexpr uint8_t CYTRON_M1B = 6;
    constexpr uint8_t CYTRON_M2A = 3;
    constexpr uint8_t CYTRON_M2B = 11;

    // Bluetooth (SoftwareSerial)
    constexpr uint8_t BT_RX = 10; // Connect to HC-05 TX
    constexpr uint8_t BT_TX = 11; // Connect to HC-05 RX via voltage divider

    // HC-SR04 Ultrasonic (Note: Echo is 5V, safe for Uno)
    constexpr uint8_t SONAR_TRIG = 8;
    constexpr uint8_t SONAR_ECHO = 9;

    // Mode Selector Button (Active LOW with INPUT_PULLUP)
    constexpr uint8_t MODE_BTN = 12;
}
