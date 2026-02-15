# Hardware Design for KC85 Keyboard Emulation

## Safety and Electrical Notes
- The KC keyboard port is not a logic-level UART. Do not connect ESP32-S3 GPIOs directly.
- Use open-collector or optocoupler isolation to avoid driving the line high.
- Confirm the maximum voltage at the port before wiring.

## Why Open-Collector Is Required
- The KC keyboard line is expected to be pulled up internally by the host.
- The keyboard only sinks current to signal a bit (active-low).
- A push-pull output risks forcing the line high and can damage the host or the ESP32-S3.

## NPN Open-Collector Interface (Variant A)

Recommended parts:
- NPN transistor: 2N3904 or BC547
- Base resistor: 4.7k
- Optional diode: 1N4148 for transient suppression (if ringing observed)

ASCII schematic:

                +12V (from KC)
                     |
                    [R internal]
                     |
KC Signal o----------+-----------------------+
                     |                       |
                    C|                      ---
                  NPN                        -
                    E|                       -
                     |                       -
                    GND ---------------------+---- ESP GND

ESP GPIO ----[4.7k]----> Base

Notes:
- The ESP GPIO only drives the base through the resistor.
- The collector is connected to the KC signal line.
- The emitter is connected to GND shared with the KC.
- The ESP never drives the line high. It only sinks current when the transistor is on.

## Optional Optocoupler Variant (Variant B)

Parts:
- PC817 or equivalent
- Series resistor for LED (calculate for target LED current)

Advantages:
- Galvanic isolation protects both systems from ground loops and transients.
- Allows safer experimentation when the host voltage is unknown.

## Recommended Test Order
1. Measure idle voltage on KC signal with the keyboard disconnected.
2. Verify pullup resistance to the supply rail.
3. Connect only ground and verify common reference.
4. Connect open-collector circuit and test with a low-frequency pulse.
5. Verify the signal on a scope before sending real keyframes.
