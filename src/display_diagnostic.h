#ifndef DISPLAY_DIAGNOSTIC_H
#define DISPLAY_DIAGNOSTIC_H

#include "seven_seg.h"

void setup_diagnostic() {
  initDisplay();
}

void loop_diagnostic() {
  static unsigned long lastUpdate = 0;
  static int currentIndex = 0;

  // Get all patterns programmatically
  auto allPatterns = getAllPatterns();
  const int totalPatterns = getAllPatternsSize();

  if (millis() - lastUpdate > 1000) {
    currentIndex = (currentIndex + 1) % totalPatterns;
    lastUpdate = millis();
  }

  // // Show same pattern on all 4 digits
  // for (int i = 0; i < 4; i++) {
  //   showDigit(i, getPatternByte(allPatterns[currentIndex]), false);
  //   delay(2);
  // }
  static short waitTime = 1000;
  for (int i = 0; i < 4; i++) {
    runStartupAnimation(i, waitTime);
    delay(waitTime);
  }
}

#endif
