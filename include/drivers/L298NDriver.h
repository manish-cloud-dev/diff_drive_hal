#pragma once
#ifdef USE_L298N

#include "interfaces/IMotorDriver.h"

class L298NDriver : public IMotorDriver {
public:
    void init() override;
    void setSpeeds(int16_t leftSpeed, int16_t rightSpeed) override;
    void stop() override;

private:
    void applyMotor(uint8_t enPin, uint8_t dir1, uint8_t dir2,
                    int16_t speed, uint8_t minFwd, uint8_t minRev, uint8_t maxPwm);
};

#endif
