#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <RTClib.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <DHT.h>

// ─────────────────────────────────────────────
//  HARDWARE PINS & CONFIGURATION CONSTANTS
// ─────────────────────────────────────────────
#define DHT_PIN   32
#define DHT_TYPE  DHT22
#define FAN_PIN   2

// Fan hysteresis thresholds
#define FAN_ON_TEMP   30.0f
#define FAN_OFF_TEMP  29.0f

// Fan PWM (LEDC) Configurations
#define FAN_PWM_FREQ  25000     // 25 kHz keeps MOSFET switching clean
#define FAN_PWM_RES   8         // 8-bit duty cycle (0-255)
#define FAN_PWM_DUTY  255       // full-speed duty when "on"

// HUB75 Matrix dimensions
#define PANEL_RES_X  64
#define PANEL_RES_Y  32
#define PANEL_CHAIN   1

// NVS Keys Configuration Namespaces
extern const char* NVS_NS;
extern const char* NVS_TERMKEY;
extern const char* NVS_WEEKKEY;

// ─────────────────────────────────────────────
//  EXTERN HARDWARE OBJECTS
// ─────────────────────────────────────────────
extern Preferences preferences;
extern RTC_DS3231  rtc;
extern MatrixPanel_I2S_DMA *dma_display;
extern DHT dht;

// ─────────────────────────────────────────────
//  EXTERN GLOBAL STATE VARIABLES
// ─────────────────────────────────────────────
extern float    g_temperature;
extern float    g_humidity;
extern uint32_t g_termStart;    // NVS-persisted unix timestamp
extern int      g_termWeeks;    // 11 (Quarterm) or 14 (Trimester)

extern bool     g_rtcAvail;
extern bool     g_timeSynced;
extern uint32_t g_fallbackBase; // Millis fallback placeholder

extern bool     g_fanOn;
extern bool     g_fanManual;
extern bool     g_fanForced;

// Announcement text and scrolling properties
extern String        g_announceText;
extern unsigned long g_announceUntil;
extern int           g_announceX;

#endif