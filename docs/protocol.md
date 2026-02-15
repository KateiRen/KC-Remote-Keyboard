# KC85/3 and KC85/4 Keyboard Protocol (Status: Needs Measurement)

This document is a working template and measurement plan. No verified primary sources were available in this workspace, so all electrical and protocol specifics are marked as TBD. Replace each TBD with verified values from measurements or trusted documents.

## A) Electrical Properties of the Keyboard Port

### Power
- Supply voltage: TBD (measure on keyboard connector)
- Max voltage observed: TBD
- Idle current: TBD

### Signal Levels
- High level (idle): TBD V
- Low level (active): TBD V
- Input type: TBD (likely open-collector line on the keyboard side)

### Pullup/Pulldown Structure
- Internal pullup: TBD (measure with DMM, keyboard disconnected)
- Pulldown: TBD

### Signal Shape
- Line type: TBD (open-collector? current modulation? push-pull?)
- Recommended termination: TBD

### Connector and Pinout
- Connector type: TBD
- Pinout: TBD (sketch or photo recommended)

### KC85/3 vs KC85/4
- Electrical differences: TBD
- Protocol differences: TBD

## B) Protocol Analysis

### Idle State
- Idle level: TBD
- Line behavior when no key is pressed: TBD

### Frame Structure
- Start sequence: TBD
- Bit encoding: TBD (pulse width, pulse distance, Manchester, etc.)
- Bit duration: TBD us
- Bits per frame: TBD
- Parity: TBD
- Key release codes: TBD
- Repeat rate for held keys: TBD

### Matrix or Keycodes
- Encoding type: TBD (matrix scan codes vs direct keycodes)

## Measurement Strategy (If No Documentation Exists)

### Instruments
- Logic analyzer with at least 1 MHz sample rate (5-10 MHz preferred)
- Oscilloscope for voltage and edge integrity
- Multimeter for idle voltage and pullup resistance

### Steps
1. Measure idle voltage at the keyboard signal pin with keyboard disconnected.
2. Measure idle voltage with keyboard connected and powered.
3. Capture a single key press and release at high sample rate.
4. Capture repeated key press (hold a key) and measure repeat cadence.
5. Capture multiple distinct keys to determine encoding.
6. If possible, capture the keyboard cable while connected to a real KC85/4.

### What to Record
- Edge timing and pulse widths in microseconds
- Number of pulses per key press
- Polarity (active-low or active-high)
- Any preamble or start condition

## Provisional Table (Replace with Verified Values)

This table is a placeholder. Replace codes and pulse sequences after measurement.

| Key | Code (hex) | Binary | Pulse Sequence |
|-----|------------|--------|----------------|
| A   | TBD        | TBD    | TBD            |
| B   | TBD        | TBD    | TBD            |
| C   | TBD        | TBD    | TBD            |
| D   | TBD        | TBD    | TBD            |
| E   | TBD        | TBD    | TBD            |
| F   | TBD        | TBD    | TBD            |
| G   | TBD        | TBD    | TBD            |
| H   | TBD        | TBD    | TBD            |
| I   | TBD        | TBD    | TBD            |
| J   | TBD        | TBD    | TBD            |
| K   | TBD        | TBD    | TBD            |
| L   | TBD        | TBD    | TBD            |
| M   | TBD        | TBD    | TBD            |
| N   | TBD        | TBD    | TBD            |
| O   | TBD        | TBD    | TBD            |
| P   | TBD        | TBD    | TBD            |
| Q   | TBD        | TBD    | TBD            |
| R   | TBD        | TBD    | TBD            |
| S   | TBD        | TBD    | TBD            |
| T   | TBD        | TBD    | TBD            |
| U   | TBD        | TBD    | TBD            |
| V   | TBD        | TBD    | TBD            |
| W   | TBD        | TBD    | TBD            |
| X   | TBD        | TBD    | TBD            |
| Y   | TBD        | TBD    | TBD            |
| Z   | TBD        | TBD    | TBD            |
| 0   | TBD        | TBD    | TBD            |
| 1   | TBD        | TBD    | TBD            |
| 2   | TBD        | TBD    | TBD            |
| 3   | TBD        | TBD    | TBD            |
| 4   | TBD        | TBD    | TBD            |
| 5   | TBD        | TBD    | TBD            |
| 6   | TBD        | TBD    | TBD            |
| 7   | TBD        | TBD    | TBD            |
| 8   | TBD        | TBD    | TBD            |
| 9   | TBD        | TBD    | TBD            |
| Enter | TBD      | TBD    | TBD            |
| Space | TBD      | TBD    | TBD            |
| Shift | TBD      | TBD    | TBD            |
| Ctrl  | TBD      | TBD    | TBD            |

## Notes and Assumptions
- No unverified timing values are provided in this version.
- Replace all TBD items with measurements or reliable documentation.
- Keep a record of source URLs, photos, and captures for traceability.
