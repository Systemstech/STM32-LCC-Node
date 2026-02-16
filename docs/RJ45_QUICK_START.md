# Quick RJ45 Setup - Shopping List & Wiring

## Easiest Method: RJ45 Breakout Board

### What to Buy (Total: ~$15)

**Amazon/eBay/AliExpress Search Terms:**

1. **"RJ45 Breakout Board"** or **"RJ45 Screw Terminal"** - $3-5
   - Gets you: 8 screw terminals connected to RJ45 jack
   - Example: RJ45 to 8-pin terminal block adapter
   
2. **Ethernet Cable (Cat5e or Cat6)** - $3-5
   - Any length you need
   - Straight-through cable (not crossover)
   
3. **120Ω Resistors (1/4W)** - $1 for pack of 10
   - For bus termination
   - Optional: Get 2-3 in case you lose one

4. **Small Enclosure** (optional) - $5-10
   - To house your node professionally
   - Example: Hammond 1591XXSSBK

**You already have:**
- STM32F303RE Nucleo board
- MCP2515 CAN module
- Jumper wires

---

## Super Simple Wiring Diagram

### Connection Overview

```
         ETHERNET CABLE
              │
              │
         ┌────▼────┐
         │  RJ45   │
         │ Breakout│
         │  Board  │
         └────┬────┘
              │
         Screw Terminals
              │
    ┌─────────┴─────────┐
    │                   │
    ▼                   ▼
┌────────┐         ┌──────────┐
│MCP2515 │         │ STM32    │
│ Module │◄───SPI──┤ F303RE   │
└────────┘         └──────────┘
```

### Detailed Connections

**Step 1: RJ45 Breakout → MCP2515**

```
RJ45 Breakout Terminal  →  MCP2515 Pin
─────────────────────────────────────────
Terminal 3 (Orange)     →  CANH
Terminal 4 (Blue)       →  CANL
Terminal 1 (White/Blue) →  GND
```

**Step 2: Add Terminator (if this is end node)**

Between Terminal 3 and Terminal 4: Insert 120Ω resistor

```
Terminal 3 ──┬─────┐
             │     │
            120Ω   │
             │     │
Terminal 4 ──┴─────┘
```

**Step 3: MCP2515 → STM32 (Same as Before)**

```
MCP2515  →  STM32F303RE
───────────────────────
VCC      →  3.3V
GND      →  GND
CS       →  PA4
SI       →  PA7
SO       →  PA6
SCK      →  PA5
```

---

## Photos of What You Need

### RJ45 Breakout Board

Look for something like this:

```
     ┌─────────────────┐
     │  RJ45 Jack      │
     │  [========]     │
     │                 │
     │  ○ ○ ○ ○ ○ ○ ○ ○│ ← Screw terminals
     │  1 2 3 4 5 6 7 8│
     └─────────────────┘
```

**Features to look for:**
- 8 screw terminals (one per RJ45 pin)
- Clearly labeled pin numbers (1-8)
- Good reviews
- Green PCB usually means cheap but functional

**Cost:** $2-5 on Amazon/eBay/AliExpress

---

## Alternative: Direct RJ45 Jack

If you want to solder directly to an RJ45 jack:

### Buy This Instead:

**"RJ45 Jack PCB Mount"** or **"Ethernet Jack Through Hole"**
- Example: Wurth 615008144221
- Has 8 pins to solder
- Mount on breadboard or perfboard
- Cost: $1-3 each

### Pin Identification:

```
Looking at RJ45 Jack from front (tab down):

     ┌─────────────┐
     │  ┌───────┐  │
     │  │ 8 7 6 │  │ ← Contacts visible
     │  │ 5 4 3 │  │
     │  │ 2 1   │  │
     │  └───────┘  │
     │             │
     │    [TAB]    │ ← Locking tab
     └─────────────┘

Standard T568B Wiring:
Pin 1: White/Orange
Pin 2: Orange
Pin 3: White/Green
Pin 4: Blue
Pin 5: White/Blue
Pin 6: Green
Pin 7: White/Brown
Pin 8: Brown
```

---

## Network Cable Wiring

### Option 1: Use Pre-Made Ethernet Cables (Easiest!)

Just buy standard Ethernet cables:
- Cat5e or Cat6
- Any color
- Straight-through (not crossover)
- Length: Whatever you need

**Cost:** $3-5 per cable

### Option 2: Make Your Own Cables

**What you need:**
- Bulk Cat5e/Cat6 cable
- RJ45 plugs (bag of 50)
- RJ45 crimping tool
- Wire stripper

**Steps:**
1. Strip cable jacket (~1 inch)
2. Untwist pairs
3. Arrange wires per T568B standard
4. Insert into RJ45 plug
5. Crimp with tool
6. Test with cable tester

**Cost:** ~$30 for tools + cable, makes 100+ cables

**Honestly? Just buy pre-made cables!** Way easier for starting out.

---

## Connecting Two Nodes

### Minimum Setup (2 Nodes):

```
Node 1                          Node 2
┌────────────┐                 ┌────────────┐
│ STM32      │                 │ STM32      │
│ + MCP2515  │                 │ + MCP2515  │
│ + RJ45     │                 │ + RJ45     │
│            │                 │            │
│ [120Ω]     │                 │ [120Ω]     │
└─────┬──────┘                 └──────┬─────┘
      │                               │
      │      Ethernet Cable           │
      └───────────────────────────────┘
             (any length)
```

**Both nodes need:**
- 120Ω terminator installed
- Same GND reference (through pin 1)
- Same baud rate (125kbps)

---

## Testing Your Setup

### Step 1: Continuity Test

Before connecting:
1. Plug Ethernet cable into RJ45 jack
2. Use multimeter on other end
3. Check continuity for each pin

**Should measure:**
- Pin 3 to Pin 3: Continuous
- Pin 4 to Pin 4: Continuous
- Pin 3 to Pin 4: Open (no connection)

### Step 2: Voltage Test

With power applied:
1. Measure voltage at screw terminals
2. Should see:
   - Terminal 1 vs 2: 0V (both GND)
   - Between CANH and CANL: ~0V when idle

### Step 3: Communication Test

1. Upload Arduino test sketch to both nodes
2. Connect via Ethernet cable
3. Open Serial Monitor on both
4. Press button on Node 1
5. LED on Node 2 should respond!

---

## Example Product Links

**Note:** These are examples, shop around for best prices!

### Amazon (USA):

1. **RJ45 Breakout:**
   - Search: "RJ45 screw terminal adapter"
   - ~$8 for 2-pack

2. **Ethernet Cable:**
   - Any Cat5e/Cat6 cable
   - $5-10 depending on length

3. **120Ω Resistors:**
   - "1/4W resistor kit"
   - $8 for 500+ resistors

### AliExpress (Cheaper, slower shipping):

1. **RJ45 Breakout:** $1-2 each
2. **Ethernet Cable:** $1-3
3. **Resistors:** $2 for 100-pack

### Local Electronics Store:

- RadioShack (if still exists)
- Microcenter
- Fry's Electronics
- Local maker space

---

## Power Over Ethernet (PoE) - Future Upgrade

### Can I power my node through the Ethernet cable?

**YES!** But you need additional components:

**Method 1: Passive PoE (Simple)**
- Use pins 7-8 for DC power (12V/24V)
- Add voltage regulator at node
- Send power from "main" node or injector

**Method 2: Standard PoE (802.3af/at)**
- Use PoE splitter module (~$10)
- Extracts 5V or 12V from PoE
- More complex but standard

**For now: Just use separate power**
Keep it simple! Power from USB on Nucleo board.

---

## Troubleshooting RJ45 Connections

### No Communication

**Check:**
1. ✓ Terminators installed at BOTH ends?
2. ✓ Using pins 3 (CANH) and 4 (CANL)?
3. ✓ Cable is straight-through, not crossover?
4. ✓ GND connected (pin 1 or 2)?

### Intermittent Issues

**Check:**
1. ✓ Cable not damaged?
2. ✓ RJ45 plug fully inserted?
3. ✓ Screw terminals tight?
4. ✓ No loose wires?

### Wrong Pins

If you grabbed a different breakout board, it might use different pins. **Just use a multimeter** to trace which screw terminal goes to which RJ45 pin!

---

## Summary: What to Do Right Now

### Immediate Next Steps:

1. **Order RJ45 breakout board** - $3-5, arrives in days
2. **Buy/find Ethernet cable** - probably have one laying around!
3. **Get 120Ω resistors** - electronics store or Amazon

### When Parts Arrive:

1. **Wire it up** using the simple diagram above
2. **Test** with multimeter
3. **Upload** Arduino sketch
4. **Connect** two nodes
5. **Celebrate** when they communicate! 🎉

---

**Questions about RJ45 setup?** Let me know what you need! 🚀
