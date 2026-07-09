#include "ServoModular.h"

// ---------- Global Servo Objects ----------
static Servo leftHandServo;
static Servo rightHandServo;

// ---------- Servo Positions ----------
const int HI_ANGLE = 135;
const int HUG_ANGLE = 90;
const int HAPPY_MIN = 90;
const int HAPPY_MAX = 135;
const int ANGRY_MIN = 45;
const int ANGRY_MAX = 135;
const int RANDOM_MIN = 0;
const int RANDOM_MAX = 45;
const int STEP_SIZE = 5;  // Increment angle by 5 degrees per step
const int DEFAULT_ANGLE = 0;  // Default servo position

// ---------- Timing Constants ----------
const unsigned long HI_DURATION = 5000;     // 5 seconds
const unsigned long SAD_DURATION = 5000;    // 5 seconds
const unsigned long HAPPY_DURATION = 2000;  // 2 seconds
const unsigned long ANGRY_DURATION = 2000;  // 2 seconds
const unsigned long RANDOM_DURATION = 2000; // 2 seconds
const unsigned long REST_DELAY = 500;       // 500ms rest after function
const int GAP_DELAY = 50;     // Smooth Transition
const int Latency = 100;

// ---------- Function Control Variables ----------
volatile bool servoInterrupted = false;  // Flag to stop execution on new command

// ---------- Initialize Servos ----------
void initServos() {
    leftHandServo.attach(LEFT_HAND_SERVO_PIN);
    rightHandServo.attach(RIGHT_HAND_SERVO_PIN);

    leftHandServo.write(180 - DEFAULT_ANGLE);
    // unsigned long late = millis();
    // while (millis() - late < Latency); // late start
    rightHandServo.write(DEFAULT_ANGLE);
}

// ---------- Interrupt Function & Delay Before New Command ----------
void stopCurrentFunction() {
    servoInterrupted = true;
    Serial.println("Function interrupted! Stopping...");

    // Wait for 500ms before executing the next function
    unsigned long restStart = millis();
    while (millis() - restStart < REST_DELAY);

    servoInterrupted = false;  // Reset flag
}

// ---------- Angry Function (Opposite Motion) ----------
void angry() {
    Serial.println("Angry function: Moving arms in opposite directions.");
    unsigned long startTime = millis();
    int leftTarget = ANGRY_MAX;
    int rightTarget = ANGRY_MIN;
    bool increasing = true;

    while (millis() - startTime < ANGRY_DURATION) {
        if (servoInterrupted) return stopCurrentFunction();  // Check if interrupted

        if (increasing) {
            leftTarget -= STEP_SIZE;  // Left arm moves down (135 → 45)
            rightTarget += STEP_SIZE; // Right arm moves up (45 → 135)
            if (leftTarget <= ANGRY_MIN) increasing = false;
        } else {
            leftTarget += STEP_SIZE;  // Left arm moves up (45 → 135)
            rightTarget -= STEP_SIZE; // Right arm moves down (135 → 45)
            if (leftTarget >= ANGRY_MAX) increasing = true;
        }

        leftHandServo.write(180 - leftTarget);
        // unsigned long late = millis();
        // while (millis() - late < Latency); // late start
        rightHandServo.write(rightTarget);
        unsigned long gap = millis();
        while (millis() - gap < GAP_DELAY);  // Smooth movement
    }

    // Return to default position
    leftHandServo.write(180 - DEFAULT_ANGLE);
    rightHandServo.write(DEFAULT_ANGLE);
    Serial.println("Returning to default position.");

    // 500ms Rest
    unsigned long restStart = millis();
    while (millis() - restStart < REST_DELAY);
}

// ---------- Wake-Up Function (Hi) ----------
void wakeUp() {
    Serial.println("Wake-up detected! Moving to HI position.");
    rightHandServo.write(HI_ANGLE);

    unsigned long startTime = millis();
    while (millis() - startTime < HI_DURATION) {
        if (servoInterrupted) return stopCurrentFunction();
    }

    // Return to default position
    leftHandServo.write(180 - DEFAULT_ANGLE);
    // unsigned long late = millis();
    // while (millis() - late < Latency); // late start
    rightHandServo.write(DEFAULT_ANGLE);
    Serial.println("Returning to default position.");
}

// ---------- Sad Function (Hug Position) ----------
void sad() {
    Serial.println("Sad function: Moving to hug position.");
    leftHandServo.write(180 - HUG_ANGLE);
    // unsigned long late = millis();
    // while (millis() - late < Latency); // late start
    rightHandServo.write(HUG_ANGLE);

    unsigned long startTime = millis();
    while (millis() - startTime < SAD_DURATION) {
        if (servoInterrupted) return stopCurrentFunction();
    }

    // Return to default position
    leftHandServo.write(180 - DEFAULT_ANGLE);
    // unsigned long late1 = millis();
    // while (millis() - late1 < Latency); // late start
    rightHandServo.write(DEFAULT_ANGLE);
    Serial.println("Returning to default position.");
}

// ---------- Happy Function (Waving between 90°-135°) ----------
void happy() {
    Serial.println("Happy function: Waving hands.");
    unsigned long startTime = millis();
    int leftTarget = HAPPY_MIN;
    int rightTarget = HAPPY_MIN;
    bool increasing = true;

    while (millis() - startTime < HAPPY_DURATION) {
        if (servoInterrupted) return stopCurrentFunction();

        if (increasing) {
            leftTarget += STEP_SIZE;
            rightTarget += STEP_SIZE;
            if (leftTarget >= HAPPY_MAX) increasing = false;
        } else {
            leftTarget -= STEP_SIZE;
            rightTarget -= STEP_SIZE;
            if (leftTarget <= HAPPY_MIN) increasing = true;
        }

        leftHandServo.write(180 - leftTarget);
        // unsigned long late = millis();
        // while (millis() - late < Latency); // late start
        rightHandServo.write(rightTarget);
        unsigned long gap = millis();
        while (millis() - gap < GAP_DELAY);  // Smooth movement
    }

    // Return to default position
    leftHandServo.write(180 - DEFAULT_ANGLE);
    // unsigned long late1 = millis();
    // while (millis() - late1 < Latency); // late start
    rightHandServo.write(DEFAULT_ANGLE);
    Serial.println("Returning to default position.");

    // 500ms Rest
    unsigned long restStart = millis();
    while (millis() - restStart < REST_DELAY);
}

// ---------- Random Servo Movement (0°-45°) ----------
void randomServoMovement() {
    Serial.println("Random function: Small movements.");
    unsigned long startTime = millis();
    int leftTarget = RANDOM_MIN;
    int rightTarget = RANDOM_MIN;
    bool increasing = true;

    while (millis() - startTime < RANDOM_DURATION) {
        if (servoInterrupted) return stopCurrentFunction();

        if (increasing) {
            leftTarget += STEP_SIZE;
            rightTarget += STEP_SIZE;
            if (leftTarget >= RANDOM_MAX) increasing = false;
        } else {
            leftTarget -= STEP_SIZE;
            rightTarget -= STEP_SIZE;
            if (leftTarget <= RANDOM_MIN) increasing = true;
        }

        leftHandServo.write(180 - leftTarget);
        // unsigned long late = millis();
        // while (millis() - late < Latency); // late start
        rightHandServo.write(rightTarget);
        unsigned long gap = millis();
        while (millis() - gap < GAP_DELAY);  // Smooth movement
    }

    // Return to default position
    leftHandServo.write(180 - DEFAULT_ANGLE);
    // unsigned long late1 = millis();
    // while (millis() - late1 < Latency); // late start
    rightHandServo.write(DEFAULT_ANGLE);
    Serial.println("Returning to default position.");

    // 500ms Rest
    unsigned long restStart = millis();
    while (millis() - restStart < REST_DELAY);
}  

