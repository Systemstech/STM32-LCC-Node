/*
 * MCP2515 Hardware Test for Arduino
 * STM32F303RE Nucleo Board
 * 
 * This sketch tests if your MCP2515 is properly connected
 * 
 * Expected Results:
 * - Serial Monitor shows test results
 * - LED blinks rapidly (10 times) if all tests pass
 * - LED blinks slowly if any test fails
 * 
 * Wiring:
 * MCP2515 VCC → 3.3V
 * MCP2515 GND → GND
 * MCP2515 CS  → PA4
 * MCP2515 SI  → PA7 (MOSI)
 * MCP2515 SO  → PA6 (MISO)
 * MCP2515 SCK → PA5
 * MCP2515 INT → PB0 (optional)
 */

#include <SPI.h>
#include <mcp2515.h>

// Pin definitions
#define MCP2515_CS    PA4
#define LED_PIN       PA5  // Built-in LED on Nucleo

// Create MCP2515 object
MCP2515 mcp2515(MCP2515_CS);

// Global variable to store test result
bool all_tests_passed = true;

void setup() {
  // Initialize Serial
  Serial.begin(115200);
  delay(2000);  // Wait for serial to be ready
  
  Serial.println("\n=== MCP2515 Hardware Test ===");
  Serial.println("STM32F303RE + MCP2515\n");
  
  // Initialize LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Blink LED 3 times to show test starting
  for(int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
  
  delay(500);
  
  // Run tests
  bool all_passed = true;
  
  // Test 1: Initialize MCP2515
  Serial.print("Test 1: Initializing MCP2515... ");
  mcp2515.reset();
  delay(100);
  
  MCP2515::ERROR result = mcp2515.setBitrate(CAN_125KBPS, MCP_8MHZ);
  if (result == MCP2515::ERROR_OK) {
    Serial.println("PASSED");
  } else {
    Serial.println("FAILED");
    Serial.print("  Error code: ");
    Serial.println(result);
    all_passed = false;
  }
  delay(100);
  
  // Test 2: Set normal mode
  Serial.print("Test 2: Setting Normal Mode... ");
  result = mcp2515.setNormalMode();
  if (result == MCP2515::ERROR_OK) {
    Serial.println("PASSED");
  } else {
    Serial.println("FAILED");
    all_passed = false;
  }
  delay(100);
  
  // Test 3: Set loopback mode and test
  Serial.print("Test 3: Loopback Test... ");
  result = mcp2515.setLoopbackMode();
  if (result != MCP2515::ERROR_OK) {
    Serial.println("FAILED (couldn't set loopback mode)");
    all_passed = false;
  } else {
    // Create test message
    struct can_frame testFrame;
    testFrame.can_id  = 0x123;
    testFrame.can_dlc = 4;
    testFrame.data[0] = 0xAA;
    testFrame.data[1] = 0xBB;
    testFrame.data[2] = 0xCC;
    testFrame.data[3] = 0xDD;
    
    // Send message
    result = mcp2515.sendMessage(&testFrame);
    if (result != MCP2515::ERROR_OK) {
      Serial.println("FAILED (couldn't send message)");
      all_passed = false;
    } else {
      delay(50);  // Wait for loopback
      
      // Try to receive
      struct can_frame rxFrame;
      if (mcp2515.readMessage(&rxFrame) == MCP2515::ERROR_OK) {
        // Check if data matches
        if (rxFrame.can_id == testFrame.can_id &&
            rxFrame.data[0] == testFrame.data[0] &&
            rxFrame.data[1] == testFrame.data[1] &&
            rxFrame.data[2] == testFrame.data[2] &&
            rxFrame.data[3] == testFrame.data[3]) {
          Serial.println("PASSED");
        } else {
          Serial.println("FAILED (data mismatch)");
          all_passed = false;
        }
      } else {
        Serial.println("FAILED (no message received)");
        all_passed = false;
      }
    }
  }
  
  // Set back to normal mode
  mcp2515.setNormalMode();
  delay(100);
  
  // Print results
  Serial.println("\n=== Test Results ===");
  if (all_passed) {
    all_tests_passed = true;  // Update global variable
    Serial.println("✓ ALL TESTS PASSED!");
    Serial.println("MCP2515 is working correctly.");
    
    // Blink rapidly 10 times
    for(int i = 0; i < 10; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(100);
      digitalWrite(LED_PIN, LOW);
      delay(100);
    }
  } else {
    all_tests_passed = false;  // Update global variable
    Serial.println("✗ SOME TESTS FAILED");
    Serial.println("Check your wiring:");
    Serial.println("  - VCC to 3.3V");
    Serial.println("  - GND to GND");
    Serial.println("  - CS to PA4");
    Serial.println("  - SI to PA7");
    Serial.println("  - SO to PA6");
    Serial.println("  - SCK to PA5");
  }
  
  Serial.println("\n===================\n");
}

void loop() {
  // Indicate test result with LED
  static unsigned long lastBlink = 0;
  static bool ledState = false;
  
  // Blink slowly = failed, fast = passed
  unsigned long interval = all_tests_passed ? 500 : 1000;
  
  if (millis() - lastBlink > interval) {
    lastBlink = millis();
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}
