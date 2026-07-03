#include "alarm.h"
#include "globals.h"
#include "config.h"
#include <DFRobotDFPlayerMini.h>
#include <Preferences.h>

static DFRobotDFPlayerMini dfplayer;
static bool          g_dfReady        = false;
static unsigned long g_alarmRingUntil = 0;
static int           g_lastAlarmMinute = -1;   // guards against re-firing within the same minute

Alarm   g_alarms[ALARM_MAX];
int     g_alarmCount   = 0;
bool    g_alarmRinging = false;
uint8_t g_alarmVolume  = ALARM_VOLUME;

static const char* NVS_ALARMNS = "alarms";   // separate namespace, blob key "list"

// ─────────────────────────────────────────────
//  DFPLAYER MINI  (open-loop, TX-only)
// ─────────────────────────────────────────────
void dfInit() {
  Serial2.begin(9600, SERIAL_8N1, DFPLAYER_RX_PIN, DFPLAYER_TX_PIN);
  delay(100);
  // TX-only wiring: we can't read the module's replies, so begin() with
  // doReset would hang waiting for an ACK. Drive it open-loop instead: give
  // it time to boot, send a hardware reset, then set the volume.
  dfplayer.begin(Serial2, /*isACK=*/false, /*doReset=*/false);
  delay(100);
  dfplayer.reset();
  delay(2000);               // DFPlayer needs ~1.5-3s to mount the SD card

  preferences.begin(NVS_ALARMNS, true);
  g_alarmVolume = (uint8_t)preferences.getUChar("vol", ALARM_VOLUME);
  preferences.end();
  if (g_alarmVolume > 30) g_alarmVolume = ALARM_VOLUME;
  dfplayer.volume(g_alarmVolume);

  g_dfReady = true;          // open-loop: assume usable, commands just go out on TX
  Serial.printf("[DF] DFPlayer initialized (open-loop, TX-only), volume=%d\n", g_alarmVolume);
}

static void dfPlayTrack(uint8_t track) {
  delay(30);                 // let the UART line settle before sending (open-loop, no ACK/retry)
  dfplayer.play(track);      // plays 000<track>.mp3 (root, numbered files)
  delay(30);                 // give the command time to clock out before anything else uses Serial2/CPU
  Serial.printf("[DF] play track %d\n", track);
}

static void dfStop() {
  delay(30);
  dfplayer.stop();
  delay(30);
}

void setAlarmVolume(uint8_t vol) {
  if (vol > 30) vol = 30;
  g_alarmVolume = vol;
  delay(30);
  dfplayer.volume(vol);
  delay(30);
  preferences.begin(NVS_ALARMNS, false);
  preferences.putUChar("vol", vol);
  preferences.end();
  Serial.printf("[DF] volume set to %d\n", vol);
}

void startAlarmRing(uint16_t durationSec) {
  dfPlayTrack(ALARM_TRACK);
  unsigned long ms = durationSec > 0 ? (unsigned long)durationSec * 1000UL : ALARM_RING_MS;
  g_alarmRinging   = true;
  g_alarmRingUntil = millis() + ms;
}

void stopAlarmRing() {
  dfStop();
  g_alarmRinging = false;
}

void ringAlarmTick() {
  if (g_alarmRinging && (long)(millis() - g_alarmRingUntil) >= 0) {
    dfStop();
    g_alarmRinging = false;
    Serial.println("[ALARM] ring finished (10s)");
  }
}

// ─────────────────────────────────────────────
//  ALARM PERSISTENCE  (NVS — one packed blob, same pattern as storage.cpp)
// ─────────────────────────────────────────────
void alarmsSave() {
  preferences.begin(NVS_ALARMNS, false);
  preferences.putBytes("list", g_alarms, sizeof(Alarm) * ALARM_MAX);
  preferences.putInt("count", g_alarmCount);
  preferences.end();
}

void alarmsLoad() {
  preferences.begin(NVS_ALARMNS, true);
  size_t got = preferences.getBytes("list", g_alarms, sizeof(Alarm) * ALARM_MAX);
  g_alarmCount = preferences.getInt("count", 0);
  preferences.end();
  if (got != sizeof(Alarm) * ALARM_MAX || g_alarmCount < 0 || g_alarmCount > ALARM_MAX) {
    g_alarmCount = 0;   // nothing saved yet / corrupt — start empty
  }
  Serial.printf("[ALARM] loaded %d\n", g_alarmCount);
}

// Checks alarms against the current LOCAL time (alarms are set by the user
// in wall-clock terms); fires matching ones once per minute.
void checkAlarms(const DateTime& now) {
  int nowMin = now.hour() * 60 + now.minute();
  if (nowMin == g_lastAlarmMinute) return;   // already handled this minute
  g_lastAlarmMinute = nowMin;

  uint8_t todayBit = (uint8_t)1 << now.dayOfTheWeek();   // 0=Sun..6=Sat
  for (int i = 0; i < g_alarmCount; i++) {
    Alarm &a = g_alarms[i];
    if (!a.active) continue;
    if (a.hour != now.hour() || a.minute != now.minute()) continue;
    if (a.days != 0 && !(a.days & todayBit)) continue;   // 0 = every day
    Serial.printf("[ALARM] fire %02d:%02d (%us)\n", a.hour, a.minute,
                  a.durationSec > 0 ? a.durationSec : (unsigned)(ALARM_RING_MS / 1000));
    startAlarmRing(a.durationSec);
  }
}
