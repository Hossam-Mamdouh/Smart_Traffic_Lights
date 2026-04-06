#include "ir_sensor.h" // Own module header
#include "config.h"    // PIN_IR_SENSOR
#include <Arduino.h>   // pinMode(), digitalRead()

void irSensor_init() {
  pinMode(PIN_IR_SENSOR,
          INPUT); // Configure IR sensor output pin as digital input
}

bool irSensor_isCarDetected() {
  // Sensor pulls its OUT pin LOW when an obstacle (car) is detected in front of
  // it
  return digitalRead(PIN_IR_SENSOR) == LOW;
}
