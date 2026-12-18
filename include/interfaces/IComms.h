#pragma once
#include "types.h"

class IComms {
public:
    virtual ~IComms() = default;
    virtual void init() = 0;
    virtual bool update(ControlCommand& cmdOut) = 0; // Returns true if new command arrived
};
