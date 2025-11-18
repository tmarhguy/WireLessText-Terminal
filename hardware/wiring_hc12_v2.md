# Wiring Instructions - HC-12 v2

[![Hardware](https://img.shields.io/badge/Hardware-Wiring-green.svg)](wiring_hc12_v2.md) [![HC-12](https://img.shields.io/badge/Version-HC--12%20v2-blue.svg)](wiring_hc12_v2.md) [![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/) [![RF](https://img.shields.io/badge/RF-433MHz-purple.svg)](wiring_hc12_v2.md)

> **Step-by-step wiring instructions for building the HC-12 v2 WireLessText Terminal**

This document provides step-by-step wiring instructions for building the HC-12 v2 WireLessText Terminal.

---

## Components Required

See `bom.md` for complete bill of materials.

For one complete node, you need:
- 1× Arduino Uno or Nano (5V)
- 1× 16×2 Character LCD (HD44780 compatible)
- 1× 4×3 Matrix Keypad
- 1× 10kΩ potentiometer (for LCD contrast)
- 1× HC-12 433 MHz RF transceiver module
- 2× Resistors for voltage divider (2.2kΩ and 3.3kΩ, or use logic level converter)
- Jumper wires, breadboard, power supply
- Antenna for HC-12 (usually included or wire antenna)

## LCD Wiring (16×2 Character Display)

The LCD wiring is similar to IR v1, but uses different pins because pins 2-3 are used for HC-12.

### Connections

| LCD Pin | Arduino Pin | Function | Notes |
|---------|-------------|----------|-------|
| 1 (VSS) | GND         | Ground   | Common ground |
| 2 (VDD) | 5V          | Power    | 5V supply |
| 3 (V0)  | Pot wiper   | Contrast | Potentiometer between 5V and GND |
| 4 (RS)  | D4          | Register Select | Data/Command |
| 5 (R/W) | GND         | Write mode | Grounded (write only) |
| 6 (EN)  | D5          | Enable   | Clock signal |
| 7-10    | —           | Unused   | Not connected (4-bit mode) |
| 11 (D4) | D6          | Data bit 4 | Lower nibble |
| 12 (D5) | D7          | Data bit 5 | Lower nibble |
| 13 (D6) | D8          | Data bit 6 | Lower nibble |
| 14 (D7) | D9          | Data bit 7 | Lower nibble |
| 15 (A)  | 5V (optional) | Backlight anode | If backlight enabled |
| 16 (K)  | GND (optional) | Backlight cathode | If backlight enabled |

**Note**: LCD pins are shifted from IR v1 (4-9 instead of 2-7) to avoid conflict with HC-12.

### LCD Contrast Potentiometer

Same as IR v1: 10kΩ potentiometer between 5V and GND, wiper to LCD pin 3 (V0).

## Keypad Wiring (4×3 Matrix)

Identical to IR v1:

**Row Connections**:
| Keypad Row | Arduino Pin |
|------------|-------------|
| Row 0      | A0          |
| Row 1      | A1          |
| Row 2      | A3          |
| Row 3      | A4          |

**Column Connections**:
| Keypad Column | Arduino Pin |
|---------------|-------------|
| Column 0      | D10         |
| Column 1      | D11         |
| Column 2      | D12         |

See `wiring_ir_v1.md` for detailed keypad wiring instructions.

## HC-12 Module Wiring

**CRITICAL**: HC-12 operates at 3.3V logic levels, while Arduino outputs 5V. A voltage divider is required on the RX line.

### Connections

| HC-12 Pin | Arduino Connection | Notes |
|-----------|-------------------|-------|
| VCC       | 5V                | Power supply (HC-12 accepts 5V input) |
| GND       | GND               | Common ground |
| TX        | D2 (via direct connection) | HC-12 TX → Arduino RX (SoftwareSerial RX). HC-12 outputs 3.3V, which is safe for most Arduino inputs. |
| RX        | D3 (via voltage divider) | Arduino TX → Voltage divider → HC-12 RX. **Must step down 5V to 3.3V**. |
| SET       | Unconnected       | Leave floating (default mode, 9600 baud) |

### Voltage Divider for HC-12 RX

The HC-12 RX pin must receive 3.3V logic levels. Arduino D3 outputs 5V, so we need a voltage divider:

```
Arduino D3 (5V) ──┬── 2.2kΩ resistor ──┬── HC-12 RX (3.3V)
                  │                     │
                  └── 3.3kΩ resistor ──┴── GND
```

**Resistor Values**:
- R1 (top): 2.2 kΩ
- R2 (bottom): 3.3 kΩ
- Output voltage ≈ 5V × (3.3k / (2.2k + 3.3k)) ≈ 3.0V (safe for 3.3V input)

**Alternative Values**:
- 1.5 kΩ + 2.2 kΩ ≈ 3.0V
- 1.8 kΩ + 2.7 kΩ ≈ 3.0V
- 10 kΩ + 15 kΩ ≈ 3.0V (higher resistance, less current)

### Alternative: Logic Level Converter

Instead of a voltage divider, you can use a dedicated logic level converter module:
- SparkFun Logic Level Converter (Bi-Directional)
- Adafruit 4-Channel Logic Level Converter

**Connection with Logic Level Converter**:
- Arduino D3 → LV1 (Low Voltage side, 5V)
- HV1 (High Voltage side, 3.3V) → HC-12 RX
- LV connected to 5V and GND
- HV connected to 3.3V (from regulator) and GND

**Benefits**: More reliable, bidirectional, handles higher speeds.

### HC-12 Module Pinout

Typical HC-12 module pinout (top view, pins facing you):

```
┌─────────────┐
│             │
│   HC-12     │
│             │
│  [Antenna]  │
│             │
└─────────────┘
  │  │  │  │  │
  1  2  3  4  5

Pin 1: VCC
Pin 2: GND
Pin 3: TX
Pin 4: RX
Pin 5: SET
```

**Verify with module datasheet**: Pinouts can vary by manufacturer.

### Antenna Connection

- HC-12 modules typically have a built-in wire antenna or SMA connector
- If using wire antenna: Connect ~17.3 cm wire (quarter-wave for 433 MHz) to antenna pad
- **Important**: Antenna greatly increases range; without antenna, range is very limited (< 1 m)

## Complete Wiring Diagram

> 📸 **Photo Placeholder**: Fritzing or breadboard view of complete HC-12 v2 node wiring with voltage divider
> 📸 **Photo Placeholder**: Close-up photo of voltage divider circuit on breadboard

```
                    Arduino Uno/Nano
                    ┌─────────────┐
                    │             │
        5V ────────►│ 5V          │
        GND ───────►│ GND         │
                    │             │
    LCD RS ────────►│ D4          │
    LCD EN ────────►│ D5          │
    LCD D4 ────────►│ D6          │
    LCD D5 ────────►│ D7          │
    LCD D6 ────────►│ D8          │
    LCD D7 ────────►│ D9          │
                    │             │
   Keypad R0 ──────►│ A0          │
   Keypad R1 ──────►│ A1          │
   Keypad R2 ──────►│ A3          │
   Keypad R3 ──────►│ A4          │
   Keypad C0 ──────►│ D10         │
   Keypad C1 ──────►│ D11         │
   Keypad C2 ──────►│ D12         │
                    │             │
  HC-12 TX ────────►│ D2          │ (SoftwareSerial RX)
  HC-12 RX ────────►│ D3 (via VD) │ (SoftwareSerial TX)
                    │             │
                    └─────────────┘
                          │
                          │ Voltage Divider
                          ▼
                   ┌──────────────┐
                   │  2.2kΩ       │
                   │    │         │
                   │    └─── 3.3V ──► HC-12 RX
                   │    │         │
                   │  3.3kΩ       │
                   │    │         │
                   └────┴─────────┘
                          │
                         GND
```

**Note**: HC-12 VCC connects to 5V, GND to GND (not shown in diagram above).

## Voltage Divider Breadboard Layout

```
       Arduino D3
            │
            │
      ┌─────┴─────┐
      │           │
    [2.2kΩ]    [3.3kΩ]
      │           │
      │      ┌────┴────┐
      │      │         │
      └──────┼── 3.3V  │
             │    │    │
          HC-12  GND   │
           RX          │
                       │
                    [Power]
```

## Power Supply

- **USB Power**: Arduino powered via USB cable (5V, 500 mA limit)
- **External Power**: 7-12V DC adapter via barrel jack (recommended for HC-12 stability)

**Current Draw Estimate**:
- Arduino: ~50 mA
- LCD: ~2 mA (backlight off) or ~100 mA (backlight on)
- Keypad: Negligible (< 1 mA)
- HC-12: 
  - ~2 μA in sleep mode (not used in current code)
  - ~16 mA during reception
  - ~20-80 mA during transmission (depends on power setting)

**Total**: ~100-200 mA typical (with LCD backlight off, HC-12 receiving/idle)

**Note**: HC-12 power consumption is higher during transmission. Ensure power supply can handle peak current.

## HC-12 Configuration (Optional)

By default, HC-12 operates at:
- Baud rate: 9600
- Channel: 001 (433.4 MHz)
- Power: FU3 (100 mW, higher power setting)

To change settings, connect HC-12 SET pin to GND and send AT commands via serial. See HC-12 datasheet for AT command reference.

**Current implementation**: SET pin is unconnected (default mode), so no configuration needed.

## Testing

> 📸 **Photo Placeholder**: LCD showing initial "Edit:_" status after power-on

1. **LCD Test**: Same as IR v1. Power on, adjust contrast, verify display works.

2. **Keypad Test**: Press keys, verify characters appear in preview position.

3. **HC-12 Serial Test**:
   - Upload firmware to both Arduinos
   - Open Serial Monitor on one Arduino (if Serial.print debug enabled)
   - Type on keypad, verify bytes appear in Serial Monitor (if debugging enabled)

4. **End-to-End Test**:
   - Power both nodes
   - Place within 10-50 meters (indoor) or 100-1000 meters (outdoor, with antennas)
   - Type on Node A, verify message appears on Node B LCD
   - Type on Node B, verify message appears on Node A LCD (bidirectional)
   > 🎥 **Video Placeholder**: Bidirectional demo showing typing on Node A appearing on Node B, then typing on Node B appearing on Node A simultaneously

## Troubleshooting

**LCD shows nothing**:
- Same as IR v1 troubleshooting
- Verify LCD pins are 4-9 (not 2-7 as in IR v1)

**Keypad doesn't respond**:
- Same as IR v1 troubleshooting

**HC-12 not receiving/transmitting**:

1. **Voltage Divider**:
   - Verify voltage divider is correct (measure voltage at HC-12 RX: should be ~3.0-3.3V when Arduino TX is HIGH)
   - Check resistor values
   - Verify connections (HC-12 RX should see divided voltage, not 5V directly)

2. **Baud Rate**:
   - Verify HC-12 is at 9600 baud (default)
   - Check firmware uses `HC12.begin(9600)`

3. **Antenna**:
   - Ensure antenna is connected (wire antenna or SMA connector)
   - Without antenna, range is < 1 m

4. **Range**:
   - HC-12 range depends on obstacles, interference, antenna
   - Start with short distance (< 10 m) for testing
   - Increase distance gradually

5. **Interference**:
   - Other 433 MHz devices (garage doors, wireless sensors) may interfere
   - Try different channel (requires AT commands)

6. **Power Supply**:
   - HC-12 draws more current during transmission
   - Verify power supply can handle peak current (~80 mA)
   - Use external power supply if USB power is insufficient

**Message not received**:
- Verify both Arduinos powered
- Check HC-12 modules have antennas
- Verify voltage divider is working (measure with multimeter)
- Try shorter distance for testing
- Enable Serial debug to see if bytes are being received (even if invalid)

**One-way communication**:
- HC-12 should be bidirectional
- Check voltage divider on both nodes
- Verify both nodes use same baud rate
- Check antenna on both modules

## Safety Notes

- HC-12 operates in 433 MHz ISM band (legal in most countries, check local regulations)
- Do not exceed Arduino pin current limits
- Ensure proper grounding between all components
- Voltage divider must be correct; 5V directly into HC-12 RX can damage module
- Antenna improves range but also increases interference with other 433 MHz devices

## Range Expectations

Typical HC-12 range (with antennas):
- **Indoor**: 10-50 meters (walls, obstacles reduce range)
- **Outdoor (open field)**: 100-1000 meters (depends on power setting, antenna, environment)
- **Without antenna**: < 1 meter (very limited)

**Note**: Actual range varies significantly based on environment, obstacles, interference, antenna quality, and power settings. These are estimates based on typical configurations.

