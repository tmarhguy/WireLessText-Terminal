# Wiring Instructions - IR v1

[![Hardware](https://img.shields.io/badge/Hardware-Wiring-green.svg)](wiring_ir_v1.md) [![IR](https://img.shields.io/badge/Version-IR%20v1-orange.svg)](wiring_ir_v1.md) [![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)

> **Step-by-step wiring instructions for building the IR v1 WireLessText Terminal**

This document provides step-by-step wiring instructions for building the IR v1 WireLessText Terminal.

---

## Components Required

See `bom.md` for complete bill of materials.

For one complete node (sender or receiver), you need:
- 1× Arduino Uno or Nano (5V)
- 1× 16×2 Character LCD (HD44780 compatible)
- 1× 4×3 Matrix Keypad
- 1× 10kΩ potentiometer (for LCD contrast)
- 1× IR LED + 220Ω resistor (sender only)
- 1× IR receiver module (VS1838B or similar) (receiver only)
- Jumper wires, breadboard, power supply

## LCD Wiring (16×2 Character Display)

The LCD uses 4-bit mode (8 data pins reduced to 4 for efficiency).

### Connections

| LCD Pin | Arduino Pin | Function | Notes |
|---------|-------------|----------|-------|
| 1 (VSS) | GND         | Ground   | Common ground |
| 2 (VDD) | 5V          | Power    | 5V supply |
| 3 (V0)  | Pot wiper   | Contrast | Potentiometer between 5V and GND |
| 4 (RS)  | D2          | Register Select | Data/Command |
| 5 (R/W) | GND         | Write mode | Grounded (write only) |
| 6 (EN)  | D3          | Enable   | Clock signal |
| 7-10    | —           | Unused   | Not connected (4-bit mode) |
| 11 (D4) | D4          | Data bit 4 | Lower nibble |
| 12 (D5) | D5          | Data bit 5 | Lower nibble |
| 13 (D6) | D6          | Data bit 6 | Lower nibble |
| 14 (D7) | D7          | Data bit 7 | Lower nibble |
| 15 (A)  | 5V (optional) | Backlight anode | If backlight enabled |
| 16 (K)  | GND (optional) | Backlight cathode | If backlight enabled |

### LCD Contrast Potentiometer

Connect a 10kΩ potentiometer:
- One end → 5V
- Other end → GND
- Wiper (center) → LCD pin 3 (V0)

Adjust potentiometer until characters are clearly visible.

### LCD Pinout Reference

```
LCD (Top view, pins facing you):
┌─────────────────────────┐
│ 1  2  3  4  5  6  7  8  │
│ 9 10 11 12 13 14 15 16  │
└─────────────────────────┘
```

Most LCDs have 16 pins in a row. Pin 1 is usually marked with a dot or is the leftmost pin.

## Keypad Wiring (4×3 Matrix)

The keypad is a matrix of 4 rows and 3 columns. Rows are scanned as inputs with pullups, columns are driven as outputs.

### Connections

**Row Connections** (Arduino analog inputs with pullup):
| Keypad Row | Arduino Pin | Notes |
|------------|-------------|-------|
| Row 0      | A0          | Input with pullup |
| Row 1      | A1          | Input with pullup |
| Row 2      | A3          | Input with pullup |
| Row 3      | A4          | Input with pullup |

**Column Connections** (Arduino digital outputs):
| Keypad Column | Arduino Pin | Notes |
|---------------|-------------|-------|
| Column 0      | D10         | Output, driven LOW during scan |
| Column 1      | D11         | Output, driven LOW during scan |
| Column 2      | D12         | Output, driven LOW during scan |

### Keypad Pin Layout

Most 4×3 keypads have 7 pins:
- Pin 1: Row 0
- Pin 2: Row 1
- Pin 3: Row 2
- Pin 4: Row 3
- Pin 5: Column 0
- Pin 6: Column 1
- Pin 7: Column 2

**Note**: Keypad pinouts vary by manufacturer. Use a multimeter in continuity mode to identify rows and columns:
1. Press a key in the first row
2. Find which pins show continuity
3. One pin is the row, the others are columns

### Matrix Scanning Principle

The keypad uses a matrix scanning algorithm:
1. Drive one column LOW (others HIGH)
2. Read all rows (with pullups, HIGH when no key pressed)
3. If a row reads LOW, that key is pressed (completing circuit from column to row)
4. Repeat for each column

## IR Sender Wiring

For the **sender** Arduino:

### IR LED Connection

| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| IR LED anode | D9 → 220Ω resistor → IR LED anode | Current-limiting resistor |
| IR LED cathode | IR LED cathode → GND | Direct ground |

**Resistor Value**: 220Ω is typical, but adjust based on IR LED specifications (usually 20-50 mA forward current). Higher resistance = dimmer but safer.

### IR LED Pinout

IR LEDs typically have:
- **Longer lead**: Anode (positive)
- **Shorter lead**: Cathode (negative)

### Alternative: Multiple IR LEDs

For longer range, you can parallel multiple IR LEDs:
- Arduino D9 → 220Ω resistor → multiple IR LED anodes
- All IR LED cathodes → GND

Ensure total current < Arduino pin limit (~40 mA per pin, ~200 mA total board).

## IR Receiver Wiring

For the **receiver** Arduino:

### IR Receiver Module Connection

| IR Module Pin | Arduino Pin | Notes |
|---------------|-------------|-------|
| OUT            | D9          | Data output (digital) |
| VCC            | 5V          | Power supply |
| GND            | GND         | Common ground |

### IR Receiver Module Pinout

Common modules (VS1838B, TSOP4838):
- **Left pin** (when facing sensor): OUT
- **Center pin**: GND
- **Right pin**: VCC

**Verify with multimeter**: Measure resistance between pins to identify VCC (usually lowest resistance to GND).

## Complete Wiring Diagram

> 📸 **Photo Placeholder**: Fritzing or breadboard view of complete sender node wiring
> 📸 **Photo Placeholder**: Fritzing or breadboard view of complete receiver node wiring

### Sender Node

```
                    Arduino Uno/Nano
                    ┌─────────────┐
                    │             │
        5V ────────►│ 5V          │
        GND ───────►│ GND         │
                    │             │
    LCD RS ────────►│ D2          │
    LCD EN ────────►│ D3          │
    LCD D4 ────────►│ D4          │
    LCD D5 ────────►│ D5          │
    LCD D6 ────────►│ D6          │
    LCD D7 ────────►│ D7          │
                    │             │
   Keypad R0 ──────►│ A0          │
   Keypad R1 ──────►│ A1          │
   Keypad R2 ──────►│ A3          │
   Keypad R3 ──────►│ A4          │
   Keypad C0 ──────►│ D10         │
   Keypad C1 ──────►│ D11         │
   Keypad C2 ──────►│ D12         │
                    │             │
  IR LED (via R) ──►│ D9          │
                    │             │
                    └─────────────┘
```

### Receiver Node

Same as sender, but:
- Replace IR LED with IR receiver module
- IR receiver OUT → D9

## Power Supply

- **USB Power**: Arduino powered via USB cable (5V, 500 mA limit)
- **External Power**: 7-12V DC adapter via barrel jack (recommended for stability)

**Current Draw Estimate**:
- Arduino: ~50 mA
- LCD: ~2 mA (backlight off) or ~100 mA (backlight on)
- Keypad: Negligible (< 1 mA)
- IR LED: ~20-50 mA (during transmission, duty cycle ~1%)
- IR Receiver: ~1-5 mA

**Total**: ~100-150 mA typical (with LCD backlight off)

## Testing

> 📸 **Photo Placeholder**: LCD showing initial "Edit:_" status after power-on

1. **LCD Test**: Power on, adjust contrast potentiometer. LCD should show message line and status line.

2. **Keypad Test**: Press keys, verify characters appear in preview position (column 15).

3. **IR Test** (Sender):
   - Point IR LED at a phone camera (most phone cameras can see IR)
   - Press a key, you should see IR LED flash in camera view

4. **IR Test** (Receiver):
   - Use TV remote or IR sender to test receiver
   - Enable Serial debug in receiver code to see decoded values

5. **End-to-End Test**:
   - Place sender and receiver within 1-2 meters, line of sight
   - Type on sender, verify message appears on receiver LCD
   > 🎥 **Video Placeholder**: End-to-end demo showing typing on sender, character appearing on receiver LCD in real-time

## Troubleshooting

**LCD shows nothing**:
- Check contrast potentiometer
- Verify all data pins (D4-D7) connected correctly
- Verify RS and EN pins connected

**LCD shows garbage**:
- Check baud rate / initialization delay
- Verify power supply is stable (5V)
- Try different contrast setting

**Keypad doesn't respond**:
- Verify row/column connections (use multimeter to map keypad pins)
- Check that columns are driven correctly (oscilloscope or LED test)
- Verify pullup resistors (internal pullups enabled in code)

**IR not working**:
- **Sender**: Verify IR LED polarity, check resistor value, point LED directly at receiver
- **Receiver**: Check module pinout, verify OUT pin connected to D9
- **Range**: IR requires line of sight, try shorter distance (< 2 m)
- **Interference**: Avoid direct sunlight, fluorescent lights, other IR sources

**Message not received**:
- Verify both Arduinos powered
- Check IR LED pointing at receiver (angle matters)
- Verify receiver code validates protocol and address correctly
- Enable Serial debug to see if frames are being decoded (even if invalid)

## Safety Notes

- IR LEDs can emit high-intensity infrared; avoid looking directly into LED
- Do not exceed Arduino pin current limits (40 mA per pin)
- Use appropriate resistor values to limit current through IR LED
- Ensure proper grounding between all components

