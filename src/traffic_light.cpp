#include "traffic_light.h" // Own module header
#include "config.h"        // PIN_RED_LED, PIN_YELLOW_LED, PIN_GREEN_LED
#include <Arduino.h>       // pinMode(), digitalWrite()

void trafficLight_init() {
  pinMode(PIN_RED_LED, OUTPUT);    // Configure red    LED pin as output
  pinMode(PIN_YELLOW_LED, OUTPUT); // Configure yellow LED pin as output
  pinMode(PIN_GREEN_LED, OUTPUT);  // Configure green  LED pin as output
  trafficLight_allOff();           // Ensure all LEDs are off at startup
}

void trafficLight_setRed() {
  digitalWrite(PIN_RED_LED, HIGH);   // Turn red    LED on
  digitalWrite(PIN_YELLOW_LED, LOW); // Turn yellow LED off
  digitalWrite(PIN_GREEN_LED, LOW);  // Turn green  LED off
}

void trafficLight_setYellow() {
  digitalWrite(PIN_YELLOW_LED, HIGH); // Turn yellow LED on
  digitalWrite(PIN_RED_LED, LOW);     // Turn red    LED off
  digitalWrite(PIN_GREEN_LED, LOW);   // Turn green  LED off
}

void trafficLight_setGreen() {
  digitalWrite(PIN_GREEN_LED, HIGH); // Turn green  LED on
  digitalWrite(PIN_RED_LED, LOW);    // Turn red    LED off
  digitalWrite(PIN_YELLOW_LED, LOW); // Turn yellow LED off
}

void trafficLight_allOff() {
  digitalWrite(PIN_RED_LED, LOW);    // Turn red    LED off
  digitalWrite(PIN_YELLOW_LED, LOW); // Turn yellow LED off
  digitalWrite(PIN_GREEN_LED, LOW);  // Turn green  LED off
}
