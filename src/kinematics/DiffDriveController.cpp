#include "kinematics/DiffDriveController.h"
#include "calibration.h"
#include <Arduino.h>
#include <stdlib.h>

DiffDriveController::DiffDriveController(IMotorDriver* motors, IGyro* gyro)
    : _motors(motors), _gyro(gyro) {}

void DiffDriveController::resetHeadingLock() {
    _wasDrivingStraight = false;
    if (_gyro && _gyro->isConnected()) {
        _targetYaw = _gyro->getYaw();
    }
}

void DiffDriveController::update(int16_t throttle, int16_t steering) {
    if (!_motors) return;

    // Full stop shortcut
    if (abs(throttle) <= Calibration::DEADZONE && abs(steering) <= Calibration::DEADZONE) {
        _motors->stop();
        resetHeadingLock();
        return;
    }

    int16_t finalSteering = 0;
    bool isTurning = (abs(steering) > Calibration::DEADZONE);
    bool drivingStraight = (!isTurning && abs(throttle) > Calibration::DEADZONE);
    bool gyroReady = (_gyro != nullptr && _gyro->isConnected());

    if (isTurning) {
        float normSteer = steering / 255.0f;
        float curvedSteer = ((1.0f - Calibration::STEERING_EXPO) * normSteer +
                             Calibration::STEERING_EXPO * (normSteer * normSteer * normSteer)) *
                            Calibration::STEERING_SENSITIVITY;

        if (gyroReady) {
            float targetRate = -curvedSteer * Calibration::MAX_TURN_RATE;
            float ffOutput = curvedSteer * 255.0f * Calibration::RATE_FF;
            float rateError = targetRate - _gyro->getYawRate();
            float rateCorrection = rateError * Calibration::RATE_KP;
            finalSteering = constrain(static_cast<int16_t>(ffOutput + rateCorrection), -255, 255);
        } else {
            finalSteering = constrain(static_cast<int16_t>(curvedSteer * 255.0f * Calibration::RATE_FF), -255, 255);
        }

        _wasDrivingStraight = false;
        if (gyroReady) _targetYaw = _gyro->getYaw();

    } else if (gyroReady && drivingStraight) {
        if (!_wasDrivingStraight) {
            _targetYaw = _gyro->getYaw();
            _wasDrivingStraight = true;
        }
        float error = _targetYaw - _gyro->getYaw();
        finalSteering = constrain(static_cast<int16_t>(error * Calibration::GYRO_KP), -100, 100);

    } else {
        resetHeadingLock();
    }

    int16_t leftSpeed  = constrain(throttle + finalSteering, -255, 255);
    int16_t rightSpeed = constrain(throttle - finalSteering, -255, 255);

    _motors->setSpeeds(leftSpeed, rightSpeed);
}

void DiffDriveController::moveForward(uint8_t speed) {
    update(static_cast<int16_t>(speed), 0);
}

void DiffDriveController::moveBackward(uint8_t speed) {
    update(-static_cast<int16_t>(speed), 0);
}

void DiffDriveController::turnLeft(uint8_t speed) {
    update(0, -static_cast<int16_t>(speed));
}

void DiffDriveController::turnRight(uint8_t speed) {
    update(0, static_cast<int16_t>(speed));
}

void DiffDriveController::stop() {
    update(0, 0);
}
