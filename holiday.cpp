#include "holiday.h"
#include "globals.h"
#include "config.h"
#include <Preferences.h>

Holiday g_holidays[HOLIDAY_MAX];
int     g_holidayCount = 0;

static const char* NVS_HOLIDAYNS = "holidays";   // separate namespace, blob key "list"

const Holiday* findHolidayForDate(int year, int month, int day) {
  char key[11];
  snprintf(key, sizeof(key), "%04d-%02d-%02d", year, month, day);
  for (int i = 0; i < g_holidayCount; i++) {
    if (strncmp(g_holidays[i].date, key, 10) == 0) return &g_holidays[i];
  }
  return nullptr;
}

void holidaysSave() {
  preferences.begin(NVS_HOLIDAYNS, false);
  preferences.putBytes("list", g_holidays, sizeof(Holiday) * HOLIDAY_MAX);
  preferences.putInt("count", g_holidayCount);
  preferences.end();
}

void holidaysLoad() {
  preferences.begin(NVS_HOLIDAYNS, true);
  size_t got = preferences.getBytes("list", g_holidays, sizeof(Holiday) * HOLIDAY_MAX);
  g_holidayCount = preferences.getInt("count", 0);
  preferences.end();
  if (got != sizeof(Holiday) * HOLIDAY_MAX || g_holidayCount < 0 || g_holidayCount > HOLIDAY_MAX) {
    g_holidayCount = 0;   // nothing saved yet / corrupt — start empty
  }
  Serial.printf("[HOLIDAY] loaded %d\n", g_holidayCount);
}
