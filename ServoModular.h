#ifndef SERVOMODULAR_H
#define SERVOMODULAR_H

#include <Arduino.h>
#include <ESP32Servo.h>

// ---------- Servo Pins ----------
#define LEFT_HAND_SERVO_PIN  5   
#define RIGHT_HAND_SERVO_PIN 18  

// ---------- Function Prototypes ----------
void initServos();
void angry();
void wakeUp();
void sad();
void happy();
void randomServoMovement();

#endif
