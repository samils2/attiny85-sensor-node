# ATtiny85 Sensor Node

A small through-hole PCB built around an ATtiny85 that reads a potentiometer with the on-chip ADC and drives an LED output. I designed it in KiCad as the capstone of a self-directed electronics curriculum covering circuit fundamentals, digital logic, and PCB design workflow.


## Status

- [x] Schematic complete, ERC clean
- [x] PCB layout complete, DRC clean
- [x] Gerbers exported and ready for fabrication (JLCPCB)

<!-- Update this list as the project moves forward. Leave unchecked anything that is not done yet. -->

## Overview

The board has four main parts:

- **Sensor input:** a potentiometer wiper connected to PB3 (ADC3) for analog input
- **Output:** an LED driven by the microcontroller
- **Programming:** a 6-pin ISP header for flashing with a USBasp programmer
- **Power:** a decoupling capacitor, a RESET pull-up resistor, and a power indicator LED

I used through-hole components throughout so the board can be hand-soldered.

## Design Decisions

**Pin conflict between the potentiometer and SCK.** My first layout put the potentiometer wiper on a pin that also serves as SCK for in-system programming, which would have interfered with flashing the chip. I moved the wiper to PB3 so the ADC input and the ISP header no longer share a pin.

**Decoupling capacitor wiring.** While checking the schematic I found wiring errors in my decoupling capacitor connections and corrected them so the capacitor sits across the supply pins as intended.

**RESET pull-up.** I added a pull-up resistor on RESET so the chip does not reset from noise during normal operation.

**Power indicator LED.** I added an LED on the supply rail so I can confirm power with a quick glance before probing.

**Net labels for ISP routing.** I used net labels instead of long wires for the programming header connections to keep the schematic readable.

**Ground pour.** The board has a GND copper pour to give a low-impedance return path and simplify routing.

**Through-hole parts.** Every component is through-hole for easy hand-soldering.

## Bill of Materials

| Part | Notes |
|------|-------|
| ATtiny85-20PU | DIP-8 microcontroller |
| DIP-8 machined-pin socket | Lets the chip be removed and reprogrammed |
| Alpha RD901F-40 potentiometer | Analog input |
| 10 µF electrolytic capacitor | Decoupling Capacitor
| Pin headers | ISP programming header |
| LEDs and resistors | 330, 1k, & 10k Ω |
| USBasp programmer | For flashing (not part of the board) |

## Test Plan

Tests 1–3 are done before programming the chip; tests 4–5 are done with the blink-rate firmware loaded.

1. **GND connectivity check (unpowered):** Continuity-test the GND pin (pin 4) against all other ground points on the board (decoupling capacitor ground leg, ISP header GND pin) to confirm an unbroken ground connection. Also confirm there is no short between VCC and GND.
2. **ISP header connectivity check (unpowered):** Continuity-test each ISP header pin to its ATtiny85 pin (MOSI → PB0/pin 5, MISO → PB1/pin 6, SCK → PB2/pin 7, RESET → PB5/pin 1, VCC → pin 8, GND → pin 4) to confirm the programming header is wired correctly before programming the chip.
3. **VCC voltage check (powered):** With power applied, measure the voltage at the VCC pin (pin 8) relative to GND (pin 4) with a multimeter and confirm it reads 5 V.
4. **LED functional test:** Program the firmware over ISP and confirm the LED blinks, verifying the digital output path and the current-limiting resistor. Optionally, measure the voltage across the 330 Ω resistor to confirm the LED current (I = V / 330 Ω).
5. **ADC functional test:** Sweep the potentiometer through its full range and confirm the blink rate changes smoothly and in one direction (fast at one end, slow at the other). This verifies the wiper → PB3 (ADC3) path and the ADC conversion. Optionally, measure the wiper voltage with a multimeter at each end and at the midpoint.



## Tools

- KiCad (schematic capture, PCB layout, DRC/ERC, Gerber export)
- JLCPCB (fabrication)
- USBasp (in-system programming)
- Multimeter (board testing)

## Author

Samil Sharma, Mechanical Engineering at UIUC (pursuing ECE) | https://www.linkedin.com/in/samil-sharma-a38b2a301/
