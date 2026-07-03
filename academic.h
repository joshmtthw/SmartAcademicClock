#pragma once
/*
 * academic.h — pure academic-calendar week math. No hardware dependencies,
 * easy to unit test in isolation.
 */
#include <Arduino.h>

struct AcademicStatus {
  bool termConfigured;
  bool isBreak;
  int  week;        // 1–termWeeks (valid only when !isBreak)
};

AcademicStatus academicStatus(uint32_t now, uint32_t termStart, int totalWeeks);
