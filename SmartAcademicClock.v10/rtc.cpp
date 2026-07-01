#include "rtc.h"
#include "globals.h" // Needed for rtc object and g_rtcAvail

void initRTC() {
  Wire.begin();
  if (rtc.begin()) {
    g_rtcAvail = true;
    Serial.println("[RTC] DS3231 detected.");
    if (rtc.lostPower()) {
      Serial.println("[RTC] Power lost, time needs syncing.");
    }
  } else {
    g_rtcAvail = false;
    Serial.println("[RTC] DS3231 not found. Using millis() fallback.");
  }
}

DateTime safeNow() {
  if (g_rtcAvail) {
    return rtc.now();
  }
  // Fallback to internal timer if RTC is missing
  return DateTime(g_fallbackBase + (millis() / 1000UL));
}