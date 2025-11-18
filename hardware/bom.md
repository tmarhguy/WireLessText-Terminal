# Bill of Materials (BOM)

[![Hardware](https://img.shields.io/badge/Hardware-BOM-green.svg)](bom.md) [![Components](https://img.shields.io/badge/Components-Parts%20List-blue.svg)](bom.md) [![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)

> **Complete list of components required to build the WireLessText Terminal**

Complete list of components required to build the WireLessText Terminal.

---

## Per Node (One Complete Arduino Unit)

### Core Components

| Qty | Component | Specification | Notes |
|-----|-----------|---------------|-------|
| 1   | Arduino Board | Uno or Nano (5V) | Any Arduino-compatible board with ATmega328P |
| 1   | 16×2 Character LCD | HD44780 compatible | Standard alphanumeric LCD |
| 1   | 4×3 Matrix Keypad | 12-button keypad | Standard matrix keypad |
| 1   | 10 kΩ Potentiometer | Linear taper | For LCD contrast adjustment |

### IR v1 Additional Components (Sender)

| Qty | Component | Specification | Notes |
|-----|-----------|---------------|-------|
| 1   | IR LED | 940 nm, 5 mm | Infrared LED for transmission |
| 1   | Resistor | 220 Ω, 1/4 W | Current-limiting resistor for IR LED |

### IR v1 Additional Components (Receiver)

| Qty | Component | Specification | Notes |
|-----|-----------|---------------|-------|
| 1   | IR Receiver Module | VS1838B, TSOP4838, or similar | 38 kHz demodulating IR receiver |

### HC-12 v2 Additional Components (Per Node)

| Qty | Component | Specification | Notes |
|-----|-----------|---------------|-------|
| 1   | HC-12 RF Module | 433 MHz transceiver | HC-12 wireless serial module |
| 2   | Resistor | 2.2 kΩ, 1/4 W | For voltage divider (R1) |
| 2   | Resistor | 3.3 kΩ, 1/4 W | For voltage divider (R2) |
| 1   | Antenna (optional) | 17.3 cm wire or SMA antenna | Improves range significantly |

**Alternative to voltage divider resistors**: 1× Logic Level Converter module (e.g., SparkFun Bi-Directional Logic Level Converter)

## Complete System Requirements

### IR v1 System (Two Nodes)

- 2× Complete "Core Components" sets
- 1× IR v1 Sender additional components
- 1× IR v1 Receiver additional components

### HC-12 v2 System (Two Nodes)

- 2× Complete "Core Components" sets
- 2× HC-12 v2 additional components sets

## Recommended Suppliers

- **Arduino Boards**: Arduino official store, Adafruit, SparkFun, Amazon, AliExpress
- **LCD Modules**: Adafruit, SparkFun, local electronics stores, AliExpress
- **Keypads**: Adafruit, SparkFun, AliExpress (search "4x3 matrix keypad")
- **IR Components**: Adafruit, SparkFun, DigiKey, Mouser
- **HC-12 Modules**: AliExpress, Banggood, Amazon (search "HC-12 module")
- **Resistors/Capacitors**: Any electronics supplier (DigiKey, Mouser, local stores)

## Estimated Cost (per node, approximate)

| Version | Estimated Cost (USD) | Notes |
|---------|---------------------|-------|
| IR v1 (Sender) | $15-25 | Arduino + LCD + Keypad + IR LED |
| IR v1 (Receiver) | $15-25 | Arduino + LCD + IR receiver |
| HC-12 v2 | $20-30 | Arduino + LCD + Keypad + HC-12 |

**Note**: Prices vary significantly by supplier, location, and quantity. DIY/kit prices may be lower.

## Optional/Recommended Accessories

| Component | Purpose | Notes |
|-----------|---------|-------|
| Breadboard | Prototyping | Makes wiring easier for testing |
| Jumper wires | Connections | Male-to-male, male-to-female, female-to-female |
| USB cable | Arduino programming/power | Type-A to Type-B (Uno) or Micro-USB (Nano) |
| External power supply | Stable operation | 7-12V DC adapter with barrel jack (for Uno) |
| Enclosure | Project housing | Protects components, improves portability |
| SMA antenna (HC-12) | Better range | Replace wire antenna with directional/omnidirectional antenna |

## Component Specifications Details

### Arduino Board

- **Microcontroller**: ATmega328P
- **Operating Voltage**: 5V
- **Input Voltage**: 7-12V (recommended) or 5V (USB)
- **Digital I/O Pins**: 14 (6 provide PWM)
- **Analog Input Pins**: 6 (A0-A5)
- **Flash Memory**: 32 KB (0.5 KB used by bootloader)
- **SRAM**: 2 KB
- **Clock Speed**: 16 MHz

**Compatible boards**: Arduino Uno, Arduino Nano, Elegoo Uno R3, any ATmega328P-based board.

### 16×2 Character LCD

- **Controller**: HD44780 or compatible
- **Display**: 16 characters × 2 lines
- **Interface**: Parallel (4-bit or 8-bit mode)
- **Operating Voltage**: 5V
- **Current Draw**: ~1-2 mA (backlight off), ~20-100 mA (backlight on, varies by model)
- **Character Set**: ASCII printable characters + custom characters

**Common models**: 
- Standard HD44780 16×2 LCD (blue/green/yellow backlight)
- I2C backpack variants (not used in this project, would require different code)

### 4×3 Matrix Keypad

- **Type**: Membrane or mechanical matrix keypad
- **Layout**: 4 rows × 3 columns = 12 keys
- **Keys**: `1 2 3 / 4 5 6 / 7 8 9 / * 0 #`
- **Interface**: 7 pins (4 rows + 3 columns)
- **Operating Voltage**: 5V (via pullups)
- **Current Draw**: Negligible (< 1 mA during scan)

**Note**: Keypad pinouts vary by manufacturer. Use multimeter to map rows/columns.

### IR LED (v1 Sender)

- **Type**: Infrared LED
- **Wavelength**: 940 nm (typical)
- **Forward Voltage**: ~1.2-1.5V
- **Forward Current**: 20-50 mA (typical)
- **Package**: 5 mm round, 3 mm round, or surface mount

**Common part numbers**: 
- Generic 940 nm IR LED (any supplier)
- VSMB2943 (Vishay, high power)
- TSAL6100 (Vishay)

### IR Receiver Module (v1 Receiver)

- **Type**: 38 kHz demodulating IR receiver
- **Carrier Frequency**: 38 kHz
- **Supply Voltage**: 2.7-5.5V (typically 5V)
- **Current Draw**: ~1-5 mA
- **Output**: Digital (active LOW when IR detected)

**Common part numbers**:
- VS1838B
- TSOP4838 (Vishay)
- TSOP38238 (Vishay)
- IRM-3638T

### HC-12 RF Module (v2)

- **Frequency**: 433.4-473.0 MHz (100 channels, default channel 001)
- **Baud Rate**: 1200-115200 (default 9600)
- **Power Supply**: 3.2-5.5V (typically 5V)
- **Current Draw**: 
  - Sleep mode: ~2 μA
  - Reception: ~16 mA
  - Transmission: ~20-80 mA (depends on power setting)
- **Logic Levels**: 3.3V (requires voltage divider for RX)
- **Range**: 100-1000+ meters (depends on antenna, obstacles, power setting)
- **Interface**: UART (TX, RX, SET, VCC, GND)

**Note**: HC-12 modules are commonly available on AliExpress, Banggood, Amazon. Verify pinout matches datasheet.

### Resistors

- **Tolerance**: 5% (standard) or 1% (preferred)
- **Power Rating**: 1/4 W (sufficient for all applications)
- **Package**: Through-hole (axial) or surface mount

**Standard values needed**:
- 220 Ω (IR LED current limiting)
- 2.2 kΩ (voltage divider, HC-12)
- 3.3 kΩ (voltage divider, HC-12)

### Voltage Divider Alternative

Instead of discrete resistors, you can use:
- **Logic Level Converter**: Bi-directional, 4-channel or 8-channel
  - SparkFun Logic Level Converter (BOB-12009)
  - Adafruit 4-Channel I2C-Safe Bi-Directional Logic Level Converter

**Benefits**: More reliable, handles higher speeds, easier wiring.

## Power Supply Options

### Option 1: USB Power
- **Voltage**: 5V
- **Current**: 500 mA (USB 2.0) or 900 mA (USB 3.0)
- **Pros**: Simple, no external adapter needed
- **Cons**: Limited current, may be insufficient for HC-12 transmission

### Option 2: External DC Adapter (Recommended)
- **Voltage**: 7-12V DC (Arduino has onboard regulator)
- **Current**: 500-1000 mA recommended
- **Connector**: 2.1 mm center-positive barrel jack (Arduino Uno)
- **Pros**: More stable, higher current capacity
- **Cons**: Requires wall adapter

### Option 3: Battery Pack
- **Voltage**: 9V battery or 4× AA batteries (6V) via adapter
- **Current**: Varies by battery type
- **Pros**: Portable
- **Cons**: Limited runtime, voltage drops over time

## Tools Required

- **Multimeter**: For continuity testing (keypad mapping), voltage measurement
- **Soldering Iron** (optional): For permanent connections, antenna attachment
- **Breadboard**: For prototyping (recommended)
- **Jumper Wires**: Male-to-male for breadboard, various lengths
- **Wire Strippers**: For preparing wires
- **Arduino IDE**: Software for programming (free download)

## Notes

- All components are standard, off-the-shelf parts
- No custom PCBs required (breadboard-friendly)
- No special tools beyond basic electronics toolkit
- Most components are available from multiple suppliers
- Consider buying spares for frequently used components (resistors, jumper wires)

