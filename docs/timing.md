# Timing and Encoding (Measurement-First)

This file documents the timing model used by the firmware. All constants are placeholders until verified. Replace with measured values.

## RMT Timing Model

The ESP32-S3 RMT peripheral uses a clock divider and ticks. Convert microseconds to ticks:

$$
\text{ticks} = \frac{\text{us} \times 80}{\text{clk\_div}}
$$

Example:
- clk_div = 80
- 1 tick = 1 us

## Placeholder Frame Model (Replace After Measurement)

- Start bit: active-low pulse
- Data bits: LSB-first, active-low pulses
- Inter-frame gap: fixed pause

Placeholder constants in firmware:
- Start pulse low: 400 us (TBD)
- Bit 0 low: 200 us (TBD)
- Bit 1 low: 400 us (TBD)
- Bit period: 800 us (TBD)
- Inter-frame gap: 10 ms (TBD)

## Measurement Checklist
- Confirm polarity (active-low or active-high)
- Confirm start sequence and any preamble
- Determine bit encoding (width or distance)
- Measure exact timing for 0 and 1
- Determine frame length and parity
- Measure repeat rate for held keys

## Update Procedure
1. Capture a single key press with a logic analyzer.
2. Measure low and high durations for all pulses.
3. Determine encoding (width-based or Manchester).
4. Update constants in [src/kc_encoder.cpp](src/kc_encoder.cpp) and retest.
