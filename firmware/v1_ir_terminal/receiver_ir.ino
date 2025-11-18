/*
 * WireLessText Terminal - IR v1 Receiver
 * 
 * Purpose:
 *   Arduino-based text terminal that receives messages via IR using NEC protocol.
 *   Displays received messages on a 16×2 character LCD.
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
 *   IR Receiver:
 *     - IR_RECEIVE_PIN = pin 9
 * 
 * Libraries:
 *   - IRremote.h
 *   - LiquidCrystal.h
 * 
 * Protocol:
 *   - NEC protocol with address 0xEF00
 *   - Command byte = ASCII character (32-126) or 0x08 for backspace
 *   - Receiver validates protocol, address, and command validity before accepting
 */

#include <IRremote.h>
#include <LiquidCrystal.h>

// Pin definitions
#define IR_RECEIVE_PIN 9
#define LCD_RS 2
#define LCD_EN 3
#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7

// IR protocol constants
#define NEC_ADDRESS 0xEF00

// Message buffer
#define MAX_MSG_LEN 32
char message[MAX_MSG_LEN + 1];
uint8_t msgLen = 0;

// Status line
char statusLine[17];  // 16 chars + null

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
}

bool isValidPrintableChar(uint8_t cmd) {
  return (cmd >= 32 && cmd <= 126);
}

bool isValidCommand(uint8_t cmd) {
  return isValidPrintableChar(cmd) || (cmd == 0x08);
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
  
  // Initialize IR receiver
  IrReceiver.begin(IR_RECEIVE_PIN);
  
  // Initialize message buffer
  message[0] = '\0';
  msgLen = 0;
  
  // Initial status
  setStatus("RX:Ready");
  redrawLCD();
}

void loop() {
  if (IrReceiver.decode()) {
    IrReceiver.resume();  // Enable receiving the next value
    
    // Validate protocol
    if (IrReceiver.decodedIRData.protocol != NEC) {
      // Invalid protocol - ignore
      return;
    }
    
    // Validate address
    if (IrReceiver.decodedIRData.address != NEC_ADDRESS) {
      // Invalid address - ignore
      return;
    }
    
    // Extract command byte
    uint8_t cmd = IrReceiver.decodedIRData.command;
    
    // Validate command
    if (!isValidCommand(cmd)) {
      // Invalid command - ignore
      return;
    }
    
    // Process valid character
    handleReceivedChar(cmd);
  }
  
  delay(10);  // Small delay to reduce CPU usage
}

