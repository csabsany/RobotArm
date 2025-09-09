#include "RobotArm.h"

RobotArm::RobotArm()
    : motor1(14, 27, 12, 26, 34),   // pin1, pin2, pin3, pin4, endstop
      motor2(25, 32, 33, 23, 35),
      motor3(19, 18, 5, 17, 36),
      gripper(4) {}  // gripper marad Servo vagy ESP32Servo

void RobotArm::begin() {
    motor1.begin();
    motor2.begin();
    motor3.begin();
    gripper.begin();
}