# Fairlane GPS Speedometer

A GPS-based digital speedometer using Arduino Uno and a 4-digit 7-segment display.

## Features

- **Real-time speed display** from GPS (mph)
- **Multiple display modes:**
  - Mode 1: Current speed
  - Mode 2: Maximum speed (high water mark)
  - Mode 3: Satellite count
- **GPS lock indicator** via decimal point (blinking while searching, solid when locked)
- **Mode indicators** via decimal points on data digits
- **Startup animation** displays "PHIL" on boot
- **Complete alphanumeric support** for 7-segment display (A-Z, 0-9, special chars)

## Hardware

### Components
- Arduino Uno (ATmega328P)
- GPS module (UART, 9600 baud) on pin 0 (RX)
- 4-digit 7-segment display (common cathode)
- Momentary push button on pin A0
- Mini breadboard prototyping shield

### Pin Mapping

**7-Segment Display:**
- p2 → Segment A (top)
- p13 → Segment B (top-right)
- p9 → Segment C (bottom-right)
- p4 → Segment D (bottom)
- p3 → Segment E (bottom-left)
- p5 → Segment F (top-left)
- p8 → Segment G (middle)
- p6 → Segment DP (decimal point)

**Digit Control:**
- p11 → Digit 1 (leftmost)
- p10 → Digit 2
- p12 → Digit 3
- p7 → Digit 4 (rightmost)

**Other:**
- p0 → GPS RX
- p1 → UART TX (reserved for serial, not used for display)
- A0 → Mode button (with internal pullup)

## Software Architecture

### File Structure
```
src/
├── main.cpp                 # Entry point
├── seven_seg.h              # 7-segment display library
├── speedometer.h            # GPS speedometer logic
└── display_diagnostic.h     # Display test (0-9, A-Z)
```

### Display Library (`seven_seg.h`)
- Complete alphanumeric patterns (0-9, A-Z, special characters)
- Character mapping functions `getPattern(char)` and `getPatternByte(SevenSegPattern)`
- Comprehensive pattern system with `SevenSegPattern` enum
- Pin abstraction via `DisplayPins` namespace
- Common cathode multiplexing with precise timing
- PHIL startup animation with individual segment control
- Diagnostic pattern cycling for testing

### Speedometer Modes
- **Mode 0 (Test):** PHIL animation → auto-advance to Mode 1
- **Mode 1:** Current speed with rightmost DP indicator
- **Mode 2:** Max speed with middle-right DP indicator
- **Mode 3:** Satellite count with middle-left DP indicator

### GPS Status Indicator (Leftmost DP)
- **Off:** No GPS signal
- **Blinking (2Hz):** Searching for lock
- **Solid:** GPS locked with valid data

## Building & Uploading

### Prerequisites
- [PlatformIO](https://platformio.org/)
- USB cable for Arduino

### Build
```bash
pio run
```

### Upload
```bash
pio run --target upload
```

### Serial Monitor
```bash
pio device monitor -b 9600
```

## Usage

1. **Power on** - displays "PHIL" animation for 2 seconds
2. **Auto-enters Mode 1** - shows current speed
3. **Press button** to cycle through modes (1 → 2 → 3 → 1...)
4. **Wait for GPS lock** - leftmost DP will stop blinking when locked
5. **Drive/move** - speed updates in real-time

## Diagnostics

### Display Test
Switch to `display_diagnostic.h` in `main.cpp` to run:
- Cycles 0→1→2→...→9→A→B→...→Z→(DP flash)→repeat
- Useful for verifying segment wiring
- Shows all available alphanumeric patterns

## Notes

- **Pin 1 conflict:** Pin 1 is UART TX and can't be reliably used for display. Segment F is mapped to pin 5 instead.
- **Common cathode:** Segments are active HIGH, digits are active LOW
- **GPS cold start:** First lock may take 30-120 seconds outdoors
- **Mode persistence:** Max speed resets when entering Mode 2

## License

MIT License - see LICENSE file for details
