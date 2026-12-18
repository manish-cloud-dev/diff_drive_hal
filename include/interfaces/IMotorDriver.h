#pragma once
#include <stdint.h>

class IMotorDriver {
public:
    virtual ~IMotorDriver() = default;
    virtual void init() = 0;
    virtual void setSpeeds(int16_t leftSpeed, int16_t rightSpeed) = 0;
    virtual void stop() = 0;
};
