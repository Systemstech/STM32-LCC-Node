# Arduino IDE Setup for STM32F303RE + MCP2515 LCC Node

## Why Arduino IDE is Great for This Project

✅ **Much simpler** than STM32CubeIDE
✅ **Existing libraries** for MCP2515
✅ **Easy to upload** code
✅ **No complex configuration** needed
✅ **Beginner friendly**

---

## Part 1: Install Arduino IDE

### Step 1: Download Arduino IDE
1. Go to: https://www.arduino.cc/en/software
2. Download **Arduino IDE 2.x** (latest version)
3. Install it (Windows: run installer, Mac: drag to Applications)

### Step 2: Launch Arduino IDE
1. Open Arduino IDE
2. You'll see a simple editor window

---

## Part 2: Add STM32 Board Support

### Step 1: Add Board Manager URL

1. In Arduino IDE, go to **File → Preferences**
2. Find **"Additional boards manager URLs"**
3. Paste this URL:
   ```
   https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json
   ```
4. Click **OK**

### Step 2: Install STM32 Boards

1. Go to **Tools → Board → Boards Manager**
2. Search for: **STM32**
3. Find **"STM32 MCU based boards" by STMicroelectronics**
4. Click **Install** (may take a few minutes)
5. Wait for installation to complete
6. Close Boards Manager

### Step 3: Select Your Board

1. **Tools → Board → STM32 boards groups**
2. Select: **Nucleo-64**
3. **Tools → Board part number**
4. Select: **Nucleo F303RE**

### Step 4: Configure Board Settings

1. **Tools → Upload method**: **STM32CubeProgrammer (SWD)**
   - Or **Mass Storage** (simpler, board appears as USB drive)
2. **Tools → USB support**: **CDC (generic Serial supersede U(S)ART)**
3. **Tools → U(S)ART support**: **Enabled (generic Serial)**

---

## Part 3: Install MCP2515 Library

### Option A: Using Library Manager (Recommended)

1. **Sketch → Include Library → Manage Libraries**
2. Search: **MCP2515**
3. Find: **"MCP2515" by autowp** (most popular one)
4. Click **Install**

### Option B: Manual Installation

1. Download from: https://github.com/autowp/arduino-mcp2515
2. **Sketch → Include Library → Add .ZIP Library**
3. Select the downloaded ZIP file

---

## Part 4: Connect Hardware

### USB Connection
1. Connect **USB cable** from computer to **CN1** on Nucleo board
2. Board should be recognized (drivers install automatically on most systems)

### MCP2515 Wiring

Same as before - use these connections:

```
MCP2515  →  STM32F303RE Nucleo
VCC      →  3.3V  (CN7 Pin 16)
GND      →  GND   (CN7 Pin 8)
CS       →  PA4   (CN10 Pin 25)
SI       →  PA7   (CN7 Pin 17) - MOSI
SO       →  PA6   (CN7 Pin 16) - MISO
SCK      →  PA5   (CN7 Pin 15)
INT      →  PB0   (CN10 Pin 24) - optional
```

**Visual Pin Reference:**
```
     STM32 Nucleo F303RE
     
CN7 Header (Left side):
Pin 8:  GND  ─────── MCP2515 GND
Pin 15: PA5  ─────── MCP2515 SCK
Pin 16: 3.3V ─────── MCP2515 VCC
Pin 16: PA6  ─────── MCP2515 SO (MISO)
Pin 17: PA7  ─────── MCP2515 SI (MOSI)

CN10 Header (Right side):
Pin 24: PB0  ─────── MCP2515 INT (optional)
Pin 25: PA4  ─────── MCP2515 CS
```

---

## Part 5: Upload Test Sketch

### Test 1: Blink Test (Verify Board Works)

1. **File → Examples → 01.Basics → Blink**
2. Change `LED_BUILTIN` to `PA5` (or `LED_BUILTIN` should work on Nucleo)
3. Click **Upload** (arrow button)
4. LED should blink on/off every second

**If this works, your board setup is correct!** ✅

### Test 2: MCP2515 Test

Create new sketch:

1. **File → New**
2. Copy the test code I'll provide below
3. Click **Verify** (checkmark) to compile
4. Click **Upload** (arrow) to flash

---

## Part 6: Upload LCC Node Code

Now you're ready for the actual LCC node!

1. **File → New**
2. Copy the main LCC sketch I'll provide
3. **Verify** → **Upload**
4. Open **Serial Monitor** (Tools → Serial Monitor)
5. Set baud rate to **115200**
6. You should see initialization messages

---

## Arduino IDE Tips

### Serial Monitor for Debugging

- **Tools → Serial Monitor** (or Ctrl+Shift+M)
- Set baud to **115200**
- Use `Serial.println()` to debug

### Example:
```cpp
Serial.begin(115200);
Serial.println("LCC Node Starting...");
```

### Common Upload Issues

**Problem: "No STM32 target found"**
- Solution: 
  - Try different USB cable
  - Press RESET button on board
  - Select different upload method in Tools menu

**Problem: "Access denied" or "Permission denied"**
- Solution (Linux/Mac):
  ```bash
  sudo chmod 666 /dev/ttyACM0
  ```

**Problem: Upload hangs or fails**
- Solution:
  - Close Serial Monitor before uploading
  - Press and hold RESET, click Upload, release RESET

---

## Pin Naming in Arduino

STM32 pins can be referenced as:
- `PA5` - explicit pin name
- `LED_BUILTIN` - built-in LED (usually PA5 on Nucleo)
- `D13` - Arduino-style digital pin numbers

**For this project, use explicit names like PA4, PA5, PA6, PA7**

---

## Advantages of Arduino IDE for This Project

| Feature | Arduino IDE | STM32CubeIDE |
|---------|-------------|--------------|
| Setup time | 10 minutes | 30+ minutes |
| Complexity | Low | High |
| Libraries | Many available | Manual setup |
| Code upload | One click | Debug session |
| Learning curve | Easy | Steep |
| Debugging | Serial print | Full debugger |

---

## File Structure in Arduino

Arduino sketches are much simpler:

```
LCC_Node_MCP2515/
└── LCC_Node_MCP2515.ino  ← Your main sketch
```

That's it! No complex folder structure.

---

## Next Steps

1. ✅ Install Arduino IDE
2. ✅ Add STM32 boards
3. ✅ Install MCP2515 library
4. ✅ Test with Blink
5. ✅ Upload test sketch (coming next)
6. ✅ Upload LCC node sketch (coming next)

---

## Ready?

I'll now create:
1. **MCP2515 test sketch** - to verify hardware
2. **LCC Node sketch** - the complete working node
3. **Arduino pin reference** - quick lookup guide

Let me create those files now! 🚀
