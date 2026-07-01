#ifndef SEMESTER_H
#define SEMESTER_H

#include <Arduino.h>

struct AcademicStatus {
  bool     termConfigured;
  bool     isBreak;
  int      week;        // 1–termWeeks (valid only when !isBreak)
};

// Returns the current academic status based on current unix time
AcademicStatus computeAcademicStatus(uint32_t now);

// Persistence helpers
uint32_t nvsLoadTermStart();
bool     nvsSaveTermStart(uint32_t ts);
int      nvsLoadTermWeeks();
bool     nvsSaveTermWeeks(int weeks);

#endif