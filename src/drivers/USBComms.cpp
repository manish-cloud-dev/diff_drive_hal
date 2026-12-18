#ifdef USE_USB_COMMS

#include "drivers/USBComms.h"
#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

void USBComms::init() {
    if (!Serial) {
        Serial.begin(115200);
    }
}

bool USBComms::update(ControlCommand& cmdOut) {
    bool packetParsed = false;

    while (Serial.available() > 0) {
        char c = static_cast<char>(Serial.read());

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

bool USBComms::parsePacket(char* data, ControlCommand& cmdOut) {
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
