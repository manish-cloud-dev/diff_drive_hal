#pragma once
#ifdef USE_MPU6050

#include "interfaces/IGyro.h"
#include <stdint.h>

class MPU6050Gyro : public IGyro {
public:
    bool init() override;
    void update() override;
    bool isConnected() const override { return _connected; }
    float getYaw() const override { return _currentYaw; }
    float getYawRate() const override { return _gyroZRate; }
    void resetYaw() override { _currentYaw = 0.0f; }

private:
    static constexpr uint8_t MPU_ADDR = 0x68;
    bool _connected = false;
    float _gyroZOffset = 0.0f;
    float _gyroZRate = 0.0f;
    float _currentYaw = 0.0f;
    uint32_t _lastMicros = 0;

    int16_t readRawGyroZ(bool& ok);
};

#endif
