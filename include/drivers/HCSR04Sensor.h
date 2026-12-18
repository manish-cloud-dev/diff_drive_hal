#pragma once
#ifdef USE_HCSR04

#include "interfaces/IDistanceSensor.h"
#include <stdint.h>

class HCSR04Sensor : public IDistanceSensor {
public:
    void init() override;
    void update() override;
    float getDistanceCm() const override { return _distanceCm; }

private:
    uint32_t _lastPingMs = 0;
    float _distanceCm = -1.0f;
};

#endif
