#ifndef SEVEN_SEG_H
#define SEVEN_SEG_H

#include <Arduino.h>

// Physical pin order from wiring:
// p0=GPS RX, p1=UART TX (not used), p2=A, p3=E, p4=D, p5=F, p6=DP, p7=D4
// p8=G, p9=C, p10=D2, p11=D1, p12=D3, p13=B

// Private pin mappings
namespace DisplayPins {
  const int segments[8] = {2, 13, 9, 4, 3, 5, 8, 6}; // A, B, C, D, E, F, G, DP
  const int digits[4] = {11, 10, 12, 7};             // D1, D2, D3, D4
}

// Common cathode display (segments HIGH = on, digits LOW = on)

// 7-segment patterns (ABCDEFG.DP format)
// Segments: A=top, B=top-right, C=bottom-right, D=bottom, E=bottom-left, F=top-left, G=middle

// Numbers 0-9
const byte DIGIT_0 = 0b11111100;
const byte DIGIT_1 = 0b11000000; // A,B
const byte DIGIT_2 = 0b11011010;
const byte DIGIT_3 = 0b11110010;
const byte DIGIT_4 = 0b01100110;
const byte DIGIT_5 = 0b10110110;
const byte DIGIT_6 = 0b10111110;
const byte DIGIT_7 = 0b11100000;
const byte DIGIT_8 = 0b11111110;
const byte DIGIT_9 = 0b11110110;

const byte digitPatterns[10] = {
  DIGIT_0, DIGIT_1, DIGIT_2, DIGIT_3, DIGIT_4,
  DIGIT_5, DIGIT_6, DIGIT_7, DIGIT_8, DIGIT_9
};

// Letters A-Z (best approximations on 7-segment)
// Pattern format: ABCDEFG.DP (bit 7-0)
const byte LETTER_A = 0b11101110; // A,B,C,E,F,G
const byte LETTER_B = 0b00111110; // C,D,E,F,G (lowercase b)
const byte LETTER_C = 0b10011100; // A,D,E,F
const byte LETTER_D = 0b01111010; // B,C,D,E,G (lowercase d)
const byte LETTER_E = 0b10011110; // A,D,E,F,G
const byte LETTER_F = 0b10001110; // A,E,F,G
const byte LETTER_G = 0b10111100; // A,C,D,E,F
const byte LETTER_H = 0b01101110; // B,C,E,F,G
const byte LETTER_I = 0b00001100; // E,F
const byte LETTER_J = 0b01110000; // B,C,D
const byte LETTER_K = 0b01101110; // same as H (no good K)
const byte LETTER_L = 0b00011100; // D,E,F
const byte LETTER_M = 0b11101100; // A,B,C,E,F (partial)
const byte LETTER_N = 0b00101010; // C,E,G (lowercase n)
const byte LETTER_O = 0b11111100; // A,B,C,D,E,F (same as 0)
const byte LETTER_P = 0b11001110; // A,B,E,F,G
const byte LETTER_Q = 0b11100110; // A,B,C,F,G
const byte LETTER_R = 0b00001010; // E,G (lowercase r)
const byte LETTER_S = 0b10110110; // A,C,D,F,G (same as 5)
const byte LETTER_T = 0b00011110; // D,E,F,G (lowercase t)
const byte LETTER_U = 0b01111100; // B,C,D,E,F
const byte LETTER_V = 0b01111100; // same as U
const byte LETTER_W = 0b01111100; // same as U (no good W)
const byte LETTER_X = 0b01101110; // same as H (no good X)
const byte LETTER_Y = 0b01110110; // B,C,D,F,G
const byte LETTER_Z = 0b11011010; // A,B,D,E,G (same as 2)

// Special characters
const byte BLANK = 0b00000000;     // All segments off
const byte DASH = 0b00000010;      // Just segment G (middle bar)
const byte UNDERSCORE = 0b00010000; // Just segment D (bottom bar)
const byte DEGREE = 0b11100110;    // ° symbol

// Legacy letter names for PHIL
const byte letterP = LETTER_P;
const byte letterH = LETTER_H;
const byte letterI = LETTER_I;
const byte letterL = LETTER_L;
const byte blankPattern = BLANK;
const byte dashPattern = DASH;

// Get pattern for a character
byte getPattern(char c) {
  if (c >= '0' && c <= '9') {
    return digitPatterns[c - '0'];
  }
  if (c >= 'A' && c <= 'Z') {
    switch(c) {
      case 'A': return LETTER_A;
      case 'B': return LETTER_B;
      case 'C': return LETTER_C;
      case 'D': return LETTER_D;
      case 'E': return LETTER_E;
      case 'F': return LETTER_F;
      case 'G': return LETTER_G;
      case 'H': return LETTER_H;
      case 'I': return LETTER_I;
      case 'J': return LETTER_J;
      case 'K': return LETTER_K;
      case 'L': return LETTER_L;
      case 'M': return LETTER_M;
      case 'N': return LETTER_N;
      case 'O': return LETTER_O;
      case 'P': return LETTER_P;
      case 'Q': return LETTER_Q;
      case 'R': return LETTER_R;
      case 'S': return LETTER_S;
      case 'T': return LETTER_T;
      case 'U': return LETTER_U;
      case 'V': return LETTER_V;
      case 'W': return LETTER_W;
      case 'X': return LETTER_X;
      case 'Y': return LETTER_Y;
      case 'Z': return LETTER_Z;
    }
  }
  if (c >= 'a' && c <= 'z') {
    return getPattern(c - 32); // Convert to uppercase
  }
  if (c == ' ') return BLANK;
  if (c == '-') return DASH;
  if (c == '_') return UNDERSCORE;
  if (c == '°') return DEGREE;
  return BLANK;
}

// Initialize display pins
void initDisplay() {
  // Initialize segment pins (LOW = off for common cathode)
  for (int i = 0; i < 8; i++) {
    pinMode(DisplayPins::segments[i], OUTPUT);
    digitalWrite(DisplayPins::segments[i], LOW);
  }
  
  // Initialize digit pins (HIGH = off for common cathode)
  for (int i = 0; i < 4; i++) {
    pinMode(DisplayPins::digits[i], OUTPUT);
    digitalWrite(DisplayPins::digits[i], HIGH);
  }
}

// Show pattern on specific digit
void showDigit(int digitIndex, byte pattern, bool decimalPoint = false) {
  // Turn all digits off (HIGH for common cathode)
  for (int i = 0; i < 4; i++) {
    digitalWrite(DisplayPins::digits[i], HIGH);
  }
  
  // Set segments A-G
  for (int i = 0; i < 7; i++) {
    digitalWrite(DisplayPins::segments[i], bitRead(pattern, 7 - i));
  }
  
  // Set DP
  digitalWrite(DisplayPins::segments[7], decimalPoint ? HIGH : LOW);
  
  // Turn on this digit (LOW for common cathode)
  digitalWrite(DisplayPins::digits[digitIndex], LOW);
}

// Run PHIL test animation - returns true when complete
bool runPhilAnimation() {
  static unsigned long animationStart = 0;
  
  if (animationStart == 0) {
    animationStart = millis();
  }
  
  unsigned long elapsed = millis() - animationStart;
  
  // Display "PHIL" for 2 seconds
  if (elapsed < 2000) {
    showDigit(0, letterP, false);
    delay(1);
    showDigit(1, letterH, false);
    delay(1);
    showDigit(2, letterI, false);
    delay(1);
    showDigit(3, letterL, false);
    delay(1);
    return false;
  } else {
    return true; // Animation complete
  }
}

#endif
