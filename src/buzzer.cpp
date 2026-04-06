#include "buzzer.h"  // Own module header
#include "config.h"  // PIN_BUZZER, BUZZER_FREQ_HZ
#include <Arduino.h> // pinMode(), tone(), noTone()

void buzzer_init() {
  pinMode(PIN_BUZZER, OUTPUT); // Configure buzzer pin as digital output
  buzzer_off();                // Ensure buzzer is silent at startup
}

void buzzer_on() {
  tone(PIN_BUZZER, BUZZER_FREQ_HZ); // Generate tone at the configured frequency
}

void buzzer_off() {
  noTone(PIN_BUZZER); // Stop any active tone on the buzzer pin
}
