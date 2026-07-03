#pragma once
/*
 * globals.h — shared hardware objects and mutable state.
 * Declared extern here, defined once in globals.cpp.
 */

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <RTClib.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <DHT.h>
#include "config.h"

// ─────────────────────────────────────────────
//  OBJECTS
// ─────────────────────────────────────────────
extern WebServer   server;
extern Preferences preferences;
extern RTC_DS3231  rtc;
extern MatrixPanel_I2S_DMA *dma_display;
extern DHT dht;

// ─────────────────────────────────────────────
//  GLOBAL STATE
// ─────────────────────────────────────────────
extern float    g_temperature;
extern float    g_humidity;
extern uint32_t g_termStart;         // unix timestamp of Week 1 day 1 (NVS-persisted)
extern int      g_termWeeks;         // 11 (Quarterm) or 14 (Trimester), NVS-persisted

extern bool     g_rtcAvail;
extern bool     g_timeSynced;
extern uint32_t g_fallbackBase;      // Jan 1 2025 00:00 UTC placeholder

extern bool     g_fanOn;
extern bool     g_fanManual;
extern bool     g_fanForced;
extern uint8_t g_dfVolume;

// Announcement / scrolling marquee
extern String        g_announceText;
extern unsigned long g_announceUntil;
extern int            g_announceX;

// Loop timing bookkeeping
extern unsigned long g_lastDhtRead;
extern unsigned long g_lastMatrixDraw;

// ─────────────────────────────────────────────
//  SAFE DATETIME  (RTC or millis-based fallback)
// ─────────────────────────────────────────────
DateTime safeNow();

// safeNow() shifted by LOCAL_TZ_OFFSET_SEC — use this anywhere you need the
// wall-clock H:M:S / Y-M-D to display to a human (matrix, marquee, etc).
// safeNow() itself must stay true UTC because that's the contract of
// /telemetry's unix_time (the browser JS re-derives local time from it).
DateTime localNow();
