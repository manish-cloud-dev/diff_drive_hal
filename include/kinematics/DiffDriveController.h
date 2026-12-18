#pragma once
#include "interfaces/IMotorDriver.h"
#include "interfaces/IGyro.h"
#include <stdint.h>

class DiffDriveController {
public:
    DiffDriveController(IMotorDriver* motors, IGyro* gyro = nullptr);

    void update(int16_t throttle, int16_t steering);
    void resetHeadingLock();

    // High-level autonomous helpers routed through update() for gyro stabilization
    void moveForward(uint8_t speed);
    void moveBackward(uint8_t speed);
    void turnLeft(uint8_t speed);
    void turnRight(uint8_t speed);
    void stop();

private:
    IMotorDriver* _motors;
    IGyro* _gyro;

    float _targetYaw = 0.0f;
    bool _wasDrivingStraight = false;
};
