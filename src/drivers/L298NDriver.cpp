#ifdef USE_L298N

#include "drivers/L298NDriver.h"
#include "board_config.h"
#include "calibration.h"
#include <Arduino.h>

void L298NDriver::init() {
    pinMode(Pins::L298N_ENA, OUTPUT);
    pinMode(Pins::L298N_IN1, OUTPUT);
    pinMode(Pins::L298N_IN2, OUTPUT);
    pinMode(Pins::L298N_ENB, OUTPUT);
    pinMode(Pins::L298N_IN3, OUTPUT);
    pinMode(Pins::L298N_IN4, OUTPUT);
    stop();
}

void L298NDriver::setSpeeds(int16_t leftSpeed, int16_t rightSpeed) {
    applyMotor(Pins::L298N_ENA, Pins::L298N_IN1, Pins::L298N_IN2,
               leftSpeed, Calibration::LEFT_MIN_FWD, Calibration::LEFT_MIN_REV, Calibration::LEFT_MAX_PWM);
    applyMotor(Pins::L298N_ENB, Pins::L298N_IN3, Pins::L298N_IN4,
               rightSpeed, Calibration::RIGHT_MIN_FWD, Calibration::RIGHT_MIN_REV, Calibration::RIGHT_MAX_PWM);
}

void L298NDriver::stop() {
    applyMotor(Pins::L298N_ENA, Pins::L298N_IN1, Pins::L298N_IN2, 0, 0, 0, 0);
    applyMotor(Pins::L298N_ENB, Pins::L298N_IN3, Pins::L298N_IN4, 0, 0, 0, 0);
}

void L298NDriver::applyMotor(uint8_t enPin, uint8_t dir1, uint8_t dir2,
                             int16_t speed, uint8_t minFwd, uint8_t minRev, uint8_t maxPwm) {
    if (speed > Calibration::DEADZONE) {
        uint8_t pwm = map(speed, Calibration::DEADZONE + 1, 255, minFwd, maxPwm);
        digitalWrite(dir1, HIGH);
        digitalWrite(dir2, LOW);
        analogWrite(enPin, pwm);
    } else if (speed < -Calibration::DEADZONE) {
        uint8_t pwm = map(-speed, Calibration::DEADZONE + 1, 255, minRev, maxPwm);
        digitalWrite(dir1, LOW);
        digitalWrite(dir2, HIGH);
        analogWrite(enPin, pwm);
    } else {
        digitalWrite(dir1, LOW);
        digitalWrite(dir2, LOW);
        analogWrite(enPin, 0);
    }
}

#endif
