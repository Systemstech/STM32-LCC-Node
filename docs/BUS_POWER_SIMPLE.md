# Bus-Powered Node - Simple Wiring Diagram

## What You're Building

```
Ethernet Cable → Voltage Regulators → STM32 + MCP2515
   (12V + CAN)      (12V→5V→3.3V)       (Your LCC Node)
```

---

## Shopping List - Bus Power Add-On

**Additional items needed (beyond basic LCC node):**

| Item | Where to Buy | Price | Search Term |
|------|--------------|-------|-------------|
| LM2596 Buck Module | Amazon/eBay | $2-3 | "LM2596 DC-DC step down" |
| AMS1117-3.3 Module | Amazon/eBay | $1-2 | "AMS1117-3.3V module" |
| 500mA Fuse | Amazon/Digikey | $1 | "500mA fuse holder" |
| 470µF Capacitor (x2) | Amazon/Digikey | $1 | "470uF electrolytic 25V" |

**Total additional cost: ~$5-7**

**Or buy this instead:**
- "12V to 3.3V DC-DC converter" - Single module, $4-6

---

## Simple 3-Step Wiring

### Step 1: Power Input from RJ45

```
RJ45 Terminal 7 ───┐
RJ45 Terminal 8 ───┴──→ 12V INPUT (red wire)

RJ45 Terminal 1 ───┐
RJ45 Terminal 2 ───┴──→ GND (black wire)
```

### Step 2: Voltage Regulation

```
12V ──→ [LM2596 IN+]  [LM2596 OUT+] ──→ 5V
                                           │
                                           ↓
                                    [AMS1117 IN]  [AMS1117 OUT] ──→ 3.3V
                                    
GND ──→ [LM2596 IN-]  [LM2596 OUT-] ──→ [AMS1117 GND] ──→ GND
```

### Step 3: Connect to Boards

```
3.3V ──┬──→ STM32 3.3V pin
       └──→ MCP2515 VCC pin

GND  ──┬──→ STM32 GND pin
       └──→ MCP2515 GND pin
```

---

## Complete Visual Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                    ETHERNET CABLE                           │
│                                                             │
│  Pin 1,2 ─────→ GND (Black) ────────────────────┐          │
│  Pin 3 ───────→ CAN_H (Orange) ──────────┐      │          │
│  Pin 4 ───────→ CAN_L (Blue) ──────┐     │      │          │
│  Pin 7,8 ─────→ 12V+ (Brown) ─┐    │     │      │          │
└────────────────────────────────┼────┼─────┼──────┼──────────┘
                                 │    │     │      │
                                 │    │     │      │
                    ┌────────────┼────┼─────┼──────┼────────────┐
                    │ REGULATORS │    │     │      │            │
                    │            │    │     │      │            │
                    │   12V ─────┘    │     │      │            │
                    │    │            │     │      │            │
                    │    ▼            │     │      │            │
                    │ ┌──────┐        │     │      │            │
                    │ │LM2596│        │     │      │            │
                    │ │12→5V │        │     │      │            │
                    │ └──┬───┘        │     │      │            │
                    │    │ 5V         │     │      │            │
                    │    ▼            │     │      │            │
                    │ ┌────────┐      │     │      │            │
                    │ │AMS1117 │      │     │      │            │
                    │ │ 5→3.3V │      │     │      │            │
                    │ └───┬────┘      │     │      │            │
                    │     │ 3.3V      │     │      │            │
                    └─────┼───────────┼─────┼──────┼────────────┘
                          │           │     │      │
                          │           │     │      │
              ┌───────────┴───────────┴─────┴──────┴───────────┐
              │           YOUR LCC NODE                         │
              │                                                 │
              │   3.3V ──→ ┌─────────┐      ┌──────────┐      │
              │            │ STM32   │      │ MCP2515  │      │
              │   GND  ──→ │ F303RE  │◄─SPI─┤ Module   │      │
              │            └─────────┘      └──────────┘      │
              │   CAN_H ───────────────────→ CANH             │
              │   CAN_L ───────────────────→ CANL             │
              │                                                 │
              └─────────────────────────────────────────────────┘
```

---

## Breadboard Layout Guide

### Physical Arrangement:

```
[Power Section]       [MCU Section]        [CAN Section]

RJ45 Breakout        STM32 Nucleo         MCP2515 Module
    ↓                     ↓                     ↓
  Fuse                                         
    ↓
 LM2596
    ↓
AMS1117
    ↓
  3.3V Rail (red wire across breadboard)
    │
    └──→ To STM32 ──→ To MCP2515
    
  GND Rail (black wire across breadboard)
    │
    └──→ All grounds connected
```

### Breadboard Rows:

```
Row  Component
───────────────────────────
A-E: RJ45 Breakout
F-J: Fuse holder
K-O: LM2596 module
P-T: AMS1117 module
U-Y: Empty (future expansion)

[Power Rails]
+  : 3.3V output rail
-  : Ground rail
```

---

## LM2596 Module Setup

### Before First Use:

1. **Adjust output voltage:**
   - Connect 12V input
   - Measure output with multimeter
   - Turn blue potentiometer clockwise/counterclockwise
   - Adjust to exactly **5.0V**
   - Mark the setting with permanent marker!

2. **Test under load:**
   - Connect a 100Ω resistor to output
   - Should still read 5.0V
   - If voltage drops significantly, module may be defective

### Module Pinout:

```
┌──────────────────┐
│   LM2596 Module  │
│                  │
│  IN+  ●          │ ← 12V positive
│  IN-  ●          │ ← Ground
│                  │
│  OUT+ ●          │ ← 5V positive
│  OUT- ●          │ ← Ground
│                  │
│   [POT]          │ ← Voltage adjustment
└──────────────────┘
```

---

## AMS1117 Module Setup

### No Adjustment Needed!

The AMS1117-3.3V module outputs exactly 3.3V.

### Module Pinout:

```
┌──────────────────┐
│  AMS1117 Module  │
│                  │
│   IN  ●          │ ← 5V input
│   GND ●          │ ← Ground
│   OUT ●          │ ← 3.3V output
│                  │
└──────────────────┘
```

---

## First Power-On Checklist

**Before connecting STM32 and MCP2515:**

- [ ] Measure 12V at RJ45 terminals 7,8
- [ ] Measure 0V between terminals 1,2 and 7,8 (check polarity)
- [ ] LM2596 adjusted to 5.0V output
- [ ] Measure 3.3V at AMS1117 output
- [ ] No shorts between 3.3V and GND
- [ ] Fuse installed and rated correctly (500mA)

**After connecting boards:**

- [ ] Measure 3.3V at STM32 3.3V pin
- [ ] Measure 3.3V at MCP2515 VCC pin
- [ ] Upload test sketch via USB (for programming)
- [ ] Disconnect USB, power only from bus
- [ ] Verify sketch still runs from bus power alone
- [ ] LED blinks normally
- [ ] CAN communication works

---

## Power-On Sequence

### Recommended Startup:

1. **Check connections** (power OFF)
2. **Connect Ethernet cable** to bus
3. **Power ON** the bus
4. **Wait 1 second** for regulators to stabilize
5. **Observe LED** on STM32 - should blink
6. **Check serial output** (if USB connected for debugging)

### Emergency Shutdown:

If you see:
- Smoke
- Excessive heat
- Strange smells
- Sparks

**Immediately disconnect power!** Check all connections.

---

## Current Measurement

### How to Measure:

1. **Insert multimeter in series** with 12V line
2. **Set to DC current mode** (A or mA)
3. **Power on**
4. **Read current draw**

Expected readings:
- Idle (no activity): 80-150mA
- Active (CAN traffic): 100-200mA
- With LEDs: +20mA per LED
- Boot-up surge: May spike to 300-400mA briefly

If current is >500mA continuously, something is wrong!

---

## What If I Don't Have 12V on the Bus?

### Other Voltage Options:

**5V Bus:**
- Skip LM2596
- Use AMS1117-3.3 only
- 5V → 3.3V directly

**15V or 24V Bus:**
- Use same LM2596 (handles up to 40V input)
- Adjust to 5V output
- Continue as normal

**No power on bus:**
- Keep USB power for STM32
- Or add external 12V wall adapter to RJ45 pins 7-8

---

## Troubleshooting Bus Power

| Problem | Solution |
|---------|----------|
| No 3.3V output | Check LM2596 set to 5V, not 12V |
| Voltage drops under load | Add bigger capacitors (1000µF) |
| Node resets randomly | Poor power supply, add capacitors |
| LM2596 very hot | Normal if <60°C, add heatsink if hotter |
| AMS1117 very hot | Should be warm, not burning. Check load current |
| Fuse keeps blowing | Short circuit somewhere, check wiring |

---

## Cost Comparison

| Power Method | Cost | Complexity | Best For |
|--------------|------|------------|----------|
| USB Power | $0 | Very easy | Testing/prototyping |
| Bus Power (modules) | $5-7 | Medium | Permanent install |
| Bus Power (custom PCB) | $15-20 | Hard | Production |

---

**Ready to build bus-powered?** Start with modules on breadboard, then move to permanent solution! 🔌
