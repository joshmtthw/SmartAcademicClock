#pragma once
/*
 * alarm.h — DFPlayer Mini (alarm ring tone) + scheduled alarm list.
 *
 * Ported from the reference implementation (1_07clockpart2.1.txt), adapted
 * from ESPAsyncWebServer to this project's synchronous WebServer/jsonLong
 * style. Wiring: ESP32 TX (DFPLAYER_TX_PIN) -> 1k resistor -> DFPlayer RX.
 * DFPlayer's TX is left unconnected (open-loop, commands only).
 */
#include <Arduino.h>
#include <RTClib.h>
#include "config.h"   // ALARM_MAX must be defined before the array below

struct Alarm {
  uint8_t  hour;         // 0..23
  uint8_t  minute;       // 0..59
  uint8_t  days;         // bitmask bit0=Sun..bit6=Sat; 0 = every day
  bool     active;
  uint16_t durationSec;  // how long this alarm rings for, in seconds (0 = use ALARM_RING_MS default)
};

extern Alarm   g_alarms[ALARM_MAX];
extern int     g_alarmCount;
extern bool    g_alarmRinging;
extern uint8_t g_alarmVolume;   // 0..30, current DFPlayer volume

// Call once from setup(), after Serial.begin().
void dfInit();

// Manual control (used by /api/alarm/test and /api/alarm/stop).
// durationSec == 0 falls back to ALARM_RING_MS (10s default).
void startAlarmRing(uint16_t durationSec = 0);
void stopAlarmRing();

// Runtime volume control (used by /api/alarm/volume). Clamps to 0..30 and
// persists to NVS so it survives a reboot.
void setAlarmVolume(uint8_t vol);

// Call once per loop(): fires any alarm matching the current minute, and
// auto-stops a ringing alarm after ALARM_RING_MS without blocking.
void checkAlarms(const DateTime& now);
void ringAlarmTick();

// NVS persistence (same Preferences pattern as storage.cpp's term settings).
void alarmsLoad();
void alarmsSave();
