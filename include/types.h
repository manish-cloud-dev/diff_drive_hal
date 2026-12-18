#pragma once
#include <stdint.h>

enum class RobotMode : uint8_t {
    MANUAL_RC = 0,
    SAFE_RC,
    OBSTACLE_AVOID,
    FOLLOW_ME,
    MODE_COUNT // Helper for modulo wrapping
};

struct ControlCommand {
    int16_t throttle;     // -255 to +255
    int16_t steering;     // -255 to +255
    bool modeChangeReq;   // True if remote requested a mode switch
    RobotMode targetMode; // Optional specific target mode
};
