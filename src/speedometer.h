#ifndef SPEEDOMETER_H
#define SPEEDOMETER_H

#include <Arduino.h>
#include <TinyGPSPlus.h>
#include "seven_seg.h"

// GPS setup - only uses RX (pin 0)
static const uint32_t GPSBaud = 9600;
TinyGPSPlus gps;

// Button for mode switching
const int BUTTON_PIN = A0;

// Display buffer
int displayValue = 0;
bool displayValid = false;
int maxSpeed = 0;
// GPS lock states
enum GpsState {
  GPS_NO_LOCK,
  GPS_SEARCHING,
  GPS_LOCKED
};
GpsState gpsState = GPS_SEARCHING;
unsigned long lastGpsUpdate = 0;

// Operating modes
enum Mode {
  MODE_TEST = 0,
  MODE_SPEED,
  MODE_MAX_SPEED,
  MODE_SATELLITES
};
Mode currentMode = MODE_TEST;

// TEST MODE: Run PHIL animation then auto-advance to speed mode
void runTestMode() {
  if (runPhilAnimation()) {
    currentMode = MODE_SPEED; // Animation complete, switch to speed mode
  }
}

// Multiplex display
void updateDisplay() {
  static unsigned long lastUpdate = 0;
  static int currentDigit = 0;

  if (millis() - lastUpdate >= 5) {
    lastUpdate = millis();

    if (currentDigit == 0) {
      byte statusPattern = blankPattern;
      bool showDP = false;
      
      switch (gpsState) {
        case GPS_LOCKED:
          showDP = true;
          break;
        case GPS_SEARCHING:
          showDP = (millis() / 500) % 2 == 0;
          break;
        case GPS_NO_LOCK:
          showDP = false;
          break;
      }
      showDigit(0, statusPattern, showDP);
    } else {
      int d3 = (displayValue / 100) % 10;
      int d2 = (displayValue / 10) % 10;
      int d1 = displayValue % 10;
      
      bool showModeDP = false;
      switch (currentMode) {
        case MODE_SPEED:
          showModeDP = (currentDigit == 3);
          break;
        case MODE_MAX_SPEED:
          showModeDP = (currentDigit == 2);
          break;
        case MODE_SATELLITES:
          showModeDP = (currentDigit == 1);
          break;
        default:
          break;
      }

      switch (currentDigit) {
        case 1:
          showDigit(1, displayValue >= 100 ? digitPatterns[d3] : blankPattern, showModeDP);
          break;
        case 2:
          showDigit(2, displayValue >= 10 ? digitPatterns[d2] : blankPattern, showModeDP);
          break;
        case 3:
          showDigit(3, digitPatterns[d1], showModeDP);
          break;
      }
    }
    currentDigit = (currentDigit + 1) % 4;
  }
}

// Handle button press with debouncing
void checkButton() {
  static bool lastButtonState = HIGH;
  static unsigned long lastDebounceTime = 0;
  static const unsigned long debounceDelay = 50;
  
  bool reading = digitalRead(BUTTON_PIN);
  
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading == LOW && lastButtonState == HIGH) {
      if (currentMode == MODE_TEST) {
        currentMode = MODE_SPEED;
      } else {
        currentMode = (Mode)(((currentMode - 1) % 3) + 1);
      }
      if (currentMode == MODE_MAX_SPEED) {
        maxSpeed = 0;
      }
    }
  }
  lastButtonState = reading;
}

void setup_speedometer() {
  initDisplay();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(GPSBaud);
}

void loop_speedometer() {
  checkButton();
  
  if (currentMode == MODE_TEST) {
    runTestMode();
    return;
  }
  
  int currentSpeed = 0;
  while (Serial.available() > 0) {
    if (gps.encode(Serial.read())) {
      if (gps.speed.isValid()) {
        currentSpeed = (int)gps.speed.mph();
        displayValid = true;
        gpsState = GPS_LOCKED;
        lastGpsUpdate = millis();
        if (currentSpeed > maxSpeed) {
          maxSpeed = currentSpeed;
        }
      }
    }
  }

  if (gps.charsProcessed() < 10 && millis() > 5000) {
    gpsState = GPS_NO_LOCK;
    displayValid = false;
  } else if (millis() - lastGpsUpdate > 10000 && lastGpsUpdate > 0) {
    gpsState = GPS_NO_LOCK;
    displayValid = false;
  } else if (millis() - lastGpsUpdate > 2000 && !displayValid) {
    gpsState = GPS_SEARCHING;
  }

  switch (currentMode) {
    case MODE_SPEED:
      displayValue = currentSpeed;
      break;
    case MODE_MAX_SPEED:
      displayValue = maxSpeed;
      break;
    case MODE_SATELLITES:
      displayValue = gps.satellites.isValid() ? gps.satellites.value() : 0;
      break;
    case MODE_TEST:
      break;
  }

  updateDisplay();
}

#endif
