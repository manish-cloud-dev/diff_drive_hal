#ifdef USE_MPU6050

#include "drivers/MPU6050Gyro.h"
#include "calibration.h"
#include <Arduino.h>
#include <Wire.h>
#include <math.h>

bool MPU6050Gyro::init() {
    Wire.begin();
#if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(3000, true); // Prevent I2C lockups from motor noise
#endif

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B); // PWR_MGMT_1
    Wire.write(0x00); // Wake up MPU6050
    if (Wire.endTransmission() != 0) {
        _connected = false;
        return false;
    }

    _connected = true;
    delay(300);

    // 300-sample Z-axis bias calibration
    int32_t sum = 0;
    uint16_t validSamples = 0;
    for (uint16_t i = 0; i < 300; i++) {
        bool ok = false;
        int16_t gz = readRawGyroZ(ok);
        if (ok) {
            sum += gz;
            validSamples++;
        }
        delay(3);
    }

    if (validSamples > 0) {
        _gyroZOffset = static_cast<float>(sum) / validSamples;
        _currentYaw = 0.0f;
        _gyroZRate = 0.0f;
        _lastMicros = micros();
        return true;
    }

    _connected = false;
    return false;
}

int16_t MPU6050Gyro::readRawGyroZ(bool& ok) {
    ok = false;
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x47); // GYRO_ZOUT_H
    if (Wire.endTransmission(false) != 0) return 0;

    Wire.requestFrom(MPU_ADDR, static_cast<uint8_t>(2));
#if defined(WIRE_HAS_TIMEOUT)
    if (Wire.getWireTimeoutFlag()) {
        Wire.clearWireTimeoutFlag();
        return 0;
    }
#endif
    if (Wire.available() == 2) {
        ok = true;
        return (Wire.read() << 8) | Wire.read();
    }
    return 0;
}

void MPU6050Gyro::update() {
    if (!_connected) return;

    uint32_t now = micros();
    float dt = (now - _lastMicros) / 1000000.0f;
    _lastMicros = now;

    // Guard against first-loop or I2C stall dt spikes
    if (dt <= 0.0f || dt > 0.05f) return;

    bool ok = false;
    int16_t rawZ = readRawGyroZ(ok);
    if (!ok) return;

    // 131.0 LSB/(deg/s) at default +-250 deg/s full-scale range
    _gyroZRate = (rawZ - _gyroZOffset) / 131.0f;

    // Noise floor prevents stationary drift buildup
    if (fabs(_gyroZRate) > Calibration::GYRO_NOISE_FLOOR) {
        _currentYaw += _gyroZRate * dt;
    } else {
        _gyroZRate = 0.0f;
    }
}

#endif
