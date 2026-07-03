#pragma once
/*
 * storage.h — NVS (ESP32 Preferences) persistence for the academic term.
 */
#include <Arduino.h>

uint32_t nvsLoadTermStart();
bool     nvsSaveTermStart(uint32_t ts);

int  nvsLoadTermWeeks();
bool nvsSaveTermWeeks(int weeks);
