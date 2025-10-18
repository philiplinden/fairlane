#ifndef SEVEN_SEG_H
#define SEVEN_SEG_H

#include <Arduino.h>

enum class DisplayType {
  COMMON_CATHODE,
  COMMON_ANODE
};

// Private pin states based on display type
namespace PinState {
  static bool segmentOn;
  static bool segmentOff;
  static bool digitOn;
  static bool digitOff;
  
  void setDisplayType(DisplayType type) {
    if (type == DisplayType::COMMON_CATHODE) {
      segmentOn = HIGH;
      segmentOff = LOW;
      digitOn = LOW;
      digitOff = HIGH;
    } else { // COMMON_ANODE
      segmentOn = LOW;
      segmentOff = HIGH;
      digitOn = HIGH;
      digitOff = LOW;
    }
  }
}

// Forward declaration for runStartupAnimation
bool runStartupAnimation(int digit, unsigned short anim_delay_millis = 50);

// Function to initialize the display
void initDisplay(DisplayType type = DisplayType::COMMON_CATHODE, bool play_animation = true);

// Physical pin order from wiring:
// p0=GPS RX, p1=UART TX (not used), p2=A, p3=E, p4=D, p5=F, p6=DP, p7=D4
// p8=G, p9=C, p10=D2, p11=D1, p12=D3, p13=B

// Private pin mappings
namespace DisplayPins {
  // D4 G C DP D E B D3 D2 F  A  D1
  // 2  3 4 5  6 7 8 9  10 11 12 13
  const int segments[8] = {12, 8, 4, 6, 7, 11, 3, 5}; // A, B, C, D, E, F, G, DP
  const int digits[4] = {13, 10, 9, 2};               // D1, D2, D3, D4
}

// Common cathode display (segments HIGH = on, digits LOW = on)
// 7-segment bitmask: 0bABCDEFG. -> bit 0-7 (MSB = A, LSB = DP)
// so as a bitmask it looks like 0b.GFEDCBA
// Segments: A=top, B=top-right, C=bottom-right, D=bottom, E=bottom-left,
// F=top-left, G=middle

// Invalid characters / characters with no good expression
const byte INVALID = 0b00000010;

// Numbers 0-9
const byte DIGIT_1 = 0b01100000;
const byte DIGIT_2 = 0b11011010;
const byte DIGIT_3 = 0b11110010;
const byte DIGIT_4 = 0b01100110;
const byte DIGIT_5 = 0b10110110;
const byte DIGIT_6 = 0b10111110;
const byte DIGIT_7 = 0b11100000;
const byte DIGIT_8 = 0b11111110;
const byte DIGIT_9 = 0b11110110;
const byte DIGIT_0 = 0b11111100;

const byte digitPatterns[10] = {
  DIGIT_1, DIGIT_2, DIGIT_3, DIGIT_4,
  DIGIT_5, DIGIT_6, DIGIT_7, DIGIT_8, DIGIT_9, DIGIT_0
};

// Letters A-Z (best approximations on 7-segment)
// Pattern format: ABCDEFG.DP (bit 7-0)
const byte LETTER_A = 0b11101110; // A
const byte LETTER_B = 0b00111110; // b
const byte LETTER_C = 0b00011010; // c
const byte LETTER_D = 0b01111010; // d
const byte LETTER_E = 0b10011110; // E
const byte LETTER_F = 0b10001110; // F
const byte LETTER_G = 0b11110110; // g (same as 9)
const byte LETTER_H = 0b00101110; // h
const byte LETTER_I = 0b00001100;
const byte LETTER_J = 0b01111000; // J
// No good K
const byte LETTER_L = 0b00011100;
// No good M
const byte LETTER_N = 0b00101010; // lowercase n
const byte LETTER_O = 0b00111010; // o
const byte LETTER_P = 0b11001110; // P
const byte LETTER_Q = 0b11100110; // q
const byte LETTER_R = 0b00001010; // r
const byte LETTER_S = 0b10110110; // S (same as 5)
const byte LETTER_T = 0b00011110; // t
const byte LETTER_U = 0b00111000; // u
// No good V
// No good W
// No good X
const byte LETTER_Y = 0b01110110; // y
const byte LETTER_Z = 0b11011010; // Z (same as 2)

// Special characters
const byte BLANK = 0b00000000;     // All segments off
const byte DASH = 0b00000010;      // middle bar
const byte UNDERSCORE = 0b00010000; // bottom bar
const byte DEGREE = 0b11100110;    // degree
const byte DOT = 0b00000001;       // decimal point

enum class SevenSeg {
    ONE,
    TWO,
    THREE, 
    FOUR, 
    FIVE,
    SIX, 
    SEVEN, 
    EIGHT, 
    NINE,
    ZERO,
    A,
    B,
    C,
    D,
    E,
    F,
    G,
    H, 
    I, 
    J,
    K,
    L,
    M,
    N, 
    O, 
    P, 
    Q, 
    R,
    S, 
    T, 
    U, 
    V,
    W,
    X,
    Y,
    Z,
    BLANK, 
    DASH, 
    UNDERSCORE, 
    DEGREE,
    DOT,
    COUNT  // Always last, for iteration
};

// Get byte pattern for a SevenSeg enum value
byte getPatternByte(SevenSeg pattern) {
    switch (pattern) {
        case SevenSeg::ONE: return DIGIT_1;
        case SevenSeg::TWO: return DIGIT_2;
        case SevenSeg::THREE: return DIGIT_3;
        case SevenSeg::FOUR: return DIGIT_4;
        case SevenSeg::FIVE: return DIGIT_5;
        case SevenSeg::SIX: return DIGIT_6;
        case SevenSeg::SEVEN: return DIGIT_7;
        case SevenSeg::EIGHT: return DIGIT_8;
        case SevenSeg::NINE: return DIGIT_9;
        case SevenSeg::ZERO: return DIGIT_0;

        case SevenSeg::A: return LETTER_A;
        case SevenSeg::B: return LETTER_B;
        case SevenSeg::C: return LETTER_C;
        case SevenSeg::D: return LETTER_D;
        case SevenSeg::E: return LETTER_E;
        case SevenSeg::F: return LETTER_F;
        case SevenSeg::G: return LETTER_G;
        case SevenSeg::H: return LETTER_H;
        case SevenSeg::I: return LETTER_I;
        case SevenSeg::J: return LETTER_J;
        case SevenSeg::K: return INVALID;
        case SevenSeg::L: return LETTER_L;
        case SevenSeg::M: return INVALID;
        case SevenSeg::N: return LETTER_N;
        case SevenSeg::O: return LETTER_O;
        case SevenSeg::P: return LETTER_P;
        case SevenSeg::Q: return LETTER_Q;
        case SevenSeg::R: return LETTER_R;
        case SevenSeg::S: return LETTER_S;
        case SevenSeg::T: return LETTER_T;
        case SevenSeg::U: return LETTER_U;
        case SevenSeg::V: return INVALID;
        case SevenSeg::W: return INVALID;
        case SevenSeg::X: return INVALID;
        case SevenSeg::Y: return LETTER_Y;
        case SevenSeg::Z: return LETTER_Z;

        case SevenSeg::BLANK: return BLANK;
        case SevenSeg::DASH: return DASH;
        case SevenSeg::UNDERSCORE: return UNDERSCORE;
        case SevenSeg::DEGREE: return DEGREE;

        default: return BLANK;
    }
}

// Get all patterns in order for diagnostic cycling
const SevenSeg allPatternsArray[40] = {
    SevenSeg::ONE, SevenSeg::TWO, SevenSeg::THREE, SevenSeg::FOUR,
    SevenSeg::FIVE, SevenSeg::SIX, SevenSeg::SEVEN, SevenSeg::EIGHT, SevenSeg::NINE,
    SevenSeg::ZERO, 
    SevenSeg::A, SevenSeg::B, SevenSeg::C, SevenSeg::D, SevenSeg::E, SevenSeg::F,
    SevenSeg::G, SevenSeg::H, SevenSeg::I, SevenSeg::J, SevenSeg::K, SevenSeg::L,
    SevenSeg::M, SevenSeg::N, SevenSeg::O, SevenSeg::P, SevenSeg::Q, SevenSeg::R,
    SevenSeg::S, SevenSeg::T, SevenSeg::U, SevenSeg::V, SevenSeg::W, SevenSeg::X,
    SevenSeg::Y, SevenSeg::Z,
    SevenSeg::BLANK, SevenSeg::DASH, SevenSeg::UNDERSCORE, SevenSeg::DEGREE, SevenSeg::DOT
};

SevenSeg* getAllPatterns() {
    return const_cast<SevenSeg*>(allPatternsArray);
}

size_t getAllPatternsSize() {
    return 40;
}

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
      // case 'K': return LETTER_K;
      case 'L': return LETTER_L;
      // case 'M': return LETTER_M;
      case 'N': return LETTER_N;
      case 'O': return LETTER_O;
      case 'P': return LETTER_P;
      case 'Q': return LETTER_Q;
      case 'R': return LETTER_R;
      case 'S': return LETTER_S;
      case 'T': return LETTER_T;
      case 'U': return LETTER_U;
      // case 'V': return LETTER_V;
      // case 'W': return LETTER_W;
      // case 'X': return LETTER_X;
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
  // if (c == '°') return DEGREE; // TODO: implement degree symbol
  return BLANK;
}

// Initialize display pins
void initDisplay(DisplayType type = DisplayType::COMMON_CATHODE, bool play_animation = true) {
  // Set the display type and update pin states
  PinState::setDisplayType(type);
  
  // Set all digit pins as outputs and turn them off
  for (int i = 0; i < 4; i++) {
    pinMode(DisplayPins::digits[i], OUTPUT);
    digitalWrite(DisplayPins::digits[i], PinState::digitOff);
  }
  
  // Set all segment pins as outputs and turn them off
  for (int i = 0; i < 8; i++) {
    pinMode(DisplayPins::segments[i], OUTPUT);
    digitalWrite(DisplayPins::segments[i], PinState::segmentOff);
  }
  if (play_animation) {
    for (int i = 0; i < 4; i++) {
      runStartupAnimation(i);
    }
  }
}

void showDigit(int digitIndex, byte pattern, bool decimalPoint = false) {
  // Turn all digits off
  for (int i = 0; i < 4; i++) {
    digitalWrite(DisplayPins::digits[i], PinState::digitOff);
  }
  
  // Set segments A-G
  for (int i = 0; i < 7; i++) {
    bool segmentState = bitRead(pattern, 7 - i) ? PinState::segmentOn : PinState::segmentOff;
    digitalWrite(DisplayPins::segments[i], segmentState);
  }
  
  // Set DP
  digitalWrite(DisplayPins::segments[7], decimalPoint ? PinState::segmentOn : PinState::segmentOff);
  
  // Turn on this digit
  digitalWrite(DisplayPins::digits[digitIndex], PinState::digitOn);
}

// Run startup animation - returns true when complete
bool runStartupAnimation(int digit, unsigned short anim_delay_millis) {
  for (int segment = 0; segment < 8; segment++) {
    byte pattern = 1 << segment;
    showDigit(digit, pattern);
    delay(anim_delay_millis);
  }

  showDigit(digit, 0, true);
  delay(anim_delay_millis);
  showDigit(digit, 0, false);
  return true; // Animation complete
}

#endif
