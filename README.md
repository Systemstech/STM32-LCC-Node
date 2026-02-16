# STM32 LCC Node with MCP2515

A complete implementation of an LCC (Layout Command Control / OpenLCB) node using STM32F303RE Nucleo board and MCP2515 CAN controller.

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/platform-STM32F303RE-green.svg)
![Arduino](https://img.shields.io/badge/Arduino-compatible-orange.svg)

## 📋 Overview

This project provides everything you need to build professional LCC nodes for model railroad control and automation:

- ✅ **Complete Arduino sketches** - Easy to use, well-documented
- ✅ **Hardware guides** - Wiring diagrams, RJ45 connections, bus power
- ✅ **Multiple configurations** - USB power, bus power, single/dual RJ45
- ✅ **Example implementations** - Button producers, LED consumers
- ✅ **Professional design** - Daisy-chain capable, industry-standard connectors

## 🚀 Quick Start

### What You Need

**Hardware:**
- STM32F303RE Nucleo board (~$15)
- MCP2515 CAN controller module with TJA1050 transceiver (~$3)
- RJ45 breakout board(s) (~$3 each)
- Jumper wires and breadboard
- Optional: Voltage regulators for bus power (~$5)

**Software:**
- [Arduino IDE](https://www.arduino.cc/en/software) (2.x recommended)
- STM32 board support (instructions in setup guide)
- MCP2515 library by autowp

### Installation

1. **Install Arduino IDE and STM32 support:**
   - Follow [Arduino Setup Guide](docs/ARDUINO_SETUP_GUIDE.md)

2. **Wire your hardware:**
   - See [MCP2515 Wiring Guide](docs/MCP2515_WIRING.md)

3. **Upload test sketch:**
   ```
   Open: arduino/MCP2515_Test_Arduino/MCP2515_Test_Arduino.ino
   Upload to board
   LED blinks 10× fast = Success!
   ```

4. **Upload LCC node sketch:**
   ```
   Open: arduino/LCC_Node_Arduino/LCC_Node_Arduino.ino
   Customize your Node ID (lines 34-36)
   Upload and run!
   ```

## 📁 Project Structure

```
STM32-LCC-Node/
├── arduino/                      # Arduino sketches
│   ├── LCC_Node_Arduino/        # Main LCC node implementation
│   └── MCP2515_Test_Arduino/    # Hardware test sketch
│
├── stm32cube/                    # STM32CubeIDE version (advanced)
│   ├── mcp2515.c/h              # MCP2515 driver
│   ├── lcc_node_mcp2515.c       # LCC protocol layer
│   └── main_mcp2515.c           # Main application
│
├── docs/                         # Documentation
│   ├── ARDUINO_SETUP_GUIDE.md   # Arduino IDE setup
│   ├── ARDUINO_QUICK_REFERENCE.md
│   ├── MCP2515_WIRING.md        # Hardware connections
│   ├── RJ45_CONNECTION_GUIDE.md # RJ45 setup
│   ├── DUAL_RJ45_PASSTHROUGH.md # Daisy-chain wiring
│   ├── BUS_POWERED_NODE.md      # Power from LCC bus
│   └── LCC_PROTOCOL_REFERENCE.md # LCC protocol details
│
├── LICENSE                       # MIT License
└── README.md                    # This file
```

## 🔌 Hardware Configurations

### 1. Basic Setup (USB Power, Single RJ45)
- Power via USB
- Single RJ45 for CAN connection
- Perfect for development

### 2. Bus-Powered Setup
- Power from LCC bus (12V via RJ45)
- LM2596 + AMS1117 voltage regulation
- Fully standalone

### 3. Dual RJ45 Pass-Through
- Two RJ45 jacks (IN/OUT)
- Daisy-chain capability
- Switchable termination

## 📡 Features

- ✅ Node initialization and identification
- ✅ Event producers (buttons, sensors)
- ✅ Event consumers (LEDs, relays)
- ✅ CAN bus at 125 kbps (LCC standard)
- ✅ RJ45 connectors
- ✅ Bus power support

## 📚 Documentation

- [Arduino Setup Guide](docs/ARDUINO_SETUP_GUIDE.md)
- [MCP2515 Wiring](docs/MCP2515_WIRING.md)
- [RJ45 Connections](docs/RJ45_CONNECTION_GUIDE.md)
- [Bus Power](docs/BUS_POWERED_NODE.md)
- [LCC Protocol](docs/LCC_PROTOCOL_REFERENCE.md)

## 📜 License

MIT License - see [LICENSE](LICENSE) file

## 🙏 Acknowledgments

- [STM32duino](https://github.com/stm32duino)
- [autowp/arduino-mcp2515](https://github.com/autowp/arduino-mcp2515)
- [OpenLCB.org](https://openlcb.org)

---

🚂 **Happy model railroading!** 🚂
