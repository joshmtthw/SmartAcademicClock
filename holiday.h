#pragma once
/*
 * holiday.h — imported holiday calendar (see /api/calendar/import).
 *
 * Populated by the Google Apps Script middleman (CALENDAR_MIDDLEMAN.gs) via
 * the web dashboard's "Push" step, over the Soft-AP — the ESP32 itself never
 * fetches the internet. Dates are stored as "YYYY-MM-DD" strings and matched
 * against the clock's LOCAL wall-clock date (see globals.cpp's localNow()).
 */
#include <Arduino.h>
#include "config.h"   // HOLIDAY_MAX / HOLIDAY_TITLE_MAX must be defined before the struct below

struct Holiday {
  char    date[11];                    // "YYYY-MM-DD" + NUL
  uint8_t type;                        // opaque passthrough from the import payload
  char    title[HOLIDAY_TITLE_MAX];    // e.g. "Ninoy Aquino Day"
};

extern Holiday g_holidays[HOLIDAY_MAX];
extern int     g_holidayCount;

// Returns a pointer to the holiday matching y-m-d, or nullptr.
const Holiday* findHolidayForDate(int year, int month, int day);

// NVS persistence (same Preferences pattern as alarm.cpp).
void holidaysLoad();
void holidaysSave();
