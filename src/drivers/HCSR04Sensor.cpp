#ifdef USE_HCSR04

#include "drivers/HCSR04Sensor.h"
#include "board_config.h"
#include "calibration.h"
#include <Arduino.h>

void HCSR04Sensor::init() {
    pinMode(Pins::SONAR_TRIG, OUTPUT);
    pinMode(Pins::SONAR_ECHO, INPUT);
    digitalWrite(Pins::SONAR_TRIG, LOW);
}

void HCSR04Sensor::update() {
    uint32_t now = millis();
    if (now - _lastPingMs < Calibration::SONAR_INTERVAL_MS) {
        return; // Enforce 20Hz max ping rate to prevent acoustic echoes & loop stalls
    }
    _lastPingMs = now;

    digitalWrite(Pins::SONAR_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(Pins::SONAR_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(Pins::SONAR_TRIG, LOW);

    uint32_t duration = pulseIn(Pins::SONAR_ECHO, HIGH, Calibration::SONAR_TIMEOUT_US);
    if (duration == 0) {
        _distanceCm = -1.0f; // Out of range or timeout
    } else {
        _distanceCm = (duration * 0.0343f) * 0.5f;
    }
}

#endif
