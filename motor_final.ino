#include "ServoModular.h"
#include <Arduino.h>

#define ENA 13
#define IN1 12  
#define IN2 14 
#define ENB 25 
#define IN3 27 
#define IN4 26

static const int motorRxPin = 16;

HardwareSerial motorRxSerial(2);

const int MOTOR_SPEED = 100; // Speed (0-255)
#define FRONT_IR_PIN 33  // IR sensor at the front
#define BACK_IR_PIN 15   // IR sensor at the back

// ---------- Motor Initialization ----------
void setup() {
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(FRONT_IR_PIN, INPUT);
    pinMode(BACK_IR_PIN, INPUT);
    initServos();
    
    Serial.begin(115200);
    while (!Serial) {}
    motorRxSerial.begin(115200, SERIAL_8N1, motorRxPin, /* TX pin not used */ -1);
    Serial.println("L298N Motor Driver Initialized.");
    randomSeed(analogRead(0)); // Seed random generator
}

// ---------- Move Forward ----------
void moveForward() {
    Serial.println("Moving Forward");

    analogWrite(ENA, MOTOR_SPEED);
    analogWrite(ENB, MOTOR_SPEED);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
}

// ---------- Move Backward ----------
void moveBackward() {
    Serial.println("Moving bacward");
    analogWrite(ENA, MOTOR_SPEED);
    analogWrite(ENB, MOTOR_SPEED);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  
}

// ---------- Turn Left ----------
void turnLeft() {
    Serial.println("Turning Left");
    analogWrite(ENA, MOTOR_SPEED);
    analogWrite(ENB, MOTOR_SPEED);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

// ---------- Turn Right ----------
void turnRight() {
    Serial.println("Turning Right");
    analogWrite(ENA, MOTOR_SPEED);
    analogWrite(ENB, MOTOR_SPEED);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
}

// ---------- Stop Motors ----------
void stopMotors() {
    Serial.println("Stopping Motors");
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

// ---------- Random Forward or Backward Movement with IR Checking ----------
void randomForwardBackward() {
    int action = random(0, 2); // 0 for forward, 1 for backward
    unsigned long startTime = millis();
    unsigned long duration = random(1000, 3000); // Random duration between 1-3 seconds
    
    if (action == 0) { // Forward movement
        Serial.println("Random: Moving Forward");
        moveForward();
        
        while (millis() - startTime < duration) {
           int X=digitalRead(FRONT_IR_PIN);
           
            if (X == 1) { // Stop if obstacle detected
              
                moveBackward();
           
                Serial.println("Obstacle detected! Stopping forward movement.");
                stopMotors();
                return;
            }
        }
    } else { // Backward movement
        Serial.println("Random: Moving Backward");
        moveBackward();
        while (millis() - startTime < duration) {
            if (digitalRead(BACK_IR_PIN) == 1) { // Stop if obstacle detected
                moveForward();
                Serial.println("Obstacle detected! Stopping backward movement.");
                stopMotors();
                return;
            }
        }
    }
    stopMotors();
}

// ---------- Random Left or Right Movement (No IR Checking) ----------
void randomRightLeft() {
    int action = random(0, 2); // 0 for left, 1 for right
    int duration = random(500,1000); // Random duration between 1-2 seconds
    
    if (action == 0) {
        Serial.println("Random: Turning Left");
        turnLeft();
    } else {
        Serial.println("Random: Turning Right");
        turnRight();
    }
    delay(duration);
    stopMotors();
}

// ---------- Main Loop ----------
void loop() {
  int incoming = -1;
  bool servoInterrupted = false;

    if (motorRxSerial.available() > 0) {
      incoming = motorRxSerial.read();
      Serial.println(incoming);
      if (incoming >=0 && incoming <=3){
      servoInterrupted = true;
      }
    }
    switch (incoming) {
      case 4:
        wakeUp();
        break;
      case 1:
        sad();
        break;
      case 2:
        happy();
        randomForwardBackward();
        randomForwardBackward();
        break;
      case 3:
        angry();
        randomForwardBackward();
        turnRight();
        delay(200);
        stopMotors();
        delay(100);
        turnLeft();
        delay(200);
        break;
      case 5:
        randomForwardBackward();
        delay(100);
        randomForwardBackward();
        delay(100);
        break;
      // default:
       
    }
        randomForwardBackward();
        unsigned long rest = millis();
        while (millis() - rest < 1000);        
        randomRightLeft();
        unsigned long rest1 = millis();
        while (millis() - rest1 < 1100);
}
