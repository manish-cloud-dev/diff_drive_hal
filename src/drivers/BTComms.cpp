#ifdef USE_BT_COMMS

#include "drivers/BTComms.h"
#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

#if defined(BOARD_UNO)
BTComms::BTComms() : _btSerial(Pins::BT_RX, Pins::BT_TX) {}
#else
BTComms::BTComms() {}
#endif

void BTComms::init() {
#if defined(BOARD_UNO)
    _btSerial.begin(9600);
#elif defined(BOARD_ESP32)
    BT_HW_SERIAL.begin(9600, SERIAL_8N1, Pins::BT_RX, Pins::BT_TX);
#elif defined(BOARD_PICO)
    BT_HW_SERIAL.setTX(Pins::BT_TX);
    BT_HW_SERIAL.setRX(Pins::BT_RX);
    BT_HW_SERIAL.begin(9600);
#else
    BT_HW_SERIAL.begin(9600);
#endif
}

bool BTComms::update(ControlCommand& cmdOut) {
    bool packetParsed = false;

#if defined(BOARD_UNO)
    Stream& port = _btSerial;
#else
    Stream& port = BT_HW_SERIAL;
#endif

    while (port.available() > 0) {
        char c = static_cast<char>(port.read());

        if (c == '<') {
            _receiving = true;
            _bufIdx = 0;
        } else if (c == '>' && _receiving) {
            _buffer[_bufIdx] = '\0';
            if (parsePacket(_buffer, cmdOut)) {
                packetParsed = true;
            }
            _receiving = false;
        } else if (_receiving) {
            if (_bufIdx < MAX_BUFFER - 1) {
                _buffer[_bufIdx++] = c;
            } else {
                _receiving = false;
                _bufIdx = 0;
            }
        }
    }
    return packetParsed;
}

bool BTComms::parsePacket(char* data, ControlCommand& cmdOut) {
    // Supports <throttle,steering> OR <M,mode_index> for remote mode switching
    if (data[0] == 'M' && data[1] == ',') {
        int m = atoi(&data[2]);
        if (m >= 0 && m < static_cast<int>(RobotMode::MODE_COUNT)) {
            cmdOut.modeChangeReq = true;
            cmdOut.targetMode = static_cast<RobotMode>(m);
            cmdOut.throttle = 0;
            cmdOut.steering = 0;
            return true;
        }
        return false;
    }

    char* commaPtr = strchr(data, ',');
    if (commaPtr == nullptr) return false;

    *commaPtr = '\0';
    cmdOut.throttle = constrain(atoi(data), -255, 255);
    cmdOut.steering = constrain(atoi(commaPtr + 1), -255, 255);
    cmdOut.modeChangeReq = false;
    return true;
}

#endif
