#ifdef USE_CYTRON_MDD3A

#include "drivers/CytronMDD3ADriver.h"
#include "board_config.h"
#include "calibration.h"
#include <Arduino.h>

void CytronMDD3ADriver::init() {
    pinMode(Pins::CYTRON_M1A, OUTPUT);
    pinMode(Pins::CYTRON_M1B, OUTPUT);
    pinMode(Pins::CYTRON_M2A, OUTPUT);
    pinMode(Pins::CYTRON_M2B, OUTPUT);
    stop();
}

void CytronMDD3ADriver::setSpeeds(int16_t leftSpeed, int16_t rightSpeed) {
    applyMotor(Pins::CYTRON_M1A, Pins::CYTRON_M1B,
               leftSpeed, Calibration::LEFT_MIN_FWD, Calibration::LEFT_MIN_REV, Calibration::LEFT_MAX_PWM);
    applyMotor(Pins::CYTRON_M2A, Pins::CYTRON_M2B,
               rightSpeed, Calibration::RIGHT_MIN_FWD, Calibration::RIGHT_MIN_REV, Calibration::RIGHT_MAX_PWM);
}

void CytronMDD3ADriver::stop() {
    applyMotor(Pins::CYTRON_M1A, Pins::CYTRON_M1B, 0, 0, 0, 0);
    applyMotor(Pins::CYTRON_M2A, Pins::CYTRON_M2B, 0, 0, 0, 0);
}

void CytronMDD3ADriver::applyMotor(uint8_t pinA, uint8_t pinB,
                                   int16_t speed, uint8_t minFwd, uint8_t minRev, uint8_t maxPwm) {
    // Sign-Magnitude PWM: One pin gets PWM duty cycle, the opposite pin stays LOW
    if (speed > Calibration::DEADZONE) {
        uint8_t pwm = map(speed, Calibration::DEADZONE + 1, 255, minFwd, maxPwm);
        analogWrite(pinA, pwm);
        analogWrite(pinB, 0);
    } else if (speed < -Calibration::DEADZONE) {
        uint8_t pwm = map(-speed, Calibration::DEADZONE + 1, 255, minRev, maxPwm);
        analogWrite(pinA, 0);
        analogWrite(pinB, pwm);
    } else {
        analogWrite(pinA, 0);
        analogWrite(pinB, 0);
    }
}

#endif
