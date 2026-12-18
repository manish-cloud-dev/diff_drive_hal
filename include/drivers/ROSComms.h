#pragma once
#ifdef USE_ROS_COMMS

#include "interfaces/IComms.h"
#include <ros.h>
#include <geometry_msgs/Twist.h>
#include <std_msgs/UInt8.h>

class ROSComms : public IComms {
public:
    ROSComms();
    void init() override;
    bool update(ControlCommand& cmdOut) override;

private:
    static constexpr float MAX_LINEAR_VEL  = 0.5f; // m/s corresponding to PWM 255
    static constexpr float MAX_ANGULAR_VEL = 2.0f; // rad/s corresponding to PWM 255

    ros::NodeHandle _nh;
    ros::Subscriber<geometry_msgs::Twist, ROSComms> _cmdVelSub;
    ros::Subscriber<std_msgs::UInt8, ROSComms> _modeSub;

    ControlCommand _latestCmd;
    bool _hasNewCmd = false;

    void onCmdVel(const geometry_msgs::Twist& msg);
    void onModeSelect(const std_msgs::UInt8& msg);
};

#endif
