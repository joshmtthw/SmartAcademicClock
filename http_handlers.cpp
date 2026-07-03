#include "http_handlers.h"
#include "globals.h"
#include "web_pages.h"
#include "json_utils.h"
#include "storage.h"
#include "fan.h"
#include "academic.h"
#include "alarm.h"
#include "holiday.h"
#include <stdlib.h>   // qsort() — used by handleCalendarImport

static void sendCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
}

static void handleRoot() {
  server.sendHeader("Content-Encoding", "identity");
  server.send_P(200, "text/html", PAGE_HTML);
}

static void handleCSS() {
  server.send_P(200, "text/css", PAGE_CSS);
}

static void handleJS() {
  server.send_P(200, "application/javascript", PAGE_JS);
}

static void handleTelemetry() {
  DateTime now = safeNow();
  uint32_t nowUnix = now.unixtime();
  AcademicStatus as = academicStatus(nowUnix, g_termStart, g_termWeeks);

  String json = "{";
  json += "\"unix_time\":" + String((unsigned long)nowUnix) + ",";
  json += "\"temperature\":" + String(g_temperature, 1) + ",";
  json += "\"humidity\":" + String(g_humidity, 1) + ",";
  json += "\"term_configured\":" + String(as.termConfigured ? "true" : "false") + ",";
  json += "\"is_break\":" + String(as.isBreak ? "true" : "false") + ",";
  json += "\"week\":" + String(as.week) + ",";
  json += "\"term_weeks\":" + String(g_termWeeks) + ",";
  json += "\"fan_on\":" + String(g_fanOn ? "true" : "false") + ",";
  json += "\"fan_manual\":" + String(g_fanManual ? "true" : "false") + ",";
  json += "\"fan_forced\":" + String(g_fanForced ? "true" : "false") + ",";
  json += "\"rtc_available\":" + String(g_rtcAvail ? "true" : "false") + ",";
  json += "\"alarm_ringing\":" + String(g_alarmRinging ? "true" : "false");
  json += "}";

  sendCORS();
  server.send(200, "application/json", json);
}

static void handleSyncTime() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  String body = server.arg("plain");
  long long unixTime = jsonLong(body, "unix_time");
  if (unixTime <= 0) { server.send(400, "application/json", "{\"error\":\"bad unix_time\"}"); return; }

  if (g_rtcAvail) {
    rtc.adjust(DateTime((uint32_t)unixTime));
  } else {
    g_fallbackBase = (uint32_t)unixTime;
  }
  g_timeSynced = true;

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleSetTerm() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  String body = server.arg("plain");
  long long termStart = jsonLong(body, "term_start_unix");
  long long weeks     = jsonLong(body, "weeks");

  if (termStart <= 0) { server.send(400, "application/json", "{\"error\":\"bad term_start_unix\"}"); return; }
  int weeksInt = (weeks == 14) ? 14 : 11;

  g_termStart = (uint32_t)termStart;
  g_termWeeks = weeksInt;
  nvsSaveTermStart(g_termStart);
  nvsSaveTermWeeks(g_termWeeks);

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleSetFan() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  String body = server.arg("plain");
  String mode = jsonStr(body, "mode");

  if (mode == "auto") {
    g_fanManual = false;
  } else if (mode == "on") {
    g_fanManual = true;
    g_fanForced = true;
  } else if (mode == "off") {
    g_fanManual = true;
    g_fanForced = false;
  } else {
    server.send(400, "application/json", "{\"error\":\"bad mode\"}");
    return;
  }
  updateFan();

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleAnnounce() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  String body = server.arg("plain");
  String msg  = jsonStr(body, "message");
  long long durSec = jsonLong(body, "duration_seconds");

  if (msg.length() == 0) { server.send(400, "application/json", "{\"error\":\"empty message\"}"); return; }
  if (durSec < 5) durSec = 5;
  if (durSec > 120) durSec = 120;
  if (msg.length() > 80) msg = msg.substring(0, 80);

  g_announceText  = msg;
  g_announceUntil = millis() + (unsigned long)(durSec * 1000UL);
  g_announceX     = PANEL_RES_X;

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleAlarmList() {
  String json = "{\"count\":" + String(g_alarmCount) + ",\"volume\":" + String(g_alarmVolume) + ",\"alarms\":[";
  for (int i = 0; i < g_alarmCount; i++) {
    if (i) json += ",";
    Alarm &a = g_alarms[i];
    json += "{\"i\":" + String(i) +
            ",\"hour\":" + String(a.hour) +
            ",\"minute\":" + String(a.minute) +
            ",\"days\":" + String(a.days) +
            ",\"duration_sec\":" + String(a.durationSec > 0 ? a.durationSec : (uint16_t)(ALARM_RING_MS / 1000)) +
            ",\"active\":" + String(a.active ? "true" : "false") + "}";
  }
  json += "]}";
  sendCORS();
  server.send(200, "application/json", json);
}

static void handleAlarmAdd() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  if (g_alarmCount >= ALARM_MAX) {
    sendCORS();
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"full\"}");
    return;
  }
  String body = server.arg("plain");
  Alarm a;
  a.hour   = (uint8_t)jsonLong(body, "hour");
  a.minute = (uint8_t)jsonLong(body, "minute");
  long long d = jsonLong(body, "days");
  a.days   = (uint8_t)(d < 0 ? 0 : d);
  a.active = true;   // new alarms start active

  long long dur = jsonLong(body, "duration_sec");
  if (dur <= 0) dur = ALARM_RING_MS / 1000;              // default: 10s
  if (dur > ALARM_RING_MAX_SEC) dur = ALARM_RING_MAX_SEC; // clamp
  a.durationSec = (uint16_t)dur;

  if (a.hour > 23 || a.minute > 59) {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"bad time\"}");
    return;
  }
  g_alarms[g_alarmCount++] = a;
  alarmsSave();

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleAlarmDelete() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  int idx = (int)jsonLong(server.arg("plain"), "i");
  if (idx < 0 || idx >= g_alarmCount) {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"bad index\"}");
    return;
  }
  for (int k = idx; k < g_alarmCount - 1; k++) g_alarms[k] = g_alarms[k + 1];
  g_alarmCount--;
  alarmsSave();

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleAlarmToggle() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  String body = server.arg("plain");
  int idx = (int)jsonLong(body, "i");
  if (idx < 0 || idx >= g_alarmCount) {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"bad index\"}");
    return;
  }
  g_alarms[idx].active = body.indexOf("\"active\":true") >= 0;
  alarmsSave();

  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

// Body is optional: {} rings the default ALARM_RING_MS; {"duration_sec":N} overrides it.
static void handleAlarmTest() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  long long dur = jsonLong(server.arg("plain"), "duration_sec");
  if (dur < 0) dur = 0;
  if (dur > ALARM_RING_MAX_SEC) dur = ALARM_RING_MAX_SEC;
  startAlarmRing((uint16_t)dur);
  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

static void handleAlarmStop() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  stopAlarmRing();
  sendCORS();
  server.send(200, "application/json", "{\"ok\":true}");
}

// Body: {"volume": 0-30}
static void handleAlarmVolume() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  long long v = jsonLong(server.arg("plain"), "volume");
  if (v < 0) v = 0;
  if (v > 30) v = 30;
  setAlarmVolume((uint8_t)v);
  sendCORS();
  server.send(200, "application/json", "{\"ok\":true,\"volume\":" + String(g_alarmVolume) + "}");
}

// Minimal parser for {"replace":true,"events":[{"start":"YYYY-MM-DD","type":0,"title":"..."}]}
// json_utils' jsonStr/jsonLong only look at the FIRST match in a body, so
// each event object is sliced out and parsed individually — this is safe
// because event objects here are always flat (no nested braces).
//
// IMPORTANT: the incoming events[] array is NOT chronologically ordered
// (Google's feed / the Apps Script don't sort it), so naively keeping the
// first HOLIDAY_MAX we see is essentially a random sample of past AND
// future dates. Instead: parse everything into a temp buffer, drop
// anything before today, sort what's left by date, THEN cap at
// HOLIDAY_MAX — so a cap always keeps the soonest upcoming holidays and
// only ever drops the farthest-future ones, never past ones.
#define HOLIDAY_IMPORT_PARSE_MAX 500   // generous headroom above HOLIDAY_MAX for the parse pass

static int holidayDateCompare(const void* a, const void* b) {
  return strcmp(((const Holiday*)a)->date, ((const Holiday*)b)->date);
}

static void handleCalendarImport() {
  if (server.method() != HTTP_POST) { server.send(405, "text/plain", "POST only"); return; }
  String body = server.arg("plain");

  bool replace = body.indexOf("\"replace\":true") >= 0;

  Holiday* tmp = new Holiday[HOLIDAY_IMPORT_PARSE_MAX];
  int tmpCount = 0;

  int arrKey = body.indexOf("\"events\":[");
  if (arrKey >= 0) {
    int arrEnd = body.lastIndexOf(']');
    int pos = arrKey + (int)strlen("\"events\":[");
    while (pos < arrEnd && tmpCount < HOLIDAY_IMPORT_PARSE_MAX) {
      // Give WiFi/RTOS a breather every so often — this loop can run up to
      // HOLIDAY_IMPORT_PARSE_MAX times with several String allocations each;
      // on a big first-time import that can run long enough to trip the
      // ESP32 task watchdog and reboot the board mid-request.
      if ((tmpCount & 0x0F) == 0) yield();
      int objStart = body.indexOf('{', pos);
      if (objStart < 0 || objStart >= arrEnd) break;
      int objEnd = body.indexOf('}', objStart);
      if (objEnd < 0 || objEnd > arrEnd) break;

      String obj   = body.substring(objStart, objEnd + 1);
      String start = jsonStr(obj, "start");
      String title = jsonStr(obj, "title");
      long long ty = jsonLong(obj, "type");

      if (start.length() == 10) {   // "YYYY-MM-DD"
        Holiday &h = tmp[tmpCount];
        strncpy(h.date, start.c_str(), sizeof(h.date) - 1);
        h.date[sizeof(h.date) - 1] = 0;
        h.type = (uint8_t)(ty < 0 ? 0 : ty);
        strncpy(h.title, title.c_str(), sizeof(h.title) - 1);
        h.title[sizeof(h.title) - 1] = 0;
        tmpCount++;
      }
      pos = objEnd + 1;
    }
  }

  // Drop anything before today (YYYY-MM-DD strings compare correctly with
  // plain strcmp), then sort what's left so the soonest date comes first.
  char todayStr[11];
  DateTime today = localNow();
  snprintf(todayStr, sizeof(todayStr), "%04d-%02d-%02d", today.year(), today.month(), today.day());

  int futureCount = 0;
  for (int i = 0; i < tmpCount; i++) {
    if (strcmp(tmp[i].date, todayStr) >= 0) {
      tmp[futureCount++] = tmp[i];
    }
  }
  qsort(tmp, futureCount, sizeof(Holiday), holidayDateCompare);

  if (replace) g_holidayCount = 0;

  int cap = HOLIDAY_MAX - g_holidayCount;
  if (cap < 0) cap = 0;
  int imported = futureCount < cap ? futureCount : cap;
  for (int i = 0; i < imported; i++) {
    g_holidays[g_holidayCount++] = tmp[i];
  }
  bool truncated = futureCount > imported;

  delete[] tmp;
  holidaysSave();

  sendCORS();
  server.send(200, "application/json",
              "{\"ok\":true,\"imported\":" + String(imported) +
              ",\"total\":" + String(g_holidayCount) +
              ",\"truncated\":" + String(truncated ? "true" : "false") + "}");
}

static void handleCalendarList() {
  String json = "{\"count\":" + String(g_holidayCount) + ",\"holidays\":[";
  for (int i = 0; i < g_holidayCount; i++) {
    if (i) json += ",";
    Holiday &h = g_holidays[i];
    json += "{\"date\":\"" + String(h.date) + "\",\"type\":" + String(h.type) +
            ",\"title\":\"" + String(h.title) + "\"}";
  }
  json += "]}";
  sendCORS();
  server.send(200, "application/json", json);
}

static void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

void registerRoutes() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/style.css", HTTP_GET, handleCSS);
  server.on("/script.js", HTTP_GET, handleJS);
  server.on("/telemetry", HTTP_GET, handleTelemetry);
  server.on("/sync_time", HTTP_POST, handleSyncTime);
  server.on("/set_term", HTTP_POST, handleSetTerm);
  server.on("/set_fan", HTTP_POST, handleSetFan);
  server.on("/announce", HTTP_POST, handleAnnounce);
  server.on("/api/alarm/list", HTTP_GET, handleAlarmList);
  server.on("/api/alarm/add", HTTP_POST, handleAlarmAdd);
  server.on("/api/alarm/delete", HTTP_POST, handleAlarmDelete);
  server.on("/api/alarm/toggle", HTTP_POST, handleAlarmToggle);
  server.on("/api/alarm/test", HTTP_POST, handleAlarmTest);
  server.on("/api/alarm/stop", HTTP_POST, handleAlarmStop);
  server.on("/api/alarm/volume", HTTP_POST, handleAlarmVolume);
  server.on("/api/calendar/import", HTTP_POST, handleCalendarImport);
  server.on("/api/calendar/list", HTTP_GET, handleCalendarList);
  server.onNotFound(handleNotFound);
}
