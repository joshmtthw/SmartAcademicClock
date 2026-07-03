#include "matrix_render.h"
#include "globals.h"
#include "academic.h"
#include "holiday.h"

uint16_t C(uint8_t r, uint8_t g, uint8_t b) {
  return dma_display->color565(r, g, b);
}

// ── Layout (64x32 panel) ──────────────────────────────────────────────────
//   Row 0 (y=1)  : normally "WEEK/BREAK/NO TERM" (left) | Temp (right).
//                  On a holiday, the ENTIRE row is replaced by a full-width
//                  scrolling holiday title instead — WK# and the
//                  temperature both disappear for the day. This avoids the
//                  overlap problem entirely: no matter how long the title
//                  is, it has the full ~60px to scroll across.
//   Row 1 (y=10) : large centered clock, size 2 (no AM/PM here)
//   Row 2 (y=24) : date (left)                              | AM/PM (right)
static int  s_holidayScrollX = PANEL_RES_X;
static char s_holidayKey[HOLIDAY_TITLE_MAX + 12] = "";

void renderMatrixFrame() {
  if (!dma_display) return;
  dma_display->clearScreen();
  dma_display->setTextSize(1);
  dma_display->setTextWrap(false);   // scrolling/long strings must NOT wrap onto the next row

  bool announceActive = (g_announceText.length() > 0) && (millis() < g_announceUntil);

  if (announceActive) {
    dma_display->setTextColor(C(217, 140, 61));
    dma_display->setCursor(g_announceX, 12);
    dma_display->print(g_announceText);
    g_announceX -= 1;
    int textWidthPx = g_announceText.length() * 6;
    if (g_announceX < -textWidthPx) g_announceX = PANEL_RES_X;
    dma_display->flipDMABuffer();
    return;
  }

  g_announceText = "";
  DateTime now      = safeNow();   // true UTC — feeds academicStatus() math
  DateTime wallClock = localNow(); // shifted to local time — feeds the display

  // ── Row 0: HOLIDAY (full width) OR WEEK/BREAK/NO TERM (left) + Temp (right)
  //
  // On a holiday, the whole row is handed over to a scrolling title — WK#
  // and the temperature both disappear for the day. That sidesteps the
  // clipped-scroll-in-a-small-box approach entirely: no matter how long the
  // title is, it has the full 60px to scroll across, so there's nothing to
  // overlap. On any non-holiday day, behavior is unchanged.
  const Holiday* hol = findHolidayForDate(wallClock.year(), wallClock.month(), wallClock.day());

  if (hol) {
    char key[sizeof(s_holidayKey)];
    snprintf(key, sizeof(key), "%s|%s", hol->date, hol->title);
    if (strcmp(key, s_holidayKey) != 0) {
      // New holiday (or the day just rolled over) — restart the scroll.
      strncpy(s_holidayKey, key, sizeof(s_holidayKey) - 1);
      s_holidayKey[sizeof(s_holidayKey) - 1] = 0;
      s_holidayScrollX = PANEL_RES_X;   // start just off the right edge
    }

    uint16_t holColor = C(255, 200, 40);   // gold — visually distinct "holiday" marker
    int titleLen = (int)strlen(hol->title);
    int textW    = titleLen * 6;

    dma_display->fillRect(0, 0, PANEL_RES_X, 8, 0);   // clear the whole row first
    dma_display->setTextColor(holColor);

    if (textW <= PANEL_RES_X - 4) {
      // Fits on its own — center it, no need to scroll.
      dma_display->setCursor((PANEL_RES_X - textW) / 2, 1);
      dma_display->print(hol->title);
    } else {
      dma_display->setCursor(s_holidayScrollX, 1);
      dma_display->print(hol->title);
      s_holidayScrollX -= 1;
      if (s_holidayScrollX < -textW) s_holidayScrollX = PANEL_RES_X;  // loop back in from the right
    }
  } else {
    s_holidayKey[0] = 0;   // so the next holiday we hit always restarts cleanly

    // Temperature (right) — computed first so we know how much room is
    // left for the WK#/BREAK label on the left.
    uint16_t tempColor = g_temperature < 27 ? C(0, 200, 0)   :
                          g_temperature < 32 ? C(255, 220, 0) :
                          g_temperature < 36 ? C(255, 128, 0) : C(255, 0, 0);
    char tempBuf[7];
    snprintf(tempBuf, sizeof(tempBuf), "%.0fC", (double)g_temperature);
    int tempX = PANEL_RES_X - (int)strlen(tempBuf) * 6 - 1;

    AcademicStatus as = academicStatus(now.unixtime(), g_termStart, g_termWeeks);
    dma_display->setTextColor(C(111, 174, 122));
    if (!as.termConfigured) {
      dma_display->setCursor(2, 1);
      dma_display->print("NO TERM");
    } else if (as.isBreak) {
      dma_display->setTextColor(C(196, 81, 61));
      dma_display->setCursor(2, 1);
      dma_display->print("BREAK");
    } else {
      char wb[9];
      snprintf(wb, sizeof(wb), "WK %d", as.week);
      dma_display->setCursor(2, 1);
      dma_display->print(wb);
    }

    dma_display->setTextColor(tempColor);
    dma_display->setCursor(tempX, 1);
    dma_display->print(tempBuf);
  }

  // ── Row 1: large centered clock (size 2, no AM/PM) ──────────────────────
  int hh24 = wallClock.hour();
  int hh12 = hh24 % 12; if (hh12 == 0) hh12 = 12;
  char timeBuf[8];
  snprintf(timeBuf, sizeof(timeBuf), "%d:%02d", hh12, wallClock.minute());
  dma_display->setTextSize(2);
  dma_display->setTextColor(C(217, 140, 61));
  int timeW = (int)strlen(timeBuf) * 12;   // textSize(2) = 12px per char
  dma_display->setCursor((PANEL_RES_X - timeW) / 2, 10);
  dma_display->print(timeBuf);
  dma_display->setTextSize(1);

  // ── Row 2: date (left) + AM/PM (right, matches clock color) ────────────
  static const char* MONTHS[] = { "JAN","FEB","MAR","APR","MAY","JUN",
                                   "JUL","AUG","SEP","OCT","NOV","DEC" };
  char dateBuf[8];
  snprintf(dateBuf, sizeof(dateBuf), "%s %d", MONTHS[wallClock.month() - 1], wallClock.day());
  dma_display->setTextColor(C(120, 140, 160));
  dma_display->setCursor(2, 24);
  dma_display->print(dateBuf);

  const char* ampm = hh24 < 12 ? "AM" : "PM";
  dma_display->setTextColor(C(217, 140, 61));   // same color as the clock
  dma_display->setCursor(PANEL_RES_X - (int)strlen(ampm) * 6 - 1, 24);
  dma_display->print(ampm);

  dma_display->flipDMABuffer();
}
