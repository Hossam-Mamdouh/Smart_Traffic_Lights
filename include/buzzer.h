#pragma once

// Configure the buzzer pin as a digital output and ensure it is silent on
// startup
void buzzer_init();

// Start a continuous tone on the buzzer at the frequency defined in config.h
void buzzer_on();

// Stop the buzzer tone
void buzzer_off();
