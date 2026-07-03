#pragma once
/*
 * config.h — credentials, pin map, and tunable constants.
 * Header-only (all #define / const), safe to #include from any module.
 */

// ─────────────────────────────────────────────
//  CREDENTIALS
// ─────────────────────────────────────────────
static const char* AP_SSID      = "EECE_Faculty_Clock";
static const char* AP_PASSWORD  = "schoolofeece";

static const char* STA_SSID     = "PLDTHOMEFIBR60505";
static const char* STA_PASSWORD = "Jeremiah29:11";

// ─────────────────────────────────────────────
//  NTP
// ─────────────────────────────────────────────
#define NTP_SERVER1     "pool.ntp.org"
#define NTP_SERVER2     "time.nist.gov"
#define GMT_OFFSET_SEC  28800   // UTC+8 Philippines
#define DAYLIGHT_OFFSET 0

// ─────────────────────────────────────────────
//  DFPLAYER MINI (alarm ring tone) — same wiring/init pattern as the
//  reference implementation (1_07clockpart2.1.txt): TX-only, open-loop.
// ─────────────────────────────────────────────
#define DFPLAYER_TX_PIN   33
#define DFPLAYER_RX_PIN   35    // input-only spare; DFPlayer TX not connected
#define ALARM_TRACK       1     // 0001.mp3 on the SD card — the alarm tone
#define ALARM_VOLUME      25    // 0..30
#define DFPLAYER_VOLUME_DEFAULT   25   // 0..30 — runtime-adjustable via /set_volume
#define ALARM_RING_MS       10000UL  // default ring length, 10 seconds — used when an alarm/test doesn't specify one
#define ALARM_RING_MAX_SEC  60        // hard cap on user-configurable ring duration (seconds)
#define ALARM_MAX           8

// ─────────────────────────────────────────────
//  HOLIDAY CALENDAR (imported via /api/calendar/import)
// ─────────────────────────────────────────────
#define HOLIDAY_MAX         150   // your feed returns ~300 events across 2021-2031;
                                   // this covers a comfortable multi-year window without
                                   // bloating the NVS blob (150 * ~52B ≈ 7.8KB, safe)
#define HOLIDAY_TITLE_MAX   40    // longest PH holiday names still fit; longer titles are truncated

// ─────────────────────────────────────────────
//  HARDWARE PINS
// ─────────────────────────────────────────────
#define DHT_PIN   32
#define DHT_TYPE  DHT22
#define FAN_PIN   2

// Fan hysteresis thresholds
#define FAN_ON_TEMP   30.0f
#define FAN_OFF_TEMP  29.0f

// Fan PWM (LEDC) — ESP32 Arduino core 3.x pin-based API
#define FAN_PWM_FREQ  25000     // 25 kHz — above audible range, keeps MOSFET switching clean
#define FAN_PWM_RES   8         // 8-bit duty cycle (0-255)
#define FAN_PWM_DUTY  255       // full-speed duty when "on" (single-speed fan)

// Matrix display always shows LOCAL time. The RTC / g_fallbackBase store a
// true UTC epoch (that's what /sync_time sends via Date.now()/1000, and what
// the GUI's `new Date(unix_time*1000)` expects), so the render code must add
// this offset itself before splitting into H:M:S / Y-M-D for the panel.
#define LOCAL_TZ_OFFSET_SEC  GMT_OFFSET_SEC

// HUB75 matrix
#define PANEL_RES_X  64
#define PANEL_RES_Y  32
#define PANEL_CHAIN   1

// ─────────────────────────────────────────────
//  NVS KEYS
// ─────────────────────────────────────────────
static const char* NVS_NS      = "academic";
static const char* NVS_TERMKEY = "termStart";
static const char* NVS_WEEKKEY = "termWeeks";

// ─────────────────────────────────────────────
//  ACADEMIC CALENDAR
// ─────────────────────────────────────────────
static const uint32_t SECS_PER_WEEK = 604800UL;
