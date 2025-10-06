#ifndef DISPLAY_DIAGNOSTIC_H
#define DISPLAY_DIAGNOSTIC_H

#include "seven_seg.h"

void setup_diagnostic() {
  initDisplay();
}

void loop_diagnostic() {
  static unsigned long lastUpdate = 0;
  static int currentIndex = 0;
  static bool showingDP = false;
  
  // Cycle through 0-9, then A-Z, with DP flash at end
  const int totalChars = 36; // 10 digits + 26 letters
  
  if (millis() - lastUpdate > 1000) {
    if (currentIndex == totalChars - 1 && !showingDP) {
      showingDP = true; // Show DP next
    } else if (showingDP) {
      showingDP = false;
      currentIndex = 0; // Loop back to 0
    } else {
      currentIndex++;
    }
    lastUpdate = millis();
  }
  
  // Show same character on all 4 digits
  for (int i = 0; i < 4; i++) {
    if (showingDP) {
      showDigit(i, blankPattern, true); // Blank with decimal point
    } else {
      byte pattern;
      if (currentIndex < 10) {
        // Show digit 0-9
        pattern = digitPatterns[currentIndex];
      } else {
        // Show letter A-Z
        char letter = 'A' + (currentIndex - 10);
        pattern = getPattern(letter);
      }
      showDigit(i, pattern, false);
    }
    delay(2);
  }
}

#endif
