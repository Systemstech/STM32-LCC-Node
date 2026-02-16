/*
 * MCP2515 CAN Controller Driver
 * Register definitions and function prototypes
 */

#ifndef MCP2515_H
#define MCP2515_H

#include <stdint.h>
#include <stdbool.h>

// MCP2515 SPI Commands
#define MCP2515_CMD_RESET       0xC0
#define MCP2515_CMD_READ        0x03
#define MCP2515_CMD_WRITE       0x02
#define MCP2515_CMD_RTS         0x80
#define MCP2515_CMD_READ_STATUS 0xA0
#define MCP2515_CMD_RX_STATUS   0xB0
#define MCP2515_CMD_BIT_MODIFY  0x05

// MCP2515 Registers
#define MCP2515_REG_CANSTAT     0x0E
#define MCP2515_REG_CANCTRL     0x0F
#define MCP2515_REG_CNF3        0x28
#define MCP2515_REG_CNF2        0x29
#define MCP2515_REG_CNF1        0x2A
#define MCP2515_REG_CANINTE     0x2B
#define MCP2515_REG_CANINTF     0x2C
#define MCP2515_REG_EFLG        0x2D

// TX Buffer 0
#define MCP2515_REG_TXB0CTRL    0x30
#define MCP2515_REG_TXB0SIDH    0x31
#define MCP2515_REG_TXB0SIDL    0x32
#define MCP2515_REG_TXB0EID8    0x33
#define MCP2515_REG_TXB0EID0    0x34
#define MCP2515_REG_TXB0DLC     0x35
#define MCP2515_REG_TXB0DATA    0x36

// TX Buffer 1
#define MCP2515_REG_TXB1CTRL    0x40
#define MCP2515_REG_TXB1SIDH    0x41
#define MCP2515_REG_TXB1SIDL    0x42
#define MCP2515_REG_TXB1EID8    0x43
#define MCP2515_REG_TXB1EID0    0x44
#define MCP2515_REG_TXB1DLC     0x45
#define MCP2515_REG_TXB1DATA    0x46

// TX Buffer 2
#define MCP2515_REG_TXB2CTRL    0x50
#define MCP2515_REG_TXB2SIDH    0x51
#define MCP2515_REG_TXB2SIDL    0x52
#define MCP2515_REG_TXB2EID8    0x53
#define MCP2515_REG_TXB2EID0    0x54
#define MCP2515_REG_TXB2DLC     0x55
#define MCP2515_REG_TXB2DATA    0x56

// RX Buffer 0
#define MCP2515_REG_RXB0CTRL    0x60
#define MCP2515_REG_RXB0SIDH    0x61
#define MCP2515_REG_RXB0SIDL    0x62
#define MCP2515_REG_RXB0EID8    0x63
#define MCP2515_REG_RXB0EID0    0x64
#define MCP2515_REG_RXB0DLC     0x65
#define MCP2515_REG_RXB0DATA    0x66

// RX Buffer 1
#define MCP2515_REG_RXB1CTRL    0x70
#define MCP2515_REG_RXB1SIDH    0x71
#define MCP2515_REG_RXB1SIDL    0x72
#define MCP2515_REG_RXB1EID8    0x73
#define MCP2515_REG_RXB1EID0    0x74
#define MCP2515_REG_RXB1DLC     0x75
#define MCP2515_REG_RXB1DATA    0x76

// CANCTRL Register Bits
#define MCP2515_MODE_NORMAL     0x00
#define MCP2515_MODE_SLEEP      0x20
#define MCP2515_MODE_LOOPBACK   0x40
#define MCP2515_MODE_LISTENONLY 0x60
#define MCP2515_MODE_CONFIG     0x80

// CANINTF Register Bits
#define MCP2515_INT_RX0         0x01
#define MCP2515_INT_RX1         0x02
#define MCP2515_INT_TX0         0x04
#define MCP2515_INT_TX1         0x08
#define MCP2515_INT_TX2         0x10
#define MCP2515_INT_ERR         0x20
#define MCP2515_INT_WAK         0x40
#define MCP2515_INT_MERR        0x80

// TXBnCTRL Register Bits
#define MCP2515_TXB_TXREQ       0x08
#define MCP2515_TXB_TXERR       0x10
#define MCP2515_TXB_MLOA        0x20
#define MCP2515_TXB_ABTF        0x40

// RXBnCTRL Register Bits
#define MCP2515_RXB_BUKT        0x04

// CAN Frame Structure
typedef struct {
    uint32_t id;        // 29-bit CAN ID
    uint8_t dlc;        // Data Length Code (0-8)
    uint8_t data[8];    // Data bytes
    bool extended;      // Extended frame flag
    bool rtr;           // Remote transmission request
} MCP2515_CANFrame_t;

// Function Prototypes
bool MCP2515_Init(void);
bool MCP2515_SetBitrate(uint32_t bitrate);
bool MCP2515_SetMode(uint8_t mode);
bool MCP2515_SendFrame(MCP2515_CANFrame_t *frame);
bool MCP2515_ReceiveFrame(MCP2515_CANFrame_t *frame);
bool MCP2515_CheckReceive(void);
uint8_t MCP2515_GetErrorFlags(void);
void MCP2515_ClearRXInterrupt(uint8_t buffer);

// Low-level SPI functions (to be implemented)
void MCP2515_CS_Low(void);
void MCP2515_CS_High(void);
uint8_t MCP2515_SPI_Transfer(uint8_t data);
void MCP2515_Reset(void);
uint8_t MCP2515_ReadRegister(uint8_t address);
void MCP2515_WriteRegister(uint8_t address, uint8_t value);
void MCP2515_ModifyRegister(uint8_t address, uint8_t mask, uint8_t value);
void MCP2515_ReadRegisters(uint8_t address, uint8_t *buffer, uint8_t length);
void MCP2515_WriteRegisters(uint8_t address, uint8_t *buffer, uint8_t length);

#endif // MCP2515_H
