#include "Gripper.h"

Gripper::Gripper(int servoPin) : pin(servoPin), angle(90) {}

void Gripper::begin() {
    servo.attach(pin);
    servo.write(angle);
}

void Gripper::setAngle(int newAngle) {
    angle = constrain(newAngle, 0, 180);
    servo.write(angle);
}

void Gripper::open() { setAngle(0); }
void Gripper::close() { setAngle(90); }