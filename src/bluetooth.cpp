#include "bluetooth.h" // Own module header
#include "config.h"    // PIN_BLUETOOTH_RX, PIN_BLUETOOTH_TX, BLUETOOTH_BAUD
#include <SoftwareSerial.h> // SoftwareSerial — bundled with the Arduino AVR core

// Module-private SoftwareSerial instance; pin order: RX, TX (from config.h)
static SoftwareSerial _bt(PIN_BLUETOOTH_RX, PIN_BLUETOOTH_TX);

void bluetooth_init() {
  _bt.begin(BLUETOOTH_BAUD); // Start SoftwareSerial at HC-06 factory baud rate
}

bool bluetooth_available() {
  return _bt.available() >
         0; // Return true when at least one byte is in the buffer
}

char bluetooth_read() {
  return (char)
      _bt.read(); // Dequeue and return one character from the receive buffer
}
