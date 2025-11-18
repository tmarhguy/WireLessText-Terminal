/*
 * WireLessText Terminal - HC-12 v2 Symmetric Node
 * 
 * Purpose:
 *   Arduino-based bidirectional text terminal using HC-12 433 MHz RF modules.
 *   Features multi-tap text input from a 4×3 matrix keypad and displays messages
 *   on a 16×2 character LCD. This single sketch works for both ends of the link.
 * 
 * Wiring:
 *   LCD (16×2, 4-bit mode):
 *     - rs = pin 2
 *     - en = pin 3
 *     - d4 = pin 4
 *     - d5 = pin 5
 *     - d6 = pin 6
 *     - d7 = pin 7
 *   
 *   Keypad (4×3 matrix):
 *     - Rows: A0, A1, A3, A4
 *     - Columns: 10, 11, 12
 *   
 *   HC-12 Module:
 *     - HC-12 TX → Arduino pin 2 (SoftwareSerial RX, Arduino receives from HC-12)
 *     - HC-12 RX → Arduino pin 3 (SoftwareSerial TX, via voltage divider to 3.3V, Arduino transmits to HC-12)
 *     - HC-12 VCC → 5V
 *     - HC-12 GND → GND
 *     - SET pin left unconnected (default mode)
 * 
 * Libraries:
 *   - SoftwareSerial.h
 *   - LiquidCrystal.h
 * 
 * Protocol:
 *   - Each byte sent directly corresponds to ASCII character (32-126) or 0x08 for backspace
 *   - Baud rate: 9600
 *   - No framing beyond byte-level (one-byte messages)
 */

#include <SoftwareSerial.h>
#include <LiquidCrystal.h>

// Pin definitions
// Note: HC-12 TX connects to Arduino RX (pin 2), HC-12 RX connects to Arduino TX (pin 3)
#define HC12_ARDUINO_RX 2  // Arduino receives from HC-12 TX
#define HC12_ARDUINO_TX 3  // Arduino transmits to HC-12 RX (via voltage divider)
#define LCD_RS 4
#define LCD_EN 5
#define LCD_D4 6
#define LCD_D5 7
#define LCD_D6 8
#define LCD_D7 9

// Keypad pins
const uint8_t KEYPAD_ROWS[] = {A0, A1, A3, A4};
const uint8_t KEYPAD_COLS[] = {10, 11, 12};
const uint8_t NUM_ROWS = 4;
const uint8_t NUM_COLS = 3;

// Keypad mapping (row-major order)
const char KEYMAP[4][3] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

// HC-12 settings
#define HC12_BAUD 9600

// Message buffer
#define MAX_MSG_LEN 32
char message[MAX_MSG_LEN + 1];
uint8_t msgLen = 0;

// Status line
char statusLine[17];  // 16 chars + null

// Multi-tap input state
char currentChar = '\0';
char lastKey = '\0';
uint8_t currentIndexInGroup = 0;
unsigned long lastPressTime = 0;
const unsigned long MULTITAP_TIMEOUT = 800;  // ms

// Serial objects
// SoftwareSerial(rxPin, txPin): rxPin = Arduino RX, txPin = Arduino TX
SoftwareSerial HC12(HC12_ARDUINO_RX, HC12_ARDUINO_TX);
LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

// ============================================================================
// Helper Functions
// ============================================================================

void setStatus(const char *s) {
  // Copy up to 16 characters, pad with spaces, always null terminate
  uint8_t i = 0;
  while (i < 16 && s[i] != '\0') {
    statusLine[i] = s[i];
    i++;
  }
  while (i < 16) {
    statusLine[i] = ' ';
    i++;
  }
  statusLine[16] = '\0';
}

void redrawLCD() {
  lcd.clear();
  
  // Row 0: message (up to 16 chars)
  lcd.setCursor(0, 0);
  for (uint8_t i = 0; i < 16 && i < msgLen; i++) {
    lcd.write(message[i]);
  }
  
  // Row 1: status line
  lcd.setCursor(0, 1);
  lcd.print(statusLine);
  
  // Show preview character if editing
  if (currentChar != '\0') {
    lcd.setCursor(15, 0);
    lcd.write(currentChar);
  }
}

const char* letterGroupForKey(char key) {
  switch (key) {
    case '2': return "ABCD";
    case '3': return "EFGH";
    case '4': return "IJKL";
    case '5': return "MNOP";
    case '6': return "QRST";
    case '7': return "UVWX";
    case '8': return "YZ.,";  // punctuation
    default:  return "";
  }
}

char scanKeypad() {
  // Configure columns as OUTPUT HIGH by default
  for (uint8_t c = 0; c < NUM_COLS; c++) {
    pinMode(KEYPAD_COLS[c], OUTPUT);
    digitalWrite(KEYPAD_COLS[c], HIGH);
  }
  
  // Scan each column
  for (uint8_t c = 0; c < NUM_COLS; c++) {
    // Drive current column LOW
    digitalWrite(KEYPAD_COLS[c], LOW);
    
    // Configure rows as INPUT_PULLUP
    for (uint8_t r = 0; r < NUM_ROWS; r++) {
      pinMode(KEYPAD_ROWS[r], INPUT_PULLUP);
    }
    
    // Read rows
    for (uint8_t r = 0; r < NUM_ROWS; r++) {
      if (digitalRead(KEYPAD_ROWS[r]) == LOW) {
        // Key pressed - simple blocking debounce until release
        delay(50);
        while (digitalRead(KEYPAD_ROWS[r]) == LOW) {
          delay(10);
        }
        
        // Restore column
        digitalWrite(KEYPAD_COLS[c], HIGH);
        return KEYMAP[r][c];
      }
    }
    
    // Restore column
    digitalWrite(KEYPAD_COLS[c], HIGH);
  }
  
  return '\0';  // No key pressed
}

bool isValidPrintableChar(uint8_t c) {
  return (c >= 32 && c <= 126);
}

bool isValidCommand(uint8_t c) {
  return isValidPrintableChar(c) || (c == 0x08);
}

void sendCharRF(char c) {
  if (isValidCommand((uint8_t)c)) {
    HC12.write((uint8_t)c);
  }
}

void commitCurrentChar() {
  if (currentChar != '\0' && msgLen < MAX_MSG_LEN) {
    // Append to message
    message[msgLen++] = currentChar;
    message[msgLen] = '\0';
    
    // Update status and send
    char status[10];
    snprintf(status, sizeof(status), "TX:'%c'", currentChar);
    setStatus(status);
    redrawLCD();
    
    sendCharRF(currentChar);
  }
  
  // Clear preview state
  currentChar = '\0';
  lastKey = '\0';
  currentIndexInGroup = 0;
  setStatus("Edit:_");
  redrawLCD();
}

void handleSpace() {
  commitCurrentChar();
  
  if (msgLen < MAX_MSG_LEN) {
    message[msgLen++] = ' ';
    message[msgLen] = '\0';
    setStatus("TX:' '");
    redrawLCD();
    sendCharRF(' ');
  }
  
  setStatus("Edit:_");
  redrawLCD();
}

void handleBackspace() {
  if (currentChar != '\0') {
    // Cancel preview only - do NOT transmit backspace
    currentChar = '\0';
    lastKey = '\0';
    currentIndexInGroup = 0;
    setStatus("Edit:_");
    redrawLCD();
  } else if (msgLen > 0) {
    // Delete last committed character
    msgLen--;
    message[msgLen] = '\0';
    setStatus("TX:BKSP");
    redrawLCD();
    sendCharRF(0x08);  // Send backspace code
    delay(100);
    setStatus("Edit:_");
    redrawLCD();
  }
}

void handleReceivedChar(uint8_t cmd) {
  if (isValidPrintableChar(cmd)) {
    // Printable character
    if (msgLen < MAX_MSG_LEN) {
      message[msgLen++] = (char)cmd;
      message[msgLen] = '\0';
      
      char status[17];
      snprintf(status, sizeof(status), "RX:'%c' Ln:%02d", (char)cmd, msgLen);
      setStatus(status);
      redrawLCD();
    }
  } else if (cmd == 0x08) {
    // Backspace
    if (msgLen > 0) {
      msgLen--;
      message[msgLen] = '\0';
      setStatus("RX:BKSP");
      redrawLCD();
    }
  }
}

// ============================================================================
// Main Functions
// ============================================================================

void setup() {
  // Initialize LCD
  lcd.begin(16, 2);
  
  // Initialize HC-12
  HC12.begin(HC12_BAUD);
  
  // Initialize keypad columns as OUTPUT
  for (uint8_t i = 0; i < NUM_COLS; i++) {
    pinMode(KEYPAD_COLS[i], OUTPUT);
    digitalWrite(KEYPAD_COLS[i], HIGH);
  }
  
  // Initialize message buffer
  message[0] = '\0';
  msgLen = 0;
  
  // Initial status
  setStatus("Edit:_");
  redrawLCD();
}

void loop() {
  unsigned long now = millis();
  
  // Check for timeout on multi-tap input
  if (currentChar != '\0' && (now - lastPressTime) >= MULTITAP_TIMEOUT) {
    commitCurrentChar();
  }
  
  // Check for received data from HC-12
  if (HC12.available()) {
    uint8_t received = HC12.read();
    
    // Validate received byte
    if (isValidCommand(received)) {
      handleReceivedChar(received);
    }
    // Invalid bytes are silently ignored
  }
  
  // Scan keypad
  char key = scanKeypad();
  
  if (key != '\0') {
    if (key == '*') {
      handleBackspace();
    } else if (key == '0') {
      handleSpace();
    } else {
      // Letter key (2-8)
      const char* group = letterGroupForKey(key);
      
      if (group[0] != '\0') {
        // Valid letter key
        if (key == lastKey && currentChar != '\0') {
          // Same key - cycle through group
          currentIndexInGroup = (currentIndexInGroup + 1) % strlen(group);
          currentChar = group[currentIndexInGroup];
          lastPressTime = now;
          redrawLCD();
        } else {
          // Different key or new input - commit previous, start new
          commitCurrentChar();
          currentChar = group[0];
          currentIndexInGroup = 0;
          lastKey = key;
          lastPressTime = now;
          redrawLCD();
        }
      }
    }
  }
  
  delay(10);  // Small delay to reduce CPU usage
}

