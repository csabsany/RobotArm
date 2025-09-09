#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>

class Gripper {
private:
    Servo servo;
    int pin;
    int angle;

public:
    Gripper(int servoPin);
    void begin();
    void setAngle(int newAngle);
    void open();
    void close();
};