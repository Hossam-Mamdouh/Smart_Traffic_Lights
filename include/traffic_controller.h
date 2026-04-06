#pragma once

// Initialise all hardware modules used by the traffic controller
void trafficController_init();

// Execute one control iteration: read Bluetooth, evaluate mode, drive outputs
void trafficController_update();
