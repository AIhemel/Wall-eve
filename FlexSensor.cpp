#include "FlexSensor.h"
#include <Arduino.h>

static int flexSensorPin;           // Static variable to store the pin number
static unsigned long lastSampleTime = 0; // To track the last sampling time
const int sampleInterval = 1000 / 100;   // 100 Hz sampling rate

// Initialize the flex sensor
void initFlexSensor(int pin) {
    flexSensorPin = pin;
    pinMode(flexSensorPin, INPUT);
    analogReadResolution(12);      // Set ADC resolution to 12 bits
    analogSetAttenuation(ADC_11db); // Adjust ADC range (0-3.3V)
}

// Handle the flex sensor logic and return the voltage
float handleFlexSensor() {
    unsigned long currentTime = millis();

    // Check if it's time to sample
    if (currentTime - lastSampleTime >= sampleInterval) {
        lastSampleTime = currentTime;

        // Read the analog value and convert to voltage
        int sensorValue = analogRead(flexSensorPin);
        float voltage = sensorValue * 3.3 / 4095.0;
        return voltage;
    }

    return -1.0; // Return an invalid value if the interval hasn't passed
}

// Optional: Get the raw ADC value (for debugging or additional use)
int getFlexSensorRawValue() {
    return analogRead(flexSensorPin);
}
