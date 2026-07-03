#include "academic.h"
#include "config.h"

AcademicStatus academicStatus(uint32_t now, uint32_t termStart, int totalWeeks) {
  AcademicStatus s = { false, false, 0 };
  if (termStart == 0) return s;                        // no term set
  s.termConfigured = true;
  if (now < termStart) { s.isBreak = true; return s; }  // before Week 1
  int w = (int)((now - termStart) / SECS_PER_WEEK) + 1;
  if (w > totalWeeks) { s.isBreak = true; }
  else                { s.week = w; }
  return s;
}
