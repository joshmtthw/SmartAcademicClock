#include "fan.h"
#include "globals.h" // Contains FAN_PIN, FAN_PWM_DUTY, etc.

void initFan() {
  // Use the ESP32 LEDC PWM API (Core 3.x)
  ledcAttach(FAN_PIN, FAN_PWM_FREQ, FAN_PWM_RES);
  applyFanOutput(false); // Start with fan off
}

void applyFanOutput(bool on) {
  ledcWrite(FAN_PIN, on ? FAN_PWM_DUTY : 0);
}

void updateFan() {
  bool target;
  
  // Logic from CODE_AJ.v2.txt
  if (g_fanManual) {
    target = g_fanForced;
  } else {
    // Automatic hysteresis logic
    if (!g_fanOn && g_temperature >= FAN_ON_TEMP)  target = true;
    else if (g_fanOn && g_temperature < FAN_OFF_TEMP) target = false;
    else                                              target = g_fanOn;
  }
  
  // Only update hardware if the state actually changes
  if (target != g_fanOn) {
    g_fanOn = target;
    applyFanOutput(g_fanOn);
    Serial.printf("[FAN] %s — %.1f°C (PWM duty %d)\n",
                  g_fanOn ? "ON" : "OFF", g_temperature, g_fanOn ? FAN_PWM_DUTY : 0);
  }
}