#pragma once

class IGyro {
public:
    virtual ~IGyro() = default;
    virtual bool init() = 0;
    virtual void update() = 0;
    virtual bool isConnected() const = 0;
    virtual float getYaw() const = 0;
    virtual float getYawRate() const = 0;
    virtual void resetYaw() = 0;
};
