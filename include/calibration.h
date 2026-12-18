#pragma once
#include <stdint.h>

namespace Calibration {
    // --- MOTOR DEADZONE & FRICTION BREAKAWAY ---
    constexpr uint8_t DEADZONE      = 15;
    constexpr uint8_t LEFT_MIN_FWD  = 100;
    constexpr uint8_t LEFT_MIN_REV  = 120;
    constexpr uint8_t RIGHT_MIN_FWD = 90;
    constexpr uint8_t RIGHT_MIN_REV = 98;
    constexpr uint8_t LEFT_MAX_PWM  = 255;
    constexpr uint8_t RIGHT_MAX_PWM = 255;

    // --- STEERING & GYRO RATE/HEADING CONTROL ---
    constexpr float MAX_TURN_RATE        = 150.0f; // deg/s at full stick
    constexpr float STEERING_EXPO        = 0.25f;  // Cubic curve factor (0.0 to 1.0)
    constexpr float STEERING_SENSITIVITY = 1.00f;  // Overall steering scalar
    constexpr float RATE_KP              = -0.8f;  // Angular rate P-gain
    constexpr float RATE_FF              = 0.48f;  // Turn feedforward scalar
    constexpr float GYRO_KP              = -2.5f;  // Straight-line heading-hold P-gain
    constexpr float GYRO_NOISE_FLOOR     = 0.8f;   // deg/s threshold

    // --- TIMING & SAFETY ---
    constexpr uint32_t RC_FAILSAFE_MS    = 500;
    constexpr uint32_t SONAR_INTERVAL_MS = 50;     // 20 Hz max ping rate
    constexpr uint32_t SONAR_TIMEOUT_US  = 25000;  // ~4.3m max range, prevents loop stall
    constexpr uint32_t DEBOUNCE_MS       = 50;
}
