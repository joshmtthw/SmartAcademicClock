#include "globals.h"

// ─────────────────────────────────────────────
//  OBJECTS
// ─────────────────────────────────────────────
WebServer   server(80);
Preferences preferences;
RTC_DS3231  rtc;
MatrixPanel_I2S_DMA *dma_display = nullptr;
DHT dht(DHT_PIN, DHT_TYPE);

// ─────────────────────────────────────────────
//  GLOBAL STATE
// ─────────────────────────────────────────────
float    g_temperature  = 0.0f;
float    g_humidity     = 0.0f;
uint32_t g_termStart    = 0;
int      g_termWeeks    = 11;

bool     g_rtcAvail     = false;
bool     g_timeSynced   = false;
uint32_t g_fallbackBase = 1735689600UL; // Jan 1 2025 00:00 UTC placeholder

bool     g_fanOn        = false;
bool     g_fanManual    = false;
bool     g_fanForced    = false;
uint8_t g_dfVolume = ALARM_VOLUME;

String        g_announceText  = "";
unsigned long g_announceUntil = 0;
int           g_announceX     = 64;

unsigned long g_lastDhtRead    = 0;
unsigned long g_lastMatrixDraw = 0;

// ─────────────────────────────────────────────
//  SAFE DATETIME  (RTC or millis-based fallback)
// ─────────────────────────────────────────────
DateTime safeNow() {
  if (g_rtcAvail) return rtc.now();
  return DateTime(g_fallbackBase + (millis() / 1000UL));
}

DateTime localNow() {
  return DateTime(safeNow().unixtime() + LOCAL_TZ_OFFSET_SEC);
}
