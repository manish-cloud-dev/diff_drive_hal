#ifdef USE_ROS_COMMS

#include "drivers/ROSComms.h"
#include <Arduino.h>

ROSComms::ROSComms()
    : _cmdVelSub("cmd_vel", &ROSComms::onCmdVel, this),
      _modeSub("robot_mode", &ROSComms::onModeSelect, this),
      _latestCmd{0, 0, false, RobotMode::MANUAL_RC} {}

void ROSComms::init() {
    _nh.getHardware()->setBaud(115200);
    _nh.initNode();
    _nh.subscribe(_cmdVelSub);
    _nh.subscribe(_modeSub);
}

bool ROSComms::update(ControlCommand& cmdOut) {
    _nh.spinOnce();
    if (_hasNewCmd) {
        cmdOut = _latestCmd;
        _hasNewCmd = false;
        _latestCmd.modeChangeReq = false;
        return true;
    }
    return false;
}

void ROSComms::onCmdVel(const geometry_msgs::Twist& msg) {
    float normLin = constrain(msg.linear.x / MAX_LINEAR_VEL, -1.0f, 1.0f);
    // ROS standard: +angular.z is CCW (Left). Invert if steering convention is +Right.
    float normAng = constrain(-msg.angular.z / MAX_ANGULAR_VEL, -1.0f, 1.0f);

    _latestCmd.throttle = static_cast<int16_t>(normLin * 255.0f);
    _latestCmd.steering = static_cast<int16_t>(normAng * 255.0f);
    _latestCmd.modeChangeReq = false;
    _hasNewCmd = true;
}

void ROSComms::onModeSelect(const std_msgs::UInt8& msg) {
    if (msg.data < static_cast<uint8_t>(RobotMode::MODE_COUNT)) {
        _latestCmd.modeChangeReq = true;
        _latestCmd.targetMode = static_cast<RobotMode>(msg.data);
        _latestCmd.throttle = 0;
        _latestCmd.steering = 0;
        _hasNewCmd = true;
    }
}

#endif
