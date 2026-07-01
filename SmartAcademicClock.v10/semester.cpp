#include "semester.h"
#include "globals.h"

// Constants used for week math
static const uint32_t SECS_PER_WEEK = 604800UL;

AcademicStatus computeAcademicStatus(uint32_t now) {
  AcademicStatus s = { false, false, 0 };
  
  if (g_termStart == 0) return s; // No term configured in NVS
  
  s.termConfigured = true;
  
  // Before the start of the term
  if (now < g_termStart) { 
    s.isBreak = true; 
    return s; 
  }
  
  // Calculate week index
  int w = (int)((now - g_termStart) / SECS_PER_WEEK) + 1;
  
  if (w > g_termWeeks) { 
    s.isBreak = true; 
  } else { 
    s.week = w; 
  }
  
  return s;
}

// Persistence helpers (moved from main file)
uint32_t nvsLoadTermStart() {
  preferences.begin(NVS_NS, true);
  uint32_t v = preferences.getUInt(NVS_TERMKEY, 0);
  preferences.end();
  return v;
}

// ... Add nvsSaveTermStart, nvsLoadTermWeeks, nvsSaveTermWeeks here ...
uint32_t nvsLoadTermStart() {
  preferences.begin(NVS_NS, true);
  uint32_t v = preferences.getUInt(NVS_TERMKEY, 0);
  preferences.end();
  return v;
}

bool nvsSaveTermStart(uint32_t ts) {
  preferences.begin(NVS_NS, false);
  size_t w = preferences.putUInt(NVS_TERMKEY, ts);
  preferences.end();
  return w > 0;
}

int nvsLoadTermWeeks() {
  preferences.begin(NVS_NS, true);
  int v = preferences.getInt(NVS_WEEKKEY, 11);
  preferences.end();
  return (v == 14) ? 14 : 11;   // only two valid values, default to 11
}

bool nvsSaveTermWeeks(int weeks) {
  preferences.begin(NVS_NS, false);
  size_t w = preferences.putInt(NVS_WEEKKEY, weeks);
  preferences.end();
  return w > 0;
}