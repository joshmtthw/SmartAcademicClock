#include "storage.h"
#include "globals.h"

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
