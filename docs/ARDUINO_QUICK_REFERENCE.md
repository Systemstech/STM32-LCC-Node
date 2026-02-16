# Arduino Quick Reference - STM32F303RE + MCP2515 LCC Node

## Quick Start Checklist

- [ ] Arduino IDE installed
- [ ] STM32 boards added (Boards Manager)
- [ ] MCP2515 library installed
- [ ] Board selected: Nucleo F303RE
- [ ] MCP2515 wired to STM32
- [ ] USB cable connected
- [ ] Test sketch uploaded and working
- [ ] LCC sketch uploaded

---

## Pin Reference for STM32F303RE

### MCP2515 Connections

| Function | Pin Name | Arduino Pin | Nucleo Header |
|----------|----------|-------------|---------------|
| CS       | PA4      | PA4         | CN10 Pin 25   |
| SCK      | PA5      | PA5         | CN7 Pin 15    |
| MISO     | PA6      | PA6         | CN7 Pin 16    |
| MOSI     | PA7      | PA7         | CN7 Pin 17    |
| INT      | PB0      | PB0         | CN10 Pin 24   |

### Built-in Components

| Component | Pin Name | Arduino Pin |
|-----------|----------|-------------|
| LED (Green) | PA5 | PA5 or LED_BUILTIN |
| Button (Blue) | PC13 | PC13 or USER_BTN |

### Power Pins

| Pin | Location |
|-----|----------|
| 3.3V | CN7 Pin 16 or CN10 Pin 12 |
| 5V | CN7 Pin 18 or CN10 Pin 10 |
| GND | CN7 Pin 8 or CN10 Pin 20 |

---

## Arduino Code Examples

### Example 1: Toggle LED

```cpp
pinMode(PA5, OUTPUT);

void loop() {
  digitalWrite(PA5, HIGH);
  delay(1000);
  digitalWrite(PA5, LOW);
  delay(1000);
}
```

### Example 2: Read Button

```cpp
pinMode(PC13, INPUT_PULLUP);

void loop() {
  if (digitalRead(PC13) == LOW) {
    Serial.println("Button pressed!");
    delay(50);  // Debounce
  }
}
```

### Example 3: Send CAN Message

```cpp
#include <mcp2515.h>

MCP2515 mcp2515(PA4);

void setup() {
  mcp2515.reset();
  mcp2515.setBitrate(CAN_125KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();
}

void loop() {
  struct can_frame frame;
  frame.can_id = 0x123;
  frame.can_id |= CAN_EFF_FLAG;  // Extended frame
  frame.can_dlc = 2;
  frame.data[0] = 0xAA;
  frame.data[1] = 0xBB;
  
  mcp2515.sendMessage(&frame);
  delay(1000);
}
```

### Example 4: Receive CAN Message

```cpp
void loop() {
  struct can_frame frame;
  
  if (mcp2515.readMessage(&frame) == MCP2515::ERROR_OK) {
    Serial.print("ID: 0x");
    Serial.println(frame.can_id, HEX);
    
    Serial.print("Data: ");
    for (int i = 0; i < frame.can_dlc; i++) {
      Serial.print(frame.data[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }
}
```

---

## Customizing Your LCC Node

### Change Node ID

In `LCC_Node_Arduino.ino`, find:

```cpp
#define NODE_ID_HIGH    0x02        
#define NODE_ID_MID     0x01        
#define NODE_ID_LOW     0x12345678  // CHANGE THIS!
```

Change `NODE_ID_LOW` to your unique serial number (8 hex digits).

### Change Event IDs

Make sure event IDs start with your Node ID:

```cpp
// If your Node ID is 0x02 01 12 34 56 78
#define EVENT_BUTTON_PRESSED   0x0201123456780001ULL
#define EVENT_BUTTON_RELEASED  0x0201123456780002ULL
#define EVENT_LED_ON           0x0201123456780010ULL
#define EVENT_LED_OFF          0x0201123456780011ULL
```

The last 2 bytes (0001, 0002, etc.) are your event numbers.

### Add More Events

```cpp
// Define your events
#define EVENT_SENSOR_1_ACTIVE    0x0201123456780020ULL
#define EVENT_SENSOR_1_INACTIVE  0x0201123456780021ULL

// In setup(), configure pin
pinMode(PA0, INPUT_PULLUP);

// In loop(), check sensor and send event
void checkSensor() {
  static bool lastState = HIGH;
  bool currentState = digitalRead(PA0);
  
  if (currentState != lastState) {
    lastState = currentState;
    
    if (currentState == LOW) {
      sendEvent(EVENT_SENSOR_1_ACTIVE, true);
    } else {
      sendEvent(EVENT_SENSOR_1_INACTIVE, true);
    }
  }
}
```

---

## Upload Process

### Normal Upload

1. Click **Verify** (✓) to compile
2. Click **Upload** (→) to flash
3. Wait for "Upload complete"
4. Board automatically resets and runs

### If Upload Fails

1. Close Serial Monitor
2. Press **RESET** button on board
3. Click **Upload** immediately
4. OR: Hold RESET, click Upload, release RESET

---

## Serial Monitor Usage

### Open Serial Monitor

- **Tools → Serial Monitor**
- Or **Ctrl+Shift+M** (Windows/Linux)
- Or **Cmd+Shift+M** (Mac)

### Settings

- **Baud Rate:** 115200
- **Line Ending:** Both NL & CR (or Newline)

### What You'll See

```
=== LCC Node Starting ===
Node ID: 0x201
12345678
Node Alias: 0x234
Initializing MCP2515... OK
Sent: Initialization Complete
=== LCC Node Ready ===

Button PRESSED
Sent Event: 0x78000001
Button RELEASED
Sent Event: 0x78000002
```

---

## Troubleshooting

### Problem: "Error compiling for board Nucleo F303RE"

**Solutions:**
1. Check board is selected: Tools → Board → Nucleo-64 → Nucleo F303RE
2. Reinstall STM32 boards: Boards Manager → STM32 MCU based boards → Reinstall
3. Update Arduino IDE to latest version

### Problem: "mcp2515.h: No such file or directory"

**Solutions:**
1. Install MCP2515 library: Sketch → Include Library → Manage Libraries → Search "MCP2515" → Install
2. Make sure you installed "MCP2515 by autowp"

### Problem: Upload fails - "No STM32 target found"

**Solutions:**
1. Check USB cable is connected
2. Try different USB port
3. Press RESET button on board
4. Try Mass Storage upload method:
   - Tools → Upload method → Mass Storage
   - Board appears as USB drive "NODE_F303RE"
   - Drag .bin file from build folder

### Problem: MCP2515 initialization fails

**Check:**
1. Wiring is correct (see table above)
2. 3.3V is present on MCP2515 VCC
3. MCP2515 crystal is 8 MHz
4. If crystal is 16 MHz, change code:
   ```cpp
   mcp2515.setBitrate(CAN_125KBPS, MCP_16MHZ);  // Change MCP_8MHZ to MCP_16MHZ
   ```

### Problem: No messages received

**Check:**
1. CAN bus is properly terminated (120Ω at each end)
2. CANH and CANL connected to bus
3. At least one other node is on the bus
4. Baud rate is 125 kbps on all nodes
5. Serial Monitor shows "Sent: Initialization Complete"

### Problem: Button doesn't work

**Check:**
1. Blue button on Nucleo is PC13
2. Button is active LOW (pressed = LOW)
3. Check serial monitor for "Button PRESSED" messages
4. Code uses INPUT_PULLUP correctly

---

## Performance Notes

### Memory Usage

After compiling, you'll see:
```
Sketch uses 45678 bytes (8%) of program storage space.
RAM:   2345 bytes (4%) of dynamic memory.
```

STM32F303RE has:
- **512 KB Flash** (program storage)
- **64 KB RAM** (variables)

You have plenty of space for expansion!

### Timing

- Loop() executes approximately every 10ms
- Button debounce: 50ms
- CAN message processing: instant when received

---

## Next Steps After Basic Node Works

### 1. Add More I/O

```cpp
// Add servo control
#include <Servo.h>
Servo myServo;
myServo.attach(PA8);
myServo.write(90);  // Center position

// Add sensor reading
int sensorValue = analogRead(PA0);
```

### 2. Add Configuration Storage

```cpp
#include <EEPROM.h>

// Save node configuration
EEPROM.write(0, myConfig);

// Read node configuration
myConfig = EEPROM.read(0);
```

### 3. Add More LCC Features

- Protocol Support messages
- Simple Node Information Protocol (SNIP)
- Configuration Description Information (CDI)
- Datagram protocol

### 4. Test with Other Nodes

- Connect to existing LCC network
- Use JMRI to test
- Create multiple nodes and have them communicate

---

## Useful Links

- **Arduino STM32 Documentation:** https://github.com/stm32duino/wiki/wiki
- **MCP2515 Library:** https://github.com/autowp/arduino-mcp2515
- **LCC Standards:** https://openlcb.org
- **Arduino Reference:** https://www.arduino.cc/reference/en/

---

## Comparison: Arduino vs STM32Cube

| Feature | Arduino IDE | STM32CubeIDE |
|---------|-------------|--------------|
| **Ease of Use** | ⭐⭐⭐⭐⭐ | ⭐⭐ |
| **Setup Time** | 10 min | 1+ hour |
| **Code Simplicity** | Very simple | Complex |
| **Libraries** | Many available | Manual setup |
| **Debugging** | Serial print | Full debugger |
| **Performance** | Good | Excellent |
| **Best For** | Learning, prototyping | Production |

**For getting started with LCC:** Arduino is perfect! ✅

---

## Common Arduino Serial Commands

Add these for debugging:

```cpp
// Print variables
Serial.print("Value: ");
Serial.println(myVariable);

// Print in different formats
Serial.println(123);        // Decimal
Serial.println(123, HEX);   // Hexadecimal
Serial.println(123, BIN);   // Binary

// Print without newline
Serial.print("Hello ");
Serial.println("World");

// Check if serial is available
if (Serial.available()) {
  char c = Serial.read();
  Serial.print("Received: ");
  Serial.println(c);
}
```

---

**You're all set!** 🚀

Upload the test sketch first, then the LCC node sketch. Watch the Serial Monitor to see what's happening!
