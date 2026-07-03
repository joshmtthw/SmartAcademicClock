/*
 * SMART ACADEMIC CLOCK — ESP32 NodeMCU-32S  (v4)
 * Soft-AP web dashboard + optional one-time NTP sync at boot
 *
 * GUI: index.html / style.css / script.js  (served from PROGMEM, see web_pages.cpp)
 * 5-Tab layout: Clock | Semester | Function | Alarm | Settings
 *
 * API endpoints consumed by script.js (see http_handlers.cpp):
 *   GET  /telemetry         → JSON status blob
 *   POST /sync_time         { unix_time: <int> }
 *   POST /set_term          { term_start_unix: <int>, weeks: 11|14 }
 *   POST /set_fan           { mode: "auto"|"on"|"off" }
 *   POST /announce          { message: "...", duration_seconds: <int> }
 *   GET  /api/alarm/list    → { count, alarms:[{i,hour,minute,days,active}] }
 *   POST /api/alarm/add     { hour, minute, days, active }
 *   POST /api/alarm/delete  { i }
 *   POST /api/alarm/toggle  { i, active }
 *   POST /api/alarm/test    → rings the DFPlayer tone for 10s right now
 *   POST /api/alarm/stop    → silences an in-progress ring early
 *   GET  /style.css         → CSS file
 *   GET  /script.js         → JS file
 *
 * NOTE — ESPAsyncWebServer is NOT used.
 *   It causes lwIP tcp_alloc assert crashes (known issue with AsyncTCP on
 *   ESP-IDF ≥4 — it calls lwIP from a non-TCPIP-core thread without the
 *   required lock). The synchronous WebServer from the ESP32 Arduino core
 *   is used instead; it only calls lwIP from loop() / the main task.
 *
 * FAN FIX (v3):
 *   The IRLZ44N MOSFET drives a brushless 5V fan that needs a PWM gate
 *   signal to spin up reliably — a straight digitalWrite() HIGH/LOW often
 *   stalls it. FAN_PIN is attached with ledcAttach() (ESP32 Arduino core
 *   3.x API) at 25 kHz / 8-bit, driven with ledcWrite().
 *
 * WI-FI / NTP BOOT ORDER (v3):
 *   NTP now runs in STA-ONLY mode BEFORE the soft-AP starts, then the
 *   radio drops STA and switches to AP-only for the rest of runtime.
 *   Running AP+STA concurrently (WIFI_AP_STA) forces the STA link onto
 *   the AP's channel, which silently breaks the STA→router join on most
 *   home routers and was why the clock's time was wrong — NTP was
 *   failing quietly and falling back to the placeholder boot timestamp.
 *
 * DISPLAY FIX (v3):
 *   mxconfig.double_buff is now enabled, matching matrix_render.cpp's use
 *   of flipDMABuffer() after every frame. Drawing directly onto the buffer
 *   that's actively being scanned out (no double-buffer + no flip) is what
 *   caused the visible pulsing/tearing.
 *
 * TIME FIX (v4):
 *   RTC / g_fallbackBase now consistently store TRUE UTC (matching what
 *   /sync_time sends and what the browser's `new Date(unix_time*1000)`
 *   expects). The matrix used to print that raw value directly, which
 *   showed UTC instead of local time and drifted from the GUI; the NTP
 *   boot path also double-applied the +8h Philippines offset via mktime().
 *   Display code now goes through globals.cpp's localNow(), which is the
 *   only place LOCAL_TZ_OFFSET_SEC gets applied. The matrix also now shows
 *   the date, not just the time.
 *
 * ALARM + DFPLAYER (v4):
 *   Ported from the reference implementation (1_07clockpart2.1.txt) and
 *   adapted from ESPAsyncWebServer to this project's synchronous
 *   WebServer/jsonLong style — see alarm.h/alarm.cpp. Up to ALARM_MAX
 *   alarms are stored (NVS-persisted); a match rings the DFPlayer's
 *   ALARM_TRACK for ALARM_RING_MS (10s) and auto-stops without blocking
 *   loop(). The Alarm tab in the GUI is wired to /api/alarm/* — no longer
 *   a placeholder.
 *
 * Libraries required:
 *   ESP32-HUB75-MatrixPanel-I2S-DMA
 *   RTClib (Adafruit) — DS3231
 *   DHT sensor library (Adafruit) + Adafruit Unified Sensor
 *   Preferences   (built-in to ESP32 core)
 *   WebServer     (built-in to ESP32 core)
 *   DFRobotDFPlayerMini
 *
 * ── MODULE MAP ────────────────────────────────────────────────────────────
 *   config.h            Credentials, pins, and tunable constants
 *   globals.h/.cpp      Shared hardware objects + mutable device state
 *   academic.h/.cpp     Pure academic-week math (unit-testable, no hw deps)
 *   storage.h/.cpp      NVS (Preferences) persistence for the term config
 *   fan.h/.cpp          PWM fan control + auto hysteresis
 *   alarm.h/.cpp        DFPlayer Mini control + scheduled alarm list
 *   json_utils.h/.cpp   Minimal JSON field extraction (no ArduinoJson)
 *   web_pages.h/.cpp    PROGMEM index.html / style.css / script.js content
 *   http_handlers.h/.cpp  Every server.on(...) route callback
 *   matrix_render.h/.cpp  HUB75 clock/week/marquee drawing
 * ────────────────────────────────────────────────────────────────────────
 */

 /*Angeles, Josh Matthew B.
   Decano, Pete Andre B.
   Adviser: Dr. Marloun P. Sejera
   ECEA120D
*/

#include <time.h>
#include "config.h"
#include "globals.h"
#include "academic.h"
#include "storage.h"
#include "fan.h"
#include "json_utils.h"
#include "web_pages.h"
#include "http_handlers.h"
#include "matrix_render.h"
#include "alarm.h"
#include "holiday.h"

// ─────────────────────────────────────────────
//  NTP  (STA-only, run BEFORE the soft-AP starts — see note above)
// ─────────────────────────────────────────────
static void attemptNTP() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(STA_SSID, STA_PASSWORD);

  Serial.print("[STA] Connecting for NTP");
  unsigned long staStart = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - staStart < 8000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("[STA] Connected, IP: ");
    Serial.println(WiFi.localIP());
    // NOTE: pass GMT offset 0 here — we want configTime()/getLocalTime() to
    // hand back a true-UTC struct tm. RTC/g_fallbackBase must always store
    // true UTC (that's the contract /telemetry's unix_time and /sync_time
    // rely on); the +8h Philippines offset is only ever applied at display
    // time, in localNow() (see globals.cpp / matrix_render.cpp). Passing
    // GMT_OFFSET_SEC here and then feeding the already-local struct tm into
    // mktime() (which itself assumes UTC, since ESP32's TZ env is unset) was
    // silently baking the +8h in twice, so the matrix drifted from the GUI.
    configTime(0, 0, NTP_SERVER1, NTP_SERVER2);
    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 6000)) {
      time_t t = mktime(&timeinfo);  // struct tm is already UTC -> t is true UTC epoch
      if (g_rtcAvail) rtc.adjust(DateTime((uint32_t)t));
      else            g_fallbackBase = (uint32_t)t - (millis() / 1000UL);  // store epoch-at-boot, see http_handlers.cpp
      g_timeSynced = true;
      Serial.println("[NTP] Time synced at boot.");
    } else {
      Serial.println("[NTP] Sync failed, using RTC/fallback time.");
    }
  } else {
    Serial.println("[STA] Could not join home Wi-Fi, skipping NTP sync.");
  }

  // Drop STA entirely so it can't fight the soft-AP for the radio/channel.
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  delay(100);   // give the radio a moment to settle
}

// ─────────────────────────────────────────────
//  SETUP
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(200);

  // Fan PWM
  ledcAttach(FAN_PIN, FAN_PWM_FREQ, FAN_PWM_RES);
  applyFanOutput(false);

  // Sensors / RTC
  dht.begin();
  Wire.begin();
  g_rtcAvail = rtc.begin();
  if (g_rtcAvail && rtc.lostPower()) {
    Serial.println("[RTC] Lost power, keeping current time until synced.");
  }

  // Load persisted term settings
  g_termStart = nvsLoadTermStart();
  g_termWeeks = nvsLoadTermWeeks();

  // DFPlayer Mini (alarm ring tone) on UART2, TX=GPIO33
  dfInit();
  alarmsLoad();
  holidaysLoad();

  // HUB75 matrix — double_buff is required since matrix_render.cpp calls
  // flipDMABuffer() after every frame (fixes the display pulsing/tearing).
  HUB75_I2S_CFG mxconfig(PANEL_RES_X, PANEL_RES_Y, PANEL_CHAIN);
  // Our panel is 32 rows (1/16 scan) and doesn't wire up the E address line
  // at all — but the library defaults gpio.e to GPIO32, which is also
  // DHT_PIN. Left unset, the matrix driver toggles GPIO32 every refresh
  // while the DHT library also drives/reads it, corrupting both: faint
  // ghost/rolling artifacts on the panel and occasional bad DHT readings.
  // Disabling it frees GPIO32 for the DHT sensor exclusively.
  mxconfig.gpio.e    = -1;
  mxconfig.double_buff = true;
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  dma_display->setBrightness8(90);
  dma_display->clearScreen();

  // ── NTP first (STA-only, no AP yet) ─────────────────────────────────
  attemptNTP();   // leaves radio in WIFI_OFF when done

  // ── Start Soft-AP (once, permanently) ────────────────────────────────
  WiFi.mode(WIFI_AP);
  bool apOK = WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.printf("[AP] %s, IP: %s\n", apOK ? "UP" : "FAILED",
                WiFi.softAPIP().toString().c_str());

  // Routes
  registerRoutes();
  server.begin();
  Serial.println("[HTTP] Server started.");
}

// ─────────────────────────────────────────────
//  LOOP
// ─────────────────────────────────────────────
void loop() {
  server.handleClient();

  unsigned long nowMs = millis();

  if (nowMs - g_lastDhtRead > 2000) {
    g_lastDhtRead = nowMs;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) g_temperature = t;
    if (!isnan(h)) g_humidity = h;
    updateFan();
  }

  if (nowMs - g_lastMatrixDraw > 100) {
    g_lastMatrixDraw = nowMs;
    renderMatrixFrame();
  }

  checkAlarms(localNow());  // alarms are set in local wall-clock time
  ringAlarmTick();          // non-blocking auto-stop after ALARM_RING_MS
}
