#pragma once
/*
 * json_utils.h — minimal JSON field extraction (no ArduinoJson dependency).
 * Only handles the flat, single-level bodies this device sends/receives.
 */
#include <Arduino.h>

// Extract a signed 64-bit integer from a JSON body (bare number value).
long long jsonLong(const String& body, const char* key);

// Extract a string value (content between the first pair of quotes after key).
String jsonStr(const String& body, const char* key);
