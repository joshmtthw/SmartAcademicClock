#pragma once
/*
 * web_pages.h — the served index.html / style.css / script.js content,
 * stored in flash (PROGMEM). Defined once in web_pages.cpp.
 */
#include <Arduino.h>

extern const char PAGE_HTML[] PROGMEM;
extern const char PAGE_CSS[]  PROGMEM;
extern const char PAGE_JS[]   PROGMEM;
