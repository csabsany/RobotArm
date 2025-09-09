#pragma once
#include "Stepper.h"
#include "Gripper.h"

class RobotArm {
public:
    StepperMotor motor1;
    StepperMotor motor2;
    StepperMotor motor3;
    Gripper gripper;

    RobotArm();
    void begin();
};