#ifndef FAN_H
#define FAN_H

#include <Arduino.h>

// Initialize the PWM hardware for the MOSFET gate
void initFan();

// Update fan state based on temperature or manual override
void updateFan();

// Force the fan output state
void applyFanOutput(bool on);

#endif