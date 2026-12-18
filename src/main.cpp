#include <Arduino.h>
#include "board_config.h"
#include "calibration.h"
#include "types.h"

// Include abstract HAL interfaces unconditionally so pointer types always exist
#include "interfaces/IMotorDriver.h"
#include "interfaces/IComms.h"
#include "interfaces/IGyro.h"
#include "interfaces/IDistanceSensor.h"

#include "drivers/ModeButton.h"
#include "kinematics/DiffDriveController.h"


#include "drivers/ModeButton.h"
#include "kinematics/DiffDriveController.h"

// =========================================================================
// COMPILE-TIME DEPENDENCY INJECTION
// =========================================================================

// 1. Motor Driver Selection
#if defined(USE_L298N)
    #include "drivers/L298NDriver.h"
    L298NDriver motorDriver;
#elif defined(USE_CYTRON_MDD3A)
    #include "drivers/CytronMDD3ADriver.h"
    CytronMDD3ADriver motorDriver;
#else
    #error "Define either USE_L298N or USE_CYTRON_MDD3A in platformio.ini"
#endif

// 2. Comms Selection
#if defined(USE_BT_COMMS)
    #include "drivers/BTComms.h"
    BTComms commsDriver;
    IComms* commsPtr = &commsDriver;
#elif defined(USE_USB_COMMS)
    #include "drivers/USBComms.h"
    USBComms commsDriver;
    IComms* commsPtr = &commsDriver;
#elif defined(USE_ROS_COMMS)
    #include "drivers/ROSComms.h"
    ROSComms commsDriver;
    IComms* commsPtr = &commsDriver;
#else
    IComms* commsPtr = nullptr;
#endif

// 3. Gyro Selection
#if defined(USE_MPU6050)
    #include "drivers/MPU6050Gyro.h"
    MPU6050Gyro gyroSensor;
    IGyro* gyroPtr = &gyroSensor;
#else
    IGyro* gyroPtr = nullptr;
#endif

// 4. Distance Sensor Selection
#if defined(USE_HCSR04)
    #include "drivers/HCSR04Sensor.h"
    HCSR04Sensor distanceSensor;
    IDistanceSensor* sonarPtr = &distanceSensor;
#else
    IDistanceSensor* sonarPtr = nullptr;
#endif

// Instantiate Hardware-Agnostic Controller & UI
DiffDriveController driveController(&motorDriver, gyroPtr);
ModeButton modeButton;

// State Machine Variables
RobotMode currentMode = RobotMode::MANUAL_RC;
ControlCommand activeCmd = {0, 0, false, RobotMode::MANUAL_RC};
uint32_t lastPacketMs = 0;

void switchMode(RobotMode newMode) {
    if (currentMode == newMode) return;
    currentMode = newMode;
    driveController.stop();
    activeCmd.throttle = 0;
    activeCmd.steering = 0;

#ifndef USE_ROS_COMMS // Avoid colliding with ROS serial stream
    Serial.print(F("Mode switched to: "));
    Serial.println(static_cast<uint8_t>(currentMode));
#endif
}

void setup() {
#ifndef USE_ROS_COMMS
    Serial.begin(9600);
#endif

    motorDriver.init();
    modeButton.init();

    if (commsPtr) commsPtr->init();
    if (sonarPtr) sonarPtr->init();
    if (gyroPtr) {
#ifndef USE_ROS_COMMS
        Serial.println(F("Calibrating Gyro (Keep Still)..."));
#endif
        gyroPtr->init();
        gyroPtr->resetYaw();
    }

    lastPacketMs = millis();
#ifndef USE_ROS_COMMS
    Serial.println(F("HAL System Ready."));
#endif
}

void loop() {
    // 1. Update Sensors
    if (gyroPtr) gyroPtr->update();
    if (sonarPtr) sonarPtr->update();

    // 2. Check Physical Mode Button
    if (modeButton.update()) {
        uint8_t next = (static_cast<uint8_t>(currentMode) + 1) % static_cast<uint8_t>(RobotMode::MODE_COUNT);
        switchMode(static_cast<RobotMode>(next));
    }

    // 3. Poll Communication Interface
    ControlCommand incoming;
    if (commsPtr && commsPtr->update(incoming)) {
        lastPacketMs = millis();
        if (incoming.modeChangeReq) {
            switchMode(incoming.targetMode);
        } else {
            activeCmd = incoming;
        }
    }

    // 4. Execute Active Mode State Machine
    float distCm = sonarPtr ? sonarPtr->getDistanceCm() : -1.0f;

    switch (currentMode) {
        case RobotMode::MANUAL_RC: {
            if (millis() - lastPacketMs > Calibration::RC_FAILSAFE_MS) {
                driveController.stop();
            } else {
                driveController.update(activeCmd.throttle, activeCmd.steering);
            }
            break;
        }

        case RobotMode::SAFE_RC: {
            if (millis() - lastPacketMs > Calibration::RC_FAILSAFE_MS) {
                driveController.stop();
            } else {
                int16_t safeThrottle = activeCmd.throttle;
                // Block forward motion if obstacle detected within 25 cm
                if (safeThrottle > 0 && distCm > 0.0f && distCm < 25.0f) {
                    safeThrottle = 0;
                }
                driveController.update(safeThrottle, activeCmd.steering);
            }
            break;
        }

        case RobotMode::OBSTACLE_AVOID: {
            if (distCm > 0.0f && distCm < 30.0f) {
                driveController.turnRight(150);
            } else {
                driveController.moveForward(140); // Uses gyro heading-hold automatically
            }
            break;
        }

        case RobotMode::FOLLOW_ME: {
            if (distCm > 0.0f && distCm < 15.0f) {
                driveController.moveBackward(130);
            } else if (distCm >= 25.0f && distCm <= 60.0f) {
                driveController.moveForward(140);
            } else {
                driveController.stop();
            }
            break;
        }

        default:
            driveController.stop();
            break;
    }
}
