// Fairlane GPS Speedometer
// Button: External momentary switch between A0 and GND

#include "display_diagnostic.h"
// #include "speedometer.h"

void setup() {
  setup_diagnostic();
  // setup_speedometer();
}

void loop() {
  loop_diagnostic();
  // loop_speedometer();
}
