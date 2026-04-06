#include <Arduino.h>            // Arduino core (setup / loop entry points)
#include "config.h"             // Pin definitions and constants
#include "traffic_controller.h" // High-level controller: init + update

void setup() {
  Serial.begin(SERIAL_BAUD);     // Open serial monitor for debug output
  Serial.println("\nWelcome!");  // Startup banner (matches legacy sketch output)
  trafficController_init();      // Initialise all hardware modules
}

void loop() {
  trafficController_update();  // Process one control iteration (Bluetooth + mode logic)
}
