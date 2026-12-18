#pragma once
#ifdef USE_BT_COMMS

#include "interfaces/IComms.h"
#include "board_config.h"

#if defined(BOARD_UNO)
    #include <SoftwareSerial.h>
#endif

class BTComms : public IComms {
public:
    BTComms();
    void init() override;
    bool update(ControlCommand& cmdOut) override;

private:
    static constexpr uint8_t MAX_BUFFER = 20;
    char _buffer[MAX_BUFFER];
    uint8_t _bufIdx = 0;
    bool _receiving = false;

#if defined(BOARD_UNO)
    SoftwareSerial _btSerial;
#endif

    bool parsePacket(char* data, ControlCommand& cmdOut);
};

#endif
