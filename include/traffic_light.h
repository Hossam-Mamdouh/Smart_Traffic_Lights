#pragma once

// Initialise all three traffic-light LED pins as outputs and switch them all
// off
void trafficLight_init();

// Activate red LED; turn off yellow and green
void trafficLight_setRed();

// Activate yellow LED; turn off red and green
void trafficLight_setYellow();

// Activate green LED; turn off red and yellow
void trafficLight_setGreen();

// Switch off all three LEDs simultaneously
void trafficLight_allOff();
