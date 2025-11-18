/*
 * WireLessText Terminal - IR v1 Sender
 * 
 * Purpose:
 *   Arduino-based text terminal that sends messages via IR using NEC protocol.
 *   Features multi-tap text input from a 4×3 matrix keypad and displays messages
 *   on a 16×2 character LCD.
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
 *   IR LED:
 *     - IR_SEND_PIN = pin 9 (via resistor to IR LED)
 * 
 * Libraries:
 *   - IRremote.h
 *   - LiquidCrystal.h
 * 
 * Protocol:
 *   - NEC protocol with address 0xEF00
 *   - Command byte = ASCII character (32-126) or 0x08 for backspace
 */

#include <IRremote.h>
#include <LiquidCrystal.h>

// Pin definitions
#define IR_SEND_PIN 9
#define LCD_RS 2
#define LCD_EN 3
#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7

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

// IR protocol constants
#define NEC_ADDRESS 0xEF00
#define IR_DELAY_MS 40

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

// LCD object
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

void sendCharIR(char c) {
  IrSender.enableIROut(38);
  IrSender.sendNEC(NEC_ADDRESS, (uint8_t)c, 0);
  delay(IR_DELAY_MS);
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
    
    sendCharIR(currentChar);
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
    sendCharIR(' ');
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
    sendCharIR(0x08);  // Send backspace code
    delay(100);
    setStatus("Edit:_");
    redrawLCD();
  }
}

// ============================================================================
// Main Functions
// ============================================================================

void setup() {
  // Initialize LCD
  lcd.begin(16, 2);
  
  // Initialize IR sender
  IrSender.begin(IR_SEND_PIN);
  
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

