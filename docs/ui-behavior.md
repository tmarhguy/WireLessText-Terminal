# User Interface Behavior

[![Documentation](https://img.shields.io/badge/Documentation-UI%20Behavior-blue.svg)](ui-behavior.md) [![LCD](https://img.shields.io/badge/Display-16x2%20LCD-purple.svg)](ui-behavior.md) [![Keypad](https://img.shields.io/badge/Input-4x3%20Keypad-yellow.svg)](ui-behavior.md)

> **Complete user interface behavior, key mappings, and interaction patterns documentation**

This document describes the user interface behavior, key mappings, and interaction patterns for the WireLessText Terminal.

---

## LCD Display Layout

The 16×2 character LCD displays:

**Row 0 (Message Line)**: Current message buffer (up to 16 visible characters)
- Displays characters 0-15 of the message buffer
- If message is longer than 16 characters, only the first 16 are shown (no scrolling in current implementation)
- During editing, the 16th character position (column 15) shows the preview character being edited

**Row 1 (Status Line)**: System status and last activity
- Always exactly 16 characters (padded with spaces)
- Updates to show current mode, last TX/RX activity, and message length

## Status Line Messages

| Status Message | Meaning                              |
|----------------|--------------------------------------|
| `"Edit:_"`     | Ready for input (no preview character) |
| `"TX:'A'"`     | Just transmitted character 'A'       |
| `"TX:' '"`     | Just transmitted space character     |
| `"TX:BKSP"`    | Just transmitted backspace           |
| `"RX:'A' Ln:03"` | Just received character 'A', message length is 3 |
| `"RX:BKSP"`    | Just received backspace              |
| `"RX:Ready"`   | Receiver initialized (v1 receiver only) |

**Note**: Status messages are truncated/padded to exactly 16 characters. The message length indicator (`Ln:XX`) may be omitted if space is limited.

## Keypad Layout

Physical 4×3 matrix keypad:

```
┌─────┬─────┬─────┐
│  1  │  2  │  3  │
├─────┼─────┼─────┤
│  4  │  5  │  6  │
├─────┼─────┼─────┤
│  7  │  8  │  9  │
├─────┼─────┼─────┤
│  *  │  0  │  #  │
└─────┴─────┴─────┘
```

## Key Functions

### Letter Keys (2-8): Multi-tap Input

Keys `2` through `8` map to letter groups for multi-tap text input (like old cell phones):

| Key | Letter Group | Characters                      |
|-----|--------------|--------------------------------|
| `2` | "ABCD"       | A, B, C, D                     |
| `3` | "EFGH"       | E, F, G, H                     |
| `4` | "IJKL"       | I, J, K, L                     |
| `5` | "MNOP"       | M, N, O, P                     |
| `6` | "QRST"       | Q, R, S, T                     |
| `7` | "UVWX"       | U, V, W, X                     |
| `8` | "YZ.,"       | Y, Z, period, comma            |

**Multi-tap Behavior**:
1. Press key once → preview shows first character (e.g., press `2` → 'A')
2. Press same key again within timeout → preview cycles to next character (e.g., press `2` again → 'B')
3. Press same key repeatedly → cycles through all characters in group, wrapping to first (e.g., 'A' → 'B' → 'C' → 'D' → 'A'...)
4. Press different letter key → previous character is committed, new preview starts
5. Wait for timeout → current preview character is automatically committed

**Timeout**: `MULTITAP_TIMEOUT = 800 ms`

If no key is pressed for 800 ms after the last press, the current preview character is automatically committed to the message buffer and transmitted.

### Space Key (0)

- Press `0` → sends space character
- Automatically commits any pending preview character first
- Space is appended to message buffer and transmitted
- Status shows `"TX:' '"`, then returns to `"Edit:_"`

### Backspace Key (*)

Behavior depends on editing state:

**Case 1: Preview character active** (`currentChar != '\0'`)
- Press `*` → cancels preview character
- **Does NOT transmit backspace**
- Status returns to `"Edit:_"`
- No change to message buffer

**Case 2: No preview character** (`currentChar == '\0'`)
- Press `*` → deletes last character from message buffer
- Transmits backspace code (`0x08`) to remote node
- Status shows `"TX:BKSP"`, then returns to `"Edit:_"`

This two-state behavior allows users to correct typos before committing them.

### Unused Keys

- **`1`**: Currently unused (reserved for future use)
- **`9`**: Currently unused (reserved for future use)
- **`#`**: Currently unused (reserved for future use)

## Multi-tap Input State Machine

```
┌─────────────┐
│  IDLE       │  (no preview)
└──────┬──────┘
       │
       │ Press letter key (2-8)
       ▼
┌─────────────┐
│  EDITING    │  currentChar = group[0], start timeout
│  (Preview)  │
└──────┬──────┘
       │
       ├──► Press same key → cycle to next in group, reset timeout
       │
       ├──► Press different letter key → commit currentChar, start new preview
       │
       ├──► Press space (0) → commit currentChar, send space
       │
       ├──► Press backspace (*) → cancel preview (no TX)
       │
       └──► Timeout (800ms) → commit currentChar
              │
              ▼
       ┌─────────────┐
       │  COMMIT     │  Append to buffer, TX, update status
       └──────┬──────┘
              │
              ▼
       ┌─────────────┐
       │  IDLE       │
       └─────────────┘
```

## Character Commit Process

When a character is committed (via timeout or different key press):

1. **Validation**: Check if `currentChar != '\0'` and `msgLen < MAX_MSG_LEN`
2. **Buffer Update**: Append character to `message[]`, increment `msgLen`, null-terminate
3. **Status Update**: Set status to `"TX:'<char>'"`
4. **LCD Redraw**: Update display (message line and status line)
5. **Transmit**: Send character via transport layer (IR or RF)
6. **State Reset**: Clear `currentChar`, reset `lastKey`, reset `currentIndexInGroup`
7. **Final Status**: Set status to `"Edit:_"`, redraw LCD

## Message Buffer

- **Maximum Length**: 32 characters (`MAX_MSG_LEN = 32`)
- **Storage**: `char message[MAX_MSG_LEN + 1]` (null-terminated string)
- **Current Length**: `uint8_t msgLen` (0 to 32)
- **Display**: First 16 characters shown on LCD row 0

**Behavior**:
- Attempts to append beyond 32 characters are ignored (no error message)
- Backspace works until buffer is empty (`msgLen == 0`)
- Buffer is cleared only on power cycle or explicit clear (future feature)

## Receiving Messages

When a character is received from the remote node:

1. **Validation**: Protocol check (IR: NEC + address) + character validity (32-126 or 0x08)
2. **Processing**:
   - Printable character → append to buffer (if room)
   - Backspace (0x08) → decrement buffer length
3. **Status Update**: Set status to `"RX:'<char>' Ln:XX"` or `"RX:BKSP"`
4. **LCD Redraw**: Update display

**Note**: Received characters do not interfere with local editing; both can happen simultaneously (v2 HC-12 only, as v1 IR is unidirectional).

## User Interaction Examples

### Example 1: Typing "HELLO"

1. Press `3` → Preview: 'E' (first in "EFGH")
2. Press `3` again (within 800ms) → Preview: 'F'
3. Press `3` again → Preview: 'G'
4. Press `3` again → Preview: 'H' ✓
5. Wait 800ms → 'H' committed, transmitted
6. Press `3` → Preview: 'E' (cycle restarts)
7. Wait 800ms → 'E' committed, transmitted
8. Press `4` → Preview: 'I' (different key, previous committed)
9. Press `4` again → Preview: 'J'
10. Press `4` again → Preview: 'K'
11. Press `4` again → Preview: 'L' ✓
12. Wait 800ms → 'L' committed, transmitted
13. Press `4` again → Preview: 'L' (same as before)
14. Wait 800ms → 'L' committed, transmitted
15. Press `5` → Preview: 'M' (different key)
16. Press `5` again → Preview: 'O' ✓
17. Wait 800ms → 'O' committed, transmitted

Result: Message buffer contains "HELLO", transmitted over 5 frames.

### Example 2: Correcting a Typo

1. Press `2` → Preview: 'A'
2. Press `2` again → Preview: 'B'
3. Press `2` again → Preview: 'C' (oops, wanted 'A')
4. Press `*` (backspace) → Preview cancelled, no transmission, ready for new input
5. Press `2` → Preview: 'A' ✓
6. Wait 800ms → 'A' committed

This allows error correction without transmitting incorrect characters.

### Example 3: Adding Spaces

1. Type "HELLO" (as above)
2. Press `0` → Space sent immediately (previous preview committed first if any)
3. Type "WORLD"

Result: Message buffer contains "HELLO WORLD".

## Future UI Enhancements

Potential improvements (not currently implemented):

1. **Scrollable Buffer**: Arrow keys (`1`/`9` or up/down) to scroll through long messages
2. **Shift Mode**: `#` key to toggle between uppercase/lowercase letter groups
3. **Clear Buffer**: `*` + `*` (double-press) to clear entire message
4. **Message History**: Store last N messages, navigate with arrow keys
5. **Send Confirmation**: Visual indicator when remote node acknowledges receipt (requires protocol enhancement)
6. **Character Counter**: Show "XX/32" in status line
7. **Preview Cursor**: Blinking cursor on preview character position

