#ifndef IRSENSOR_H
#define IRSENSOR_H

#include <Arduino.h>
void irSensorInit();  // Missing declaration added

bool isFrontObstacle();
bool isBackObstacle();

#endif
