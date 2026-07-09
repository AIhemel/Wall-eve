#include <Arduino.h>
#include "PleadingEyes.h"
#include "CryingEyes.h"
#include "AngryEyes.h"
#include "LovedEyes.h"
#include "FlexSensor.h"
#include "ServoModular.h"


// Pins for VC-02
const int rxPin = 3;   // ESP32 RX <- VC-02 TX
const int txPin = 2;   // ESP32 TX -> VC-02 RX (if needed)

// Pins for the motor ESP
const int motorRxPin = 16;  
const int motorTxPin = 17;  

// Create two HardwareSerial objects for the extra UARTs
HardwareSerial vcSerial(1);    // For VC-02
HardwareSerial motorSerial(2); // For the other ESP32

//-----------------------------------------------------
// Process the command from VC-02
//-----------------------------------------------------
void handleCommand(int cmd) {
  switch (cmd) {
    case 0: // Wake up?
      // We don't do any "sleep" logic, so just do your normal "wake up" routine
      Serial.println("Received '0' => Wake Up command.");
      motorSerial.println(4);
      displayPleadingEyes();
              wakeUp();

      break;

    case 1: // Sad
      Serial.println("Received '1' => Sad => Crying Eyes");
      motorSerial.println(1);
      displayCryingEyes();
              sad();

      displayPleadingEyes();
      break;

    case 2: // Happy => user wants "pleading eyes" for "2"
      Serial.println("Received '2' => Happy => Pleading Eyes");
      motorSerial.println(2);
      displayPleadingEyes();
              happy();

      break;

    case 3: // Angry
      Serial.println("Received '3' => Angry");
      motorSerial.println(3);
      displayAngryEyes();
              angry();

      displayPleadingEyes();
      break;

    case 4: // Loved
      Serial.println("Received '4' => Loved");
      // If you want to tell motor: motorSerial.println("Loved");
      displayLovedEyes();
              happy();

      displayPleadingEyes();
      break;
   



    default:
      // Data out of 0..4 range
      Serial.print("Ignoring invalid command (not in [0..4]): ");
      Serial.println(cmd);
      break;
  }
}

//-----------------------------------------------------
void setup() {
  // Setup the debug serial monitor
  Serial.begin(115200);
  while (!Serial) { /* Wait for USB Serial to open */ }

  // Setup the VC-02's serial
  // If your VC-02 is actually 9600, use that. 
  // If it's 115200, keep it at 115200.
  vcSerial.begin(115200, SERIAL_8N1, rxPin, txPin);

  // Setup the motor ESP's serial
  motorSerial.begin(115200, SERIAL_8N1, motorRxPin, motorTxPin);
  u8g2.begin();
  u8g1.begin();
  u8g3.begin();
  u8g4.begin();
        initServos();


  // Show pleading eyes on the OLED by default
  displayPleadingEyes();

  initFlexSensor(35);

  Serial.println("Setup done. No sleep logic. Listening for VC-02 commands...");
}

void loop() {
  // 1) Check if new data is available from VC-02
  if (vcSerial.available() > 0) {
    int incoming = vcSerial.read();
    Serial.print("VC-02 data: ");
    Serial.println(incoming);

    // We only interpret commands 0..4
    if (incoming >= 0 && incoming <= 4) {
      handleCommand(incoming);
    } else {
      Serial.println("Ignoring invalid command (not in [0..4]).");
    }
  }
  float flexVoltage = handleFlexSensor();
  
  if (flexVoltage > 0 && flexVoltage < 1){ 
          displayLovedEyes();
                  wakeUp();
                        displayPleadingEyes();



  motorSerial.println(5);
  }

  // No sleep logic
  // Just keep running
}