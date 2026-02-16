# MCP2515 Wiring Guide for STM32F303RE

## MCP2515 Overview

The MCP2515 is a **standalone CAN controller** with an SPI interface. Unlike the MCP2551 (which is just a transceiver), the MCP2515 handles all CAN protocol operations and communicates with your MCU via SPI.

## Pin Connections

### MCP2515 Module → STM32F303RE Nucleo

| MCP2515 Pin | Function | STM32 Pin | Notes                           |
|-------------|----------|-----------|----------------------------------|
| VCC         | Power    | 3.3V      | MCP2515 works with 3.3V or 5V   |
| GND         | Ground   | GND       | Common ground                    |
| CS          | Chip Select | PA4    | SPI1_NSS (can use any GPIO)     |
| SI (MOSI)   | SPI Data In | PA7    | SPI1_MOSI                       |
| SO (MISO)   | SPI Data Out | PA6   | SPI1_MISO                       |
| SCK         | SPI Clock | PA5      | SPI1_SCK                        |
| INT         | Interrupt | PB0      | Optional but recommended        |

### Visual Connection Diagram

```
STM32F303RE Nucleo               MCP2515 Module
┌──────────────────┐             ┌──────────────┐
│                  │             │              │
│  [3.3V] ●────────┼─────────────┤● VCC         │
│  [GND]  ●────────┼─────────────┤● GND         │
│                  │             │              │
│  [PA4]  ●────────┼─────────────┤● CS          │
│  [PA7]  ●────────┼─────────────┤● SI (MOSI)   │
│  [PA6]  ●────────┼─────────────┤● SO (MISO)   │
│  [PA5]  ●────────┼─────────────┤● SCK         │
│  [PB0]  ●────────┼─────────────┤● INT         │
│                  │             │              │
│                  │             │ CANH ●───────┼─── To CAN Bus
│                  │             │ CANL ●───────┼─── To CAN Bus
└──────────────────┘             └──────────────┘
```

## Alternative SPI Pins

If you need to use different pins, here are the alternatives for SPI1:

| Signal | Primary | Alternative 1 | Alternative 2 |
|--------|---------|---------------|---------------|
| SCK    | PA5     | PB3           | -             |
| MISO   | PA6     | PB4           | -             |
| MOSI   | PA7     | PB5           | -             |
| CS     | PA4     | Any GPIO      | Any GPIO      |

**You can also use SPI2 or SPI3** - just update the pin definitions in the code.

## Complete Breadboard Layout

```
STM32 Nucleo (CN7/CN10 Headers)        MCP2515 Module
                                       
CN7 Pin Layout:                        
┌─────────────┐                       ┌──────────┐
│ 1  PC10     │                       │   VCC ●──┼── 3.3V
│ 2  PC11     │                       │   GND ●──┼── GND
│ 3  PC12     │                       │    CS ●──┼── PA4
│ 4  PD2      │                       │    SI ●──┼── PA7
│ 5  VDD      │                       │    SO ●──┼── PA6
│ 6  E5V      │                       │   SCK ●──┼── PA5
│ 7  BOOT0    │                       │   INT ●──┼── PB0
│ 8  GND ─────┼───────────────────────┤          │
│ 9  NC       │                       └──────────┘
│10  NC       │
│            ...
│15  PA5 SCK ─┼───────────────────────── SCK
│16  PA6 MISO─┼───────────────────────── SO
│17  PA7 MOSI─┼───────────────────────── SI
│18  PB6      │
│19  PC7      │
│20  PA9      │
│21  PA8      │
│22  PB10     │
│23  PB4      │
│24  PB5      │
│25  PB3      │
└─────────────┘

CN10 Pin Layout:
┌─────────────┐
│ 1  PC9      │
│ 2  PC8      │
│ 3  PB8      │
│ 4  PC6      │
│ 5  PB9      │
│ 6  NC       │
│ 7  NC       │
│ 8  PC5      │
│ 9  U5V      │
│10  NC       │
│11  PA12     │
│12  PA11     │
│13  PB12     │
│14  NC       │
│15  PB11     │
│16  GND      │
│17  PB2      │
│18  PB1      │
│19  PB15     │
│20  PB14     │
│21  PB13     │
│22  AGND     │
│23  PC4      │
│24  PB0 INT ─┼───────────────────────── INT
│25  PA4 CS ──┼───────────────────────── CS
│26  PB7      │
│27  NC       │
│28  PA1      │
│29  PA0      │
│30  NC       │
│31  NC       │
│32  NC       │
│33  3.3V ────┼───────────────────────── VCC
│34  NC       │
│35  NC       │
└─────────────┘
```

## Power Considerations

### 3.3V vs 5V Operation

Most MCP2515 modules support both 3.3V and 5V:

✅ **Use 3.3V** (recommended):
- Connect VCC to STM32's 3.3V pin
- No level shifting needed
- Lower power consumption

⚠️ **If using 5V**:
- Connect VCC to STM32's 5V pin
- MCP2515's MISO output might be 5V
- May need level shifter for MISO to protect STM32

**Check your module's specifications!** Some cheap modules might not have proper 3.3V regulators.

## Jumper Settings (if present)

Some MCP2515 modules have jumpers:

1. **120Ω Termination Jumper**
   - Close: Enables 120Ω termination
   - Open: No termination
   - Set based on your position in CAN network

2. **Voltage Selection Jumper** (rare)
   - May select between 3.3V and 5V operation
   - Check your module's documentation

## Testing the Connection

### Step 1: Visual Check
- Verify all connections are correct
- Check for no shorts between VCC and GND
- Ensure good solder joints if using headers

### Step 2: Power Check
```
1. Power on STM32
2. Measure voltage:
   - VCC pin on MCP2515: Should be ~3.3V
   - Between CANH and CANL: Should be ~0V (recessive)
```

### Step 3: SPI Communication Test
Upload the test code (provided separately) to verify SPI communication.

## Complete Parts List

| Item | Quantity | Example | Cost |
|------|----------|---------|------|
| STM32F303RE Nucleo | 1 | NUCLEO-F303RE | $15 |
| MCP2515 CAN Module | 1 | Various (with TJA1050) | $3-5 |
| Jumper Wires | ~10 | Male-Female | $2 |
| Breadboard | 1 | 400 or 830 point | $3 |
| CAN Cable | As needed | Twisted pair | $5/m |

**Total: ~$25-30**

## Common MCP2515 Module Variants

### Type 1: With TJA1050 Transceiver (Most Common)
```
┌─────────────────────────────┐
│ MCP2515 + TJA1050 Module    │
├─────────────────────────────┤
│ [VCC] [GND] [CS] [SO] [SI]  │
│ [SCK] [INT] [CANH] [CANL]   │
└─────────────────────────────┘
```
✅ This is what you likely have - includes everything needed

### Type 2: MCP2515 Only (Rare)
```
┌─────────────────────────────┐
│ MCP2515 ONLY (no transceiver)│
├─────────────────────────────┤
│ Requires separate TJA1050   │
└─────────────────────────────┘
```
⚠️ If you have this, you need an additional CAN transceiver

## Next Steps

1. Wire up your MCP2515 as shown above
2. Use the updated code files I'll provide
3. The code will use SPI instead of built-in CAN peripheral
4. Much of the LCC logic remains the same - just different hardware interface

## Important Notes

⚠️ **The code I initially provided won't work with MCP2515!**
- That code uses STM32's built-in CAN peripheral
- MCP2515 requires SPI communication
- I'll provide updated code for MCP2515

✅ **Advantages of MCP2515:**
- Can use any STM32, even those without CAN peripheral
- SPI is available on virtually all microcontrollers
- Easy to swap between different MCUs

❌ **Disadvantages:**
- Slightly slower than built-in CAN peripheral
- Requires more pins (4-5 for SPI vs 2 for CAN)
- Additional board to wire up

---

Let me create the updated code for MCP2515 operation!
