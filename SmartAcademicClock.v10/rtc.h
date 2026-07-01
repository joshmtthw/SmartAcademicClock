#ifndef RTC_H
#define RTC_H

#include <Arduino.h>
#include <RTClib.h>

// Initialize the DS3231 RTC
void initRTC();

// Get the current time safely (handles RTC vs fallback)
DateTime safeNow();

// Check if the RTC is physically responding
bool checkRTC();

#endif