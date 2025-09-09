#pragma once
#include <AccelStepper.h>

class StepperMotor {
private:
    AccelStepper motor;
    int endstopPin;
    long position;   // lépések száma az indulástól

public:
    StepperMotor(int pin1, int pin2, int pin3, int pin4, int endstop);
    void begin();
    void setSpeedRPM(float rpm);
    void setAcceleration(float accel);
    bool canMove();
    void moveSteps(long steps);
    void loop();  // folyamatosan hívni kell a fő ciklusban
    long getPosition();
};