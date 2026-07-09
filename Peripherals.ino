#include <Arduino.h>
#include "PleadingEyes.h"
#include "CryingEyes.h"
#include "AngryEyes.h"
#include "LovedEyes.h"
#include "FlexSensor.h"

#define VC02_RX 16 // UART1 RX pin for VC-02
#define VC02_TX 17 // UART1 TX pin for VC-02
#define MOTOR_RX 4 // UART2 RX pin for Motor ESP
#define MOTOR_TX 2 // UART2 TX pin for Motor ESP

#define WAKE_UP_CMD 0
#define SAD_CMD 1
#define HAPPY_CMD 2
#define ANGRY_CMD 3
#define LOVED_CMD 4
#define CONFUSED_CMD 5

// If you want to change the timed light-sleep duration, edit this:
#define LIGHT_SLEEP_DURATION_MS 10000  // 10 seconds

HardwareSerial VC02(1);      // UART1 for VC-02
HardwareSerial MOTOR_ESP(2); // UART2 for Motor ESP

RTC_DATA_ATTR unsigned long wakeUpTime = 0;
RTC_DATA_ATTR unsigned long emotionDisplayStartTime = 0;
const unsigned long SLEEP_TIMEOUT = 60000;        // 1 minute
const unsigned long SLEEP_WARNING_TIME = 50000;   // 10 seconds before sleep
const unsigned long EMOTION_DISPLAY_DURATION = 2000; // 2 seconds

bool isAwake = false;
bool displayingEmotion = false;
void (*currentEmotionFunction)() = nullptr;

float flexValue = 0.0;

// Enter light-sleep mode, with auto-wakeup after 10 seconds
void enterSleepMode() {
    Serial.println("Entering Sleep Mode");
    displayingEmotion = false;
    currentEmotionFunction = nullptr;

    // [ADDED] Enable timed wakeup so ESP32 automatically wakes after 10 seconds
    esp_sleep_enable_timer_wakeup(LIGHT_SLEEP_DURATION_MS * 1000ULL);

    // You already have UART wakeup enabled in setup(), but you can also
    // enable it again here if needed. For example:
    // esp_sleep_enable_uart_wakeup(UART_NUM_1);

    esp_light_sleep_start(); // The ESP32 goes to light sleep here.
    
    // When the ESP32 wakes (timer or UART), code resumes from here:
    Serial.println("Woke up from sleep!");
    
    // [ADDED] After waking, set isAwake = true, reset timer, and display eyes
    isAwake = true;
    wakeUpTime = millis();
    displayPleadingEyes();
}

void resetSleepTimer() {
    wakeUpTime = millis();
}

void displayEmotionEyes(void (*displayFunction)()) {
    displayingEmotion = true;
    currentEmotionFunction = displayFunction;
    emotionDisplayStartTime = millis();
    displayFunction();
}

void processVoiceCommand(int command) {
    Serial.print("Processing Command: ");
    Serial.println(command);
    switch (command) {
        case CONFUSED_CMD:
            Serial.println("Received Confused Command");
            MOTOR_ESP.println("Confused");
            resetSleepTimer();
            break;
        case WAKE_UP_CMD:
            Serial.println("Received Wake-Up Command");
            MOTOR_ESP.println("Wake Up");
            displayPleadingEyes();
            wakeUpTime = millis();
            isAwake = true;
            break;
        case HAPPY_CMD:
            Serial.println("Received Happy Command");
            MOTOR_ESP.println("Happy");
            displayEmotionEyes(displayPleadingEyes);
            resetSleepTimer();
            break;
        case ANGRY_CMD:
            Serial.println("Received Angry Command");
            MOTOR_ESP.println("Angry");
            displayEmotionEyes(displayAngryEyes);
            resetSleepTimer();
            break;
        case LOVED_CMD:
            Serial.println("Received Loved Command");
            displayEmotionEyes(displayLovedEyes);
            resetSleepTimer();
            break;
        case SAD_CMD:
            Serial.println("Received Sad Command");
            MOTOR_ESP.println("Sad");
            displayEmotionEyes(displayCryingEyes);
            resetSleepTimer();
            break;
    }
}

void setup() {
    Serial.begin(115200);
    VC02.begin(9600, SERIAL_8N1, VC02_RX, VC02_TX);
    MOTOR_ESP.begin(9600, SERIAL_8N1, MOTOR_RX, MOTOR_TX);
    
    initFlexSensor(A0);
    
    // [ADDED] If you want to enable waking from UART data as well:
    esp_sleep_enable_uart_wakeup(1);
    
    // If you were previously calling esp_sleep_enable_uart_wakeup(1), that's
    // effectively the same as UART_NUM_1. Adjust if needed.
}

void loop() {
    // Read flex sensor
    flexValue = handleFlexSensor();
    
    // Check for commands from VC02
    if (VC02.available()) {
        int receivedVal = VC02.read(); // read incoming byte
        if (receivedVal >= 0 && receivedVal <= 5) {
            Serial.print("Received Command: ");
            Serial.println(receivedVal);
        } else {
            Serial.print("Invalid Data Received: ");
            Serial.println(receivedVal);
            return;
        }
        
        // If we get the wake-up command while not awake, switch to awake mode
        if (!isAwake && receivedVal == WAKE_UP_CMD) {
            Serial.println("Waking up on valid command!");
            isAwake = true;
            wakeUpTime = millis();
            MOTOR_ESP.println("Wake Up");
            displayPleadingEyes();
        }
        // If already awake, process the command
        else if (isAwake) {
            processVoiceCommand(receivedVal);
        }
    }
    
    // If an emotion is being displayed, revert to pleading eyes after 2s
    if (displayingEmotion && (millis() - emotionDisplayStartTime >= EMOTION_DISPLAY_DURATION)) {
        displayPleadingEyes();
        displayingEmotion = false;
        currentEmotionFunction = nullptr;
    }
    
    // If awake, after 50s with no new command, send "Sleep" to motor
    if (isAwake && (millis() - wakeUpTime >= SLEEP_WARNING_TIME)) {
        MOTOR_ESP.println("Sleep");
    }
    
    // If awake, and 60s since last command, enter light sleep
    if (isAwake && (millis() - wakeUpTime >= SLEEP_TIMEOUT)) {
        isAwake = false;
        enterSleepMode(); 
        // Execution resumes after esp_light_sleep_start() in enterSleepMode()
    }
}
