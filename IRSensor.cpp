#include "IRSensor.h"

#define IR_FRONT 33
#define IR_BACK 15

void irSensorInit() {
    pinMode(IR_FRONT, INPUT);
    pinMode(IR_BACK, INPUT);
}

bool isFrontObstacle() {
    return digitalRead(IR_FRONT) == HIGH;  // Adjust if using analog sensors
}

bool isBackObstacle() {
    return digitalRead(IR_BACK) == HIGH;  // Adjust if using analog sensors
}
