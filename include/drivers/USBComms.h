#pragma once
#ifdef USE_USB_COMMS

#include "interfaces/IComms.h"

class USBComms : public IComms {
public:
    void init() override;
    bool update(ControlCommand& cmdOut) override;

private:
    static constexpr uint8_t MAX_BUFFER = 20;
    char _buffer[MAX_BUFFER];
    uint8_t _bufIdx = 0;
    bool _receiving = false;

    bool parsePacket(char* data, ControlCommand& cmdOut);
};

#endif
