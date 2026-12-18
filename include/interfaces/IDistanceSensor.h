#pragma once

class IDistanceSensor {
public:
    virtual ~IDistanceSensor() = default;
    virtual void init() = 0;
    virtual void update() = 0;
    virtual float getDistanceCm() const = 0; // Returns -1.0f if out of range / no echo
};
