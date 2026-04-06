#pragma once

// Configure the IR sensor pin as a digital input
void irSensor_init();

// Return true when the sensor output is LOW (obstacle / car is present in front
// of sensor)
bool irSensor_isCarDetected();
