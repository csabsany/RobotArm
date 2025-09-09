#include "Stepper.h"

StepperMotor::StepperMotor(int pin1, int pin2, int pin3, int pin4, int endstop)
    : motor(AccelStepper::FULL4WIRE, pin1, pin3, pin2, pin4),  // 4-vezetékes stepper
      endstopPin(endstop),
      position(0) {
    motor.setMaxSpeed(1000);     // alap max sebesség (lépés/s)
    motor.setAcceleration(200);  // alap gyorsulás (lépés/s^2)
}

void StepperMotor::begin() {
    pinMode(endstopPin, INPUT_PULLUP);
}

void StepperMotor::setSpeedRPM(float rpm) {
    // Feltételezzük, hogy a motor 2048 lépés/fordulat (28BYJ-48 ULN2003 driverrel).
    float stepsPerSecond = (rpm / 60.0) * 2048;
    motor.setMaxSpeed(stepsPerSecond);
}

void StepperMotor::setAcceleration(float accel) {
    motor.setAcceleration(accel);
}

bool StepperMotor::canMove() {
    return digitalRead(endstopPin) == HIGH;  // LOW = végállás
}

void StepperMotor::moveSteps(long steps) {
    if (canMove()) {
        motor.move(steps);   // relatív lépések
        position += steps;
    } else {
        Serial.println("Végállás elérve!");
    }
}

void StepperMotor::loop() {
    motor.run();  // ezt folyamatosan hívni kell a loop()-ban
}

long StepperMotor::getPosition() {
    return position;
}