# Quick Start Guide: LCC Node with MCP2515

## What You Need

### Hardware
- ✅ STM32F303RE Nucleo board
- ✅ MCP2515 CAN controller module (with TJA1050 transceiver)
- ✅ Breadboard and jumper wires
- ✅ USB cable for programming
- ✅ CAN bus cable (twisted pair)

### Software
- STM32CubeIDE (recommended) or ARM GCC toolchain
- ST-Link drivers
- Optional: JMRI or other LCC testing tool

## Step 1: Hardware Wiring

Connect your MCP2515 module to the Nucleo board:

```
MCP2515 → STM32F303RE
VCC     → 3.3V
GND     → GND
CS      → PA4
SI      → PA7 (MOSI)
SO      → PA6 (MISO)
SCK     → PA5 (SCK)
INT     → PB0 (optional)
```

**Visual Guide:**
```
                    STM32F303RE
                    Nucleo Board
                    ┌─────────┐
            3.3V ───┤ CN7-16  │
             GND ───┤ CN7-8   │
             PA4 ───┤ CN10-25 │
             PA5 ───┤ CN7-15  │
             PA6 ───┤ CN7-16  │
             PA7 ───┤ CN7-17  │
             PB0 ───┤ CN10-24 │
                    └─────────┘
                         │
                         │ USB Cable
                         ▼
                    Computer
```

## Step 2: Connect to CAN Bus

The MCP2515 module has CANH and CANL pins:

```
MCP2515 CANH → CAN Bus High (typically white/orange wire)
MCP2515 CANL → CAN Bus Low (typically white/green wire)
```

**Important:** 
- Add 120Ω termination resistor if this is the first or last node
- Maximum bus length: 500m @ 125 kbps

## Step 3: Create Your Project

### Using STM32CubeIDE:

1. **Create New Project**
   - File → New → STM32 Project
   - Select "NUCLEO-F303RE" board
   - Name it "LCC_Node_MCP2515"

2. **Copy Source Files**
   Add these files to your project:
   - `mcp2515.h` / `mcp2515.c` - MCP2515 driver
   - `lcc_node.h` / `lcc_node_mcp2515.c` - LCC implementation
   - `main_mcp2515.c` - Main application

3. **Configure in CubeMX** (if needed)
   - Enable SPI1 in Master mode
   - Configure PA4 as GPIO Output (CS pin)
   - Set system clock to 72 MHz

4. **Build**
   - Project → Build All
   - Fix any errors (usually missing includes)

5. **Flash**
   - Run → Debug or Run
   - Program should start automatically

### Using Makefile:

```bash
# Compile
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb \
  -DSTM32F303xE -I./Inc \
  -c mcp2515.c lcc_node_mcp2515.c main_mcp2515.c

# Link and create binary
arm-none-eabi-gcc *.o -o lcc_node.elf
arm-none-eabi-objcopy -O binary lcc_node.elf lcc_node.bin

# Flash using st-flash
st-flash write lcc_node.bin 0x8000000
```

## Step 4: Customize Your Node

Edit `lcc_node_mcp2515.c` to set your unique node ID:

```c
#define LCC_NODE_ID_HIGH    0x02        // Your manufacturer ID
#define LCC_NODE_ID_MID     0x01        // Your product range
#define LCC_NODE_ID_LOW     0x12345678  // Unique serial number
```

**Make sure this is unique on your LCC network!**

## Step 5: Test Your Node

### Basic Test - LED Blink

After programming:
1. The onboard LED (PA5) should blink 6 times rapidly
2. This indicates successful initialization

### Test with Multimeter

Check these voltages on the MCP2515:
- VCC: ~3.3V
- Between CANH and CANL (recessive): ~0V
- CANH to GND: ~2.5V
- CANL to GND: ~2.5V

### Test with LCC Network

If you have other LCC nodes:
1. Connect to the CAN bus
2. Power on your node
3. Other nodes should see "Initialization Complete"
4. Try sending "Verify Node ID" - your node should respond

## Step 6: Add Your Application

### Example: Button Producer

```c
// In main loop
if (button_pressed)
{
    uint64_t event_id = 0x020199AABBCC0001ULL;
    LCC_Send_Event(event_id, true);  // Send button press event
}
```

### Example: LED Consumer

Modify `LCC_Process_Message()` in `lcc_node_mcp2515.c`:

```c
case MTI_PRODUCER_IDENTIFIED_VALID:
    if (len == 8)
    {
        uint64_t event_id = /* extract from data */;
        
        if (event_id == 0x020199AABBCC0010ULL)
        {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        }
    }
    break;
```

## Troubleshooting

### Problem: LED doesn't blink at startup

**Solutions:**
- Check power connections (3.3V and GND)
- Verify SPI wiring
- Check MCP2515 module voltage (should be 3.3V or 5V compatible)

### Problem: No communication on CAN bus

**Check:**
1. MCP2515 crystal frequency - most modules use 8 MHz
2. If different, update CNF registers in `MCP2515_Init()`
3. Verify CANH/CANL connections
4. Check termination resistors (120Ω)

### Problem: SPI not working

**Debug steps:**
1. Add debug code:
```c
uint8_t test = MCP2515_ReadRegister(MCP2515_REG_CANCTRL);
// Should read 0x87 after reset (config mode)
```

2. Check with logic analyzer if available
3. Verify SPI pins are correct
4. Check CS (PA4) toggles during communication

### Problem: Messages received but garbled

**Fix:**
- Adjust MCP2515 bit timing in `MCP2515_Init()`
- Verify crystal frequency on MCP2515 module
- Check for electrical noise on bus

## MCP2515 Crystal Frequencies

Your module might have different crystals:

| Crystal | CNF1 | CNF2 | CNF3 | Notes |
|---------|------|------|------|-------|
| 8 MHz   | 0x02 | 0xB1 | 0x05 | Most common |
| 16 MHz  | 0x00 | 0xF0 | 0x86 | Less common |
| 20 MHz  | 0x00 | 0xBF | 0x07 | Rare |

Check your module documentation or the crystal marking!

## Next Steps

1. ✅ Basic node running → **You are here!**
2. Add event producers (buttons, sensors)
3. Add event consumers (LEDs, relays, servos)
4. Implement configuration memory
5. Add SNIP (Simple Node Information)
6. Join the LCC community for ideas!

## Useful Commands

### Read Node Status
```c
// In main loop, add:
if (HAL_GetTick() % 1000 == 0)
{
    uint8_t errors = MCP2515_GetErrorFlags();
    // Log or display errors
}
```

### Send Periodic Heartbeat
```c
static uint32_t last_heartbeat = 0;

if (HAL_GetTick() - last_heartbeat > 5000)  // Every 5 seconds
{
    LCC_Send_VerifiedNodeID();
    last_heartbeat = HAL_GetTick();
}
```

## Additional Resources

- **MCP2515 Datasheet**: [Microchip Website](https://www.microchip.com)
- **LCC Standard**: [OpenLCB.org](https://openlcb.org)
- **STM32F303 Reference**: [ST Website](https://www.st.com)

## File Summary

Here's what each file does:

| File | Purpose |
|------|---------|
| `mcp2515.h/c` | Low-level SPI driver for MCP2515 |
| `lcc_node.h` | Public API for LCC node |
| `lcc_node_mcp2515.c` | LCC protocol using MCP2515 |
| `main_mcp2515.c` | Application entry point |
| `MCP2515_WIRING.md` | Detailed wiring guide |
| This file | Quick start guide |

---

**You're now ready to build your LCC node!** 🚂

If you run into issues, check the troubleshooting section or consult the detailed wiring guide.

Happy model railroading! 🎉
