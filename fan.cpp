#include "fan.h"
#include "globals.h"

// Ported 1:1 from the working reference sketch (2_07clockpart2.txt),
// applyFan()/loop() fan block. Their fan spins on the same GPIO2 +
// ledcAttach()/ledcWrite() pin-based PWM API, so the logic here now
// matches theirs exactly rather than the "re-apply every cycle" guess
// that was here before (that comment described behavior the reference
// doesn't actually have — it also gates on state change, same as this).
void applyFanOutput(bool on) {
  g_fanOn = on;
  ledcWrite(FAN_PIN, on ? FAN_PWM_DUTY : 0);
}

void updateFan() {
  bool target;
  if (g_fanManual) {
    target = g_fanForced;
  } else {
    target = g_fanOn;
    if      (!g_fanOn && g_temperature >= FAN_ON_TEMP)  target = true;
    else if ( g_fanOn && g_temperature <  FAN_OFF_TEMP) target = false;
  }

  if (target != g_fanOn) {
    applyFanOutput(target);
    Serial.printf("[FAN] %s — %.1f°C (PWM duty %d)\n",
                  target ? "ON" : "OFF", g_temperature, target ? FAN_PWM_DUTY : 0);
  }
}
