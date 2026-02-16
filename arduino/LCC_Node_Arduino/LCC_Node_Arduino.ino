/*
 * LCC (Layout Command Control / OpenLCB) Node
 * For STM32F303RE Nucleo + MCP2515
 * 
 * This sketch implements a basic LCC node using Arduino
 * 
 * Hardware:
 * - STM32F303RE Nucleo board
 * - MCP2515 CAN module
 * 
 * Wiring:
 * MCP2515 VCC → 3.3V
 * MCP2515 GND → GND
 * MCP2515 CS  → PA4
 * MCP2515 SI  → PA7 (MOSI)
 * MCP2515 SO  → PA6 (MISO)
 * MCP2515 SCK → PA5
 * MCP2515 INT → PB0 (optional)
 * 
 * Features:
 * - Node initialization and identification
 * - Responds to Verify Node ID requests
 * - Button as event producer (PC13)
 * - LED as event consumer (PA5)
 * - Serial debug output
 */

#include <SPI.h>
#include <mcp2515.h>

// ============================================================================
// CONFIGURATION - CUSTOMIZE THESE VALUES
// ============================================================================

// Your unique Node ID (48 bits total)
// Change these to make your node unique!
#define NODE_ID_HIGH    0x02        // Manufacturer ID (keep as 0x02 for DIY)
#define NODE_ID_MID     0x01        // Product line
#define NODE_ID_LOW     0x12345678  // Serial number - CHANGE THIS!

// Event IDs - based on your Node ID
#define EVENT_BUTTON_PRESSED   0x020112345678ULL  // Change to match your Node ID
#define EVENT_BUTTON_RELEASED  0x020112345679ULL
#define EVENT_LED_ON           0x020112345680ULL
#define EVENT_LED_OFF          0x020112345681ULL

// Pin definitions
#define MCP2515_CS      PA4
#define LED_PIN         PA5   // Built-in LED
#define BUTTON_PIN      PC13  // Built-in button (blue button on Nucleo)

// ============================================================================
// LCC MESSAGE TYPE IDENTIFIERS (MTI)
// ============================================================================

#define MTI_INITIALIZATION_COMPLETE     0x0100
#define MTI_VERIFY_NODE_ID_GLOBAL       0x0490
#define MTI_VERIFY_NODE_ID_ADDRESSED    0x0488
#define MTI_VERIFIED_NODE_ID            0x0170
#define MTI_PRODUCER_IDENTIFIED_VALID   0x0544
#define MTI_PRODUCER_IDENTIFIED_INVALID 0x0545

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

MCP2515 mcp2515(MCP2515_CS);

uint64_t nodeID;
uint16_t nodeAlias;

// Button debouncing
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// ============================================================================
// SETUP
// ============================================================================

void setup() {
  // Initialize Serial for debugging
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n=== LCC Node Starting ===");
  
  // Construct Node ID
  nodeID = ((uint64_t)NODE_ID_HIGH << 40) |
           ((uint64_t)NODE_ID_MID << 32) |
           ((uint64_t)NODE_ID_LOW);
  
  Serial.print("Node ID: 0x");
  Serial.println((uint32_t)(nodeID >> 32), HEX);
  Serial.println((uint32_t)(nodeID & 0xFFFFFFFF), HEX);
  
  // Generate alias (simplified - in production use proper algorithm)
  nodeAlias = (uint16_t)((nodeID >> 24) & 0x0FFF);
  if (nodeAlias == 0) nodeAlias = 0x123;
  
  Serial.print("Node Alias: 0x");
  Serial.println(nodeAlias, HEX);
  
  // Initialize pins
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);
  
  // Initialize MCP2515
  Serial.print("Initializing MCP2515... ");
  mcp2515.reset();
  delay(100);
  
  MCP2515::ERROR result = mcp2515.setBitrate(CAN_125KBPS, MCP_8MHZ);
  if (result != MCP2515::ERROR_OK) {
    Serial.println("FAILED!");
    Serial.print("Error code: ");
    Serial.println(result);
    errorBlink();
  }
  Serial.println("OK");
  
  result = mcp2515.setNormalMode();
  if (result != MCP2515::ERROR_OK) {
    Serial.println("Failed to set normal mode!");
    errorBlink();
  }
  
  // Send Initialization Complete
  delay(100);
  sendInitializationComplete();
  
  // Blink LED to show ready
  for(int i = 0; i < 6; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  }
  
  Serial.println("=== LCC Node Ready ===\n");
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop() {
  // Process incoming CAN messages
  processCANMessages();
  
  // Check button state
  checkButton();
  
  // Small delay
  delay(10);
}

// ============================================================================
// LCC FUNCTIONS
// ============================================================================

/**
 * Send Initialization Complete message
 */
void sendInitializationComplete() {
  struct can_frame frame;
  
  // Create CAN ID: MTI in bits 28-17, alias in bits 11-0
  frame.can_id = ((uint32_t)MTI_INITIALIZATION_COMPLETE << 12) | nodeAlias;
  frame.can_id |= CAN_EFF_FLAG;  // Extended frame
  frame.can_dlc = 6;
  
  // Pack node ID into data
  frame.data[0] = (nodeID >> 40) & 0xFF;
  frame.data[1] = (nodeID >> 32) & 0xFF;
  frame.data[2] = (nodeID >> 24) & 0xFF;
  frame.data[3] = (nodeID >> 16) & 0xFF;
  frame.data[4] = (nodeID >> 8) & 0xFF;
  frame.data[5] = nodeID & 0xFF;
  
  mcp2515.sendMessage(&frame);
  
  Serial.println("Sent: Initialization Complete");
}

/**
 * Send Verified Node ID message
 */
void sendVerifiedNodeID() {
  struct can_frame frame;
  
  frame.can_id = ((uint32_t)MTI_VERIFIED_NODE_ID << 12) | nodeAlias;
  frame.can_id |= CAN_EFF_FLAG;
  frame.can_dlc = 6;
  
  frame.data[0] = (nodeID >> 40) & 0xFF;
  frame.data[1] = (nodeID >> 32) & 0xFF;
  frame.data[2] = (nodeID >> 24) & 0xFF;
  frame.data[3] = (nodeID >> 16) & 0xFF;
  frame.data[4] = (nodeID >> 8) & 0xFF;
  frame.data[5] = nodeID & 0xFF;
  
  mcp2515.sendMessage(&frame);
  
  Serial.println("Sent: Verified Node ID");
}

/**
 * Send an event (producer)
 */
void sendEvent(uint64_t eventID, bool valid) {
  struct can_frame frame;
  
  uint16_t mti = valid ? MTI_PRODUCER_IDENTIFIED_VALID : MTI_PRODUCER_IDENTIFIED_INVALID;
  
  frame.can_id = ((uint32_t)mti << 12) | nodeAlias;
  frame.can_id |= CAN_EFF_FLAG;
  frame.can_dlc = 8;
  
  // Pack event ID into data
  frame.data[0] = (eventID >> 56) & 0xFF;
  frame.data[1] = (eventID >> 48) & 0xFF;
  frame.data[2] = (eventID >> 40) & 0xFF;
  frame.data[3] = (eventID >> 32) & 0xFF;
  frame.data[4] = (eventID >> 24) & 0xFF;
  frame.data[5] = (eventID >> 16) & 0xFF;
  frame.data[6] = (eventID >> 8) & 0xFF;
  frame.data[7] = eventID & 0xFF;
  
  mcp2515.sendMessage(&frame);
  
  Serial.print("Sent Event: 0x");
  Serial.println((uint32_t)(eventID & 0xFFFFFFFF), HEX);
}

/**
 * Process incoming CAN messages
 */
void processCANMessages() {
  struct can_frame frame;
  
  if (mcp2515.readMessage(&frame) == MCP2515::ERROR_OK) {
    // Only process extended frames (LCC uses extended frames)
    if (frame.can_id & CAN_EFF_FLAG) {
      uint32_t canID = frame.can_id & CAN_EFF_MASK;
      uint16_t mti = (canID >> 12) & 0x0FFF;
      uint16_t srcAlias = canID & 0x0FFF;
      
      // Handle different message types
      switch (mti) {
        case MTI_VERIFY_NODE_ID_GLOBAL:
          // Someone is asking all nodes to identify
          Serial.println("Received: Verify Node ID (Global)");
          sendVerifiedNodeID();
          break;
          
        case MTI_VERIFY_NODE_ID_ADDRESSED:
          // Check if addressed to us
          if (frame.can_dlc >= 6) {
            uint64_t targetID = ((uint64_t)frame.data[0] << 40) |
                               ((uint64_t)frame.data[1] << 32) |
                               ((uint64_t)frame.data[2] << 24) |
                               ((uint64_t)frame.data[3] << 16) |
                               ((uint64_t)frame.data[4] << 8) |
                               frame.data[5];
            
            if (targetID == nodeID) {
              Serial.println("Received: Verify Node ID (Addressed to us)");
              sendVerifiedNodeID();
            }
          }
          break;
          
        case MTI_PRODUCER_IDENTIFIED_VALID:
          // Another node produced an event
          if (frame.can_dlc == 8) {
            uint64_t eventID = ((uint64_t)frame.data[0] << 56) |
                              ((uint64_t)frame.data[1] << 48) |
                              ((uint64_t)frame.data[2] << 40) |
                              ((uint64_t)frame.data[3] << 32) |
                              ((uint64_t)frame.data[4] << 24) |
                              ((uint64_t)frame.data[5] << 16) |
                              ((uint64_t)frame.data[6] << 8) |
                              frame.data[7];
            
            handleEvent(eventID);
          }
          break;
      }
    }
  }
}

/**
 * Handle consumed events (turn LED on/off)
 */
void handleEvent(uint64_t eventID) {
  Serial.print("Received Event: 0x");
  Serial.println((uint32_t)(eventID & 0xFFFFFFFF), HEX);
  
  if (eventID == EVENT_LED_ON) {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED ON");
  }
  else if (eventID == EVENT_LED_OFF) {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED OFF");
  }
}

/**
 * Check button and send events
 */
void checkButton() {
  bool reading = digitalRead(BUTTON_PIN);
  
  // Debounce
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    static bool buttonState = HIGH;
    
    if (reading != buttonState) {
      buttonState = reading;
      
      if (buttonState == LOW) {
        // Button pressed (active low on Nucleo)
        Serial.println("Button PRESSED");
        sendEvent(EVENT_BUTTON_PRESSED, true);
      } else {
        // Button released
        Serial.println("Button RELEASED");
        sendEvent(EVENT_BUTTON_RELEASED, true);
      }
    }
  }
  
  lastButtonState = reading;
}

/**
 * Error handler - blink LED rapidly forever
 */
void errorBlink() {
  while(1) {
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  }
}
