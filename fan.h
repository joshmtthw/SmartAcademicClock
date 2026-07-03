#pragma once
/*
 * fan.h — IRLZ44N MOSFET / brushless fan control via LEDC PWM.
 *
 * FAN FIX: the brushless 5V fan needs a PWM gate signal to spin up
 * reliably — a straight digitalWrite() HIGH/LOW often stalls it.
 * FAN_PIN is attached with ledcAttach() (ESP32 Arduino core 3.x API)
 * at 25 kHz / 8-bit in setup(), then driven here with ledcWrite().
 */

void applyFanOutput(bool on);
void updateFan();
