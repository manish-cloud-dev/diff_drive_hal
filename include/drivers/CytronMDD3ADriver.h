#pragma once
#ifdef USE_CYTRON_MDD3A

#include "interfaces/IMotorDriver.h"

class CytronMDD3ADriver : public IMotorDriver {
public:
    void init() override;
    void setSpeeds(int16_t leftSpeed, int16_t rightSpeed) override;
    void stop() override;

private:
    void applyMotor(uint8_t pinA, uint8_t pinB,
                    int16_t speed, uint8_t minFwd, uint8_t minRev, uint8_t maxPwm);
};

#endif
