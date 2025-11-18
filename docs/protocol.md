# Communication Protocol

[![Documentation](https://img.shields.io/badge/Documentation-Protocol-blue.svg)](protocol.md) [![IR](https://img.shields.io/badge/Protocol-IR%20%7C%20HC--12-orange.svg)](protocol.md) [![NEC](https://img.shields.io/badge/NEC-0xEF00-red.svg)](protocol.md)

> **Complete communication protocol specifications for IR v1 (NEC) and HC-12 v2 (Serial) implementations**

This document describes the wireless communication protocols used in both v1 (IR) and v2 (HC-12) versions of the WireLessText Terminal.

---

## Protocol Overview

Both versions transmit characters one byte at a time:
- **Printable ASCII characters**: Codes 32-126 (space through tilde)
- **Backspace**: Code 0x08 (ASCII BS)

All other byte values are invalid and ignored by receivers.

## IR v1 Protocol (NEC)

### Frame Format

The IR v1 implementation uses the NEC infrared protocol, which is a common consumer IR protocol supported by the `IRremote` library.

**NEC Frame Structure**:
- **Address**: 16-bit value, fixed at `0xEF00` for this project
- **Command**: 8-bit value containing the character code (32-126) or 0x08 (backspace)
- **Repeat**: 8-bit value, unused (always 0 in this implementation)

### Transmission Details

- **Carrier Frequency**: 38 kHz
- **Modulation**: On-Off Keying (OOK) at 38 kHz
- **Protocol**: NEC standard timing
- **Inter-frame Delay**: ~40 ms between frames

### Sender Implementation

```cpp
// Enable 38 kHz carrier
IrSender.enableIROut(38);

// Send NEC frame: address, command (character), repeat (unused)
IrSender.sendNEC(NEC_ADDRESS, (uint8_t)c, 0);

// Small delay between frames
delay(IR_DELAY_MS);  // ~40 ms
```

### Receiver Validation

The receiver performs strict validation before accepting any character:

1. **Protocol Check**: `d.protocol == NEC`
   - If false: frame ignored

2. **Address Check**: `d.address == 0xEF00`
   - If false: frame ignored

3. **Command Validation**:
   - Printable ASCII: `32 <= cmd <= 126` → accepted as character
   - Backspace: `cmd == 0x08` → interpreted as delete operation
   - All other values: ignored

### Example: Sending 'A' (ASCII 65)

1. Sender calls `sendCharIR('A')`
2. IR LED transmits NEC frame:
   - Address: `0xEF00`
   - Command: `65` (ASCII 'A')
   - Repeat: `0`
3. Receiver decodes NEC frame
4. Receiver validates:
   - Protocol == NEC ✓
   - Address == 0xEF00 ✓
   - Command == 65 (printable) ✓
5. Receiver appends 'A' to message buffer

### Example: Sending Backspace

1. Sender calls `sendCharIR(0x08)`
2. IR LED transmits NEC frame:
   - Address: `0xEF00`
   - Command: `0x08`
   - Repeat: `0`
3. Receiver decodes and validates
4. Receiver decrements message buffer length

### Error Handling

- **Invalid Protocol**: Frame silently ignored
- **Invalid Address**: Frame silently ignored (prevents interference from other IR devices)
- **Invalid Command**: Frame silently ignored (prevents garbage characters)
- **No Acknowledgment**: IR is unidirectional; sender does not know if receiver got the frame

### Limitations

- **Range**: Typically 1-5 meters (line-of-sight)
- **Direction**: Unidirectional (separate sender/receiver sketches)
- **Obstructions**: Blocked by walls, objects
- **Interference**: Other IR sources (sunlight, TV remotes) may cause spurious detections (filtered by address validation)

## HC-12 v2 Protocol (Serial)

### Frame Format

The HC-12 v2 implementation uses raw serial bytes with no framing protocol. Each byte is sent independently.

**Character Format**:
- Raw 8-bit byte over UART
- No start/stop bits beyond standard UART framing (8N1)
- No length headers, checksums, or delimiters

### Transmission Details

- **Baud Rate**: 9600
- **Data Bits**: 8
- **Parity**: None
- **Stop Bits**: 1
- **Serial Configuration**: 8N1 (standard)

### Sender Implementation

```cpp
// Send single byte directly to HC-12
HC12.write((uint8_t)c);
```

### Receiver Validation

The receiver validates incoming bytes:

1. **Byte Availability**: `HC12.available() > 0`
2. **Byte Validation**:
   - Printable ASCII: `32 <= byte <= 126` → accepted as character
   - Backspace: `byte == 0x08` → interpreted as delete operation
   - All other values: silently ignored

**Note**: Unlike IR v1, there is no protocol/address validation because HC-12 provides a point-to-point serial link. Noise filtering relies solely on character validity checks.

### Example: Sending 'A' (ASCII 65)

1. Sender calls `sendCharRF('A')`
2. HC-12 transmits byte `0x41` (65) over 433 MHz
3. Receiving HC-12 receives byte on serial interface
4. Receiver validates:
   - Byte == 65 (printable) ✓
5. Receiver appends 'A' to message buffer

### Example: Sending Backspace

1. Sender calls `sendCharRF(0x08)`
2. HC-12 transmits byte `0x08` over 433 MHz
3. Receiver validates and handles backspace

### Error Handling

- **Invalid Byte**: Silently ignored (prevents garbage characters)
- **No Acknowledgment**: Protocol is unacknowledged (best-effort delivery)
- **Collision Handling**: If both nodes transmit simultaneously, data may be corrupted (not detected in current implementation)

### Limitations

- **Range**: Typically 100-1000 meters (open air, depends on antenna and obstacles)
- **Bidirectional**: Both nodes can send/receive (symmetric design)
- **Interference**: Other 433 MHz devices may cause collisions
- **No Error Detection**: No checksums or CRC (corrupted bytes may pass validation if they happen to be valid ASCII)
- **No Flow Control**: No XON/XOFF or hardware flow control

### Future Protocol Enhancements

For production use, consider adding:

1. **Multi-character Framing**:
   - Length header (1 byte: number of characters)
   - Payload (N bytes: characters)
   - Checksum (1 byte: simple XOR or CRC8)

2. **Message Acknowledgment**:
   - Receiver sends ACK (0x06) after valid message
   - Sender retransmits on timeout if no ACK

3. **Node Addressing**:
   - 1-byte node ID for multi-node networks
   - Broadcast address for group messages

4. **Error Detection**:
   - CRC16 checksum per message
   - Discard corrupted messages

## Character Encoding Reference

| Code | Character | Usage                          |
|------|-----------|--------------------------------|
| 0x08 | BS        | Backspace (delete last char)   |
| 0x20 | Space     | Space character                |
| 0x21-0x7E | ASCII    | Printable characters (33-126)  |

**Invalid Codes**: All other values (0x00-0x07, 0x09-0x1F, 0x7F-0xFF) are ignored.

## Protocol Comparison

| Feature           | IR v1 (NEC)        | HC-12 v2 (Serial) |
|-------------------|-------------------|-------------------|
| Framing           | NEC protocol frame | Raw bytes         |
| Validation        | Protocol + Address + Command | Byte value only |
| Direction         | Unidirectional    | Bidirectional     |
| Range             | 1-5 m (LOS)       | 100-1000 m        |
| Interference Res. | Address filtering | Character filtering only |
| Complexity        | Medium (NEC lib)  | Low (Serial only) |
| Reliability       | Best-effort       | Best-effort       |

Both protocols are **best-effort** and **unacknowledged**: senders do not know if receivers successfully received the data. For reliable delivery, higher-level acknowledgment protocols would need to be added.

