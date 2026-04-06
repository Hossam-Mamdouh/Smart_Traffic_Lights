#pragma once

// ── Pin Assignments ────────────────────────────────────────────────
#define PIN_BLUETOOTH_RX                                                       \
  2 // HC-06 TX  → Arduino D2 (through 2 kΩ voltage-divider resistor)
#define PIN_BLUETOOTH_TX                                                       \
  3                     // Arduino D3 → HC-06 RX  (through 1 kΩ series resistor)
#define PIN_IR_SENSOR 4 // IR sensor OUT → D4 (LOW = car detected)
#define PIN_RED_LED 5   // Red    traffic LED → D5
#define PIN_YELLOW_LED 6 // Yellow traffic LED → D6
#define PIN_GREEN_LED 7  // Green  traffic LED → D7
#define PIN_BUZZER 8     // Buzzer positive lead → D8

// ── Timing Constants ───────────────────────────────────────────────
#define GREEN_DURATION_MS                                                      \
  7000 // Green  phase duration when a car is detected (ms)
#define YELLOW_DURATION_MS                                                     \
  3000                    // Yellow phase duration during transition       (ms)
#define LOOP_DELAY_MS 500 // Pause at the end of each main-loop iteration  (ms)

// ── Communication Baud Rates ───────────────────────────────────────
#define BLUETOOTH_BAUD 9600 // HC-06 default factory baud rate
#define SERIAL_BAUD 9600    // USB serial monitor baud rate

// ── Bluetooth Command Characters ──────────────────────────────────
#define CMD_AUTO 'A'   // Switch controller to automatic (IR-driven) mode
#define CMD_RED 'R'    // Manual override: activate red   light
#define CMD_GREEN 'G'  // Manual override: activate green light
#define CMD_YELLOW 'Y' // Manual override: activate yellow light

// ── Buzzer ─────────────────────────────────────────────────────────
#define BUZZER_FREQ_HZ 1000 // Tone frequency for the active buzzer (Hz)
