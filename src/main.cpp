// #define DEBUG 0

// #include <Arduino.h>
// #include "HX711.h" // Include the HX711 library



// // Define the pins for the HX711 module
// #define LOADCELL_DOUT_PIN 25 // DT pin connected to Arduino Digital Pin 2
// #define LOADCELL_SCK_PIN 26  // SCK pin connected to Arduino Digital Pin 3

// HX711 scale; // Create an instance of the HX711 class

// float calibration_factor = -7050; // This value needs to be calibrated for your specific load cell and setup

// void setup() {
//   Serial.begin(9600); // Start serial communication at 9600 baud rate
//   Serial.println("HX711 calibration sketch");
//   Serial.println("Remove all weight from scale");
//   Serial.println("After readings begin, place known weight on scale");
//   Serial.println("Press '+' or 'a' to increase calibration factor");
//   Serial.println("Press '-' or 'z' to decrease calibration factor");

//   scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN); // Initialize the HX711
//   scale.set_scale(); // Set the scale to 1 (raw readings)
//   scale.tare(); // Reset the scale to 0 (zero out the initial load)

//   long zero_factor = scale.read_average(); // Get a baseline reading for tare
//   Serial.print("Zero factor: ");
//   Serial.println(zero_factor);
// }

// void loop() {
//   scale.set_scale(calibration_factor); // Apply the calibration factor
  
//   Serial.print("Reading: ");
//   Serial.print(scale.get_units(), 1); // Get the weight in units (e.g., lbs or kg)
//   Serial.print(" kg"); // Change "lbs" to "kg" and adjust calibration factor if using SI units
//   Serial.print(" calibration_factor: ");
//   Serial.print(calibration_factor);
//   Serial.println();

//   // Adjust calibration factor via serial input
//   if (Serial.available()) {
//     char temp = Serial.read();
//     if (temp == '+' || temp == 'a')
//       calibration_factor += 10;
//     else if (temp == '-' || temp == 'z')
//       calibration_factor -= 10;
//   }
// }


  #include "HX711.h"

  // HX711 circuit wiring
  const int LOADCELL_DOUT_PIN = 25;
  const int LOADCELL_SCK_PIN = 26;

  HX711 scale;

  void setup() {
    Serial.begin(115200);
    scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
    scale.set_scale(); // Set the scale to 1
    scale.tare(); // Reset the scale to 0
  }

  void loop() {
    if (scale.is_ready()) {
      // long reading = scale.read(); // <-- This is the RAW, uncorrected value
      
      float value = scale.get_value(); // <-- Use this for the offset-corrected value (in arbitrary units)
      // OR, if you calibrate later:
      // float units = scale.get_units(5); // <-- Use this to get a value in grams/kg/lbs after calibration
      
      Serial.print("HX711 value (corrected): ");
      Serial.println(value);
    } else {
      Serial.println("HX711 not found.");
    }
  
    delay(500);
  }


  // #include <Arduino.h>
  // #define TX_PIN 17

  // char device_ID = 'G';
  // void sendPulse() {
  //   digitalWrite(TX_PIN, HIGH);
  //   delay(20); // Pulse width
  //   digitalWrite(TX_PIN, LOW);
  // }

  // void setup() {
  //   Serial.begin(115200);
  //   pinMode(TX_PIN, OUTPUT);
  // }

  // void loop() {
  //   sendPulse();
  //   delay(1000); // Send pulse every second
    
  // }