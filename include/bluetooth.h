#pragma once

// Begin SoftwareSerial communication with the HC-06 module at the configured
// baud rate
void bluetooth_init();

// Return true if at least one byte is waiting in the SoftwareSerial receive
// buffer
bool bluetooth_available();

// Read and return one character from the SoftwareSerial receive buffer
char bluetooth_read();
