#ifndef FLEX_SENSOR_H
#define FLEX_SENSOR_H

void initFlexSensor(int pin);      // Initialize the flex sensor
float handleFlexSensor();          // Read and return the flex sensor voltage
int getFlexSensorRawValue();       // Get the raw ADC value (optional)

#endif // FLEX_SENSOR_H
