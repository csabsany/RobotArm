#include <Arduino.h>
#include <Ps3Controller.h>
#include "RobotArm.h"

RobotArm robot;

// PS3 callback
void notify() {
    // D-Pad → Motor1 + Motor2
    if (Ps3.event.button_down.up) {
        robot.motor1.moveSteps(1);
        Serial.printf("[Motor1] előre, pozíció: %ld\n", robot.motor1.getPosition());
    }
    if (Ps3.event.button_down.down) {
        robot.motor1.moveSteps(-1);
        Serial.printf("[Motor1] hátra, pozíció: %ld\n", robot.motor1.getPosition());
    }
    if (Ps3.event.button_down.left) {
        robot.motor2.moveSteps(-1);
        Serial.printf("[Motor2] balra, pozíció: %ld\n", robot.motor2.getPosition());
    }
    if (Ps3.event.button_down.right) {
        robot.motor2.moveSteps(1);
        Serial.printf("[Motor2] jobbra, pozíció: %ld\n", robot.motor2.getPosition());
    }

    // L1 / R1 → Motor3
    if (Ps3.event.button_down.l1) {
        robot.motor3.moveSteps(-1);
        Serial.printf("[Motor3] lefelé, pozíció: %ld\n", robot.motor3.getPosition());
    }
    if (Ps3.event.button_down.r1) {
        robot.motor3.moveSteps(1);
        Serial.printf("[Motor3] felfelé, pozíció: %ld\n", robot.motor3.getPosition());
    }

    // Gombok → Gripper
    if (Ps3.event.button_down.cross) {
        robot.gripper.open();
        Serial.println("[Gripper] nyitás (0°)");
    }
    if (Ps3.event.button_down.circle) {
        robot.gripper.close();
        Serial.println("[Gripper] zárás (90°)");
    }
}

void onConnect() {
    Serial.println("[PS3] Controller connected!");
}

void setup() {
    Serial.begin(115200);
    Serial.println("[SYSTEM] Robotkar indítása...");
    robot.begin();
    Serial.println("[SYSTEM] Robotkar inicializálva");

    // PS3 callback-ok
    Ps3.attach(notify);
    Ps3.attachOnConnect(onConnect);

    // Saját ESP32 MAC address
    Ps3.begin("01:02:03:04:05:06");
    Serial.println("[SYSTEM] PS3 vezérlés indítva");
}

void loop() {
    // Stepper motorok futtatása
    robot.motor1.loop();
    robot.motor2.loop();
    robot.motor3.loop();
}