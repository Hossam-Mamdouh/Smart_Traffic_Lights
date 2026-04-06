#include "traffic_controller.h" // Own module header
#include "bluetooth.h"          // HC-06 command reception
#include "buzzer.h"             // Audible alert
#include "config.h"             // CMD_* constants, timing constants
#include "ir_sensor.h"          // Car detection
#include "traffic_light.h"      // LED control
#include <Arduino.h>            // Serial, delay()


// ── Module-private state ───────────────────────────────────────────
static bool _autoMode = true;  // true = automatic (IR-driven), false = manual
static char _order = CMD_AUTO; // Most recent command received over Bluetooth

void trafficController_init() {
  trafficLight_init(); // Set up LED output pins, all off
  irSensor_init();     // Set up IR sensor input pin
  buzzer_init();       // Set up buzzer output pin, silent
  bluetooth_init();    // Start SoftwareSerial for HC-06
}

void trafficController_update() {
  // ── 1. Read any pending Bluetooth command ─────────────────────
  if (bluetooth_available()) {
    _order = bluetooth_read();  // Consume one character from the buffer
    Serial.print("Order is: "); // Echo received command to serial monitor
    Serial.println(_order);
    _autoMode = (_order == CMD_AUTO); // 'A' → auto; anything else → manual
  }

  Serial.print("Mode is: ");
  Serial.println(
      _autoMode ? 0 : 1); // 0 for auto, 1 for manual (matches legacy output)

  // ── 2. Auto mode — IR sensor drives the light sequence ────────
  if (_autoMode) {
    if (irSensor_isCarDetected()) {
      Serial.println(
          "IR is ON!");         // Car detected — run green→yellow→red sequence
      trafficLight_setGreen();  // Green phase: allow traffic through
      buzzer_off();             // Buzzer silent during green
      delay(GREEN_DURATION_MS); // Hold green for 7 s

      trafficLight_setYellow();  // Yellow phase: warn drivers to slow down
      buzzer_off();              // Buzzer silent during yellow
      delay(YELLOW_DURATION_MS); // Hold yellow for 3 s

      trafficLight_setRed(); // Red phase: stop traffic
      buzzer_on();           // Activate buzzer during red

    } else {
      Serial.println("IR is OFF!"); // No car — keep red with buzzer
      trafficLight_setRed();        // Red light active
      buzzer_on();                  // Buzzer active (no car present)
    }

    // ── 3. Manual mode — Bluetooth command drives the lights ──────
  } else {
    if (_order == CMD_RED) {
      trafficLight_setRed(); // Manual red: stop signal
      buzzer_on();           // Buzzer on during manual red
    } else if (_order == CMD_GREEN) {
      trafficLight_setGreen(); // Manual green: go signal
      buzzer_off();            // Buzzer off during manual green
    } else if (_order == CMD_YELLOW) {
      trafficLight_setYellow(); // Manual yellow: caution signal
      buzzer_off();             // Buzzer off during manual yellow
    }
  }

  delay(
      LOOP_DELAY_MS); // Pace the loop at ~2 Hz to avoid flooding serial output
}
