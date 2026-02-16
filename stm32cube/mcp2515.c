/*
 * MCP2515 CAN Controller Driver Implementation
 * For STM32F303RE with SPI interface
 */

#include "stm32f3xx_hal.h"
#include "mcp2515.h"
#include <string.h>

// SPI Configuration
#define MCP2515_SPI         SPI1
#define MCP2515_CS_PORT     GPIOA
#define MCP2515_CS_PIN      GPIO_PIN_4

// SPI Handle
static SPI_HandleTypeDef hspi1;

// Internal function prototypes
static void MCP2515_SPI_Init(void);
static void MCP2515_GPIO_Init(void);

/**
 * Initialize MCP2515
 */
bool MCP2515_Init(void)
{
    // Initialize SPI and GPIO
    MCP2515_GPIO_Init();
    MCP2515_SPI_Init();
    
    // Reset MCP2515
    MCP2515_Reset();
    HAL_Delay(10);  // Wait for reset to complete
    
    // Check if MCP2515 is responding
    uint8_t canctrl = MCP2515_ReadRegister(MCP2515_REG_CANCTRL);
    if ((canctrl & 0xE0) != MCP2515_MODE_CONFIG)
    {
        return false;  // MCP2515 not in config mode after reset
    }
    
    // Configure bit timing for 125 kbps @ 8 MHz crystal
    // CNF1: SJW=1, BRP=1 (TQ = 500ns)
    // CNF2: PS2=3TQ, PS1=6TQ, PRSEG=1TQ
    // CNF3: PS2=3TQ
    // Total: 1 + 1 + 6 + 3 = 11TQ per bit -> 8MHz/(2*1*11) = 363kbps
    // For 125kbps: BRP=3 -> 8MHz/(2*3*11) = 121kbps (close enough)
    
    MCP2515_WriteRegister(MCP2515_REG_CNF1, 0x02);  // SJW=1, BRP=3
    MCP2515_WriteRegister(MCP2515_REG_CNF2, 0xB1);  // BTLMODE=1, PS1=6, PRSEG=1
    MCP2515_WriteRegister(MCP2515_REG_CNF3, 0x05);  // PS2=3, WAKFIL=0
    
    // Configure RX buffers to receive all messages (filters off)
    MCP2515_WriteRegister(MCP2515_REG_RXB0CTRL, 0x60);  // Receive all (filters off)
    MCP2515_WriteRegister(MCP2515_REG_RXB1CTRL, 0x60);  // Receive all (filters off)
    
    // Enable interrupts
    MCP2515_WriteRegister(MCP2515_REG_CANINTE, MCP2515_INT_RX0 | MCP2515_INT_RX1);
    
    // Set normal mode
    return MCP2515_SetMode(MCP2515_MODE_NORMAL);
}

/**
 * Set MCP2515 operating mode
 */
bool MCP2515_SetMode(uint8_t mode)
{
    MCP2515_ModifyRegister(MCP2515_REG_CANCTRL, 0xE0, mode);
    
    // Wait for mode change (with timeout)
    uint32_t timeout = HAL_GetTick() + 100;
    while ((MCP2515_ReadRegister(MCP2515_REG_CANSTAT) & 0xE0) != mode)
    {
        if (HAL_GetTick() > timeout)
        {
            return false;  // Timeout
        }
    }
    
    return true;
}

/**
 * Send a CAN frame
 */
bool MCP2515_SendFrame(MCP2515_CANFrame_t *frame)
{
    // Check if TX buffer 0 is free
    uint8_t status = MCP2515_ReadRegister(MCP2515_REG_TXB0CTRL);
    if (status & MCP2515_TXB_TXREQ)
    {
        return false;  // Buffer busy
    }
    
    // Prepare extended ID
    uint8_t sidh = (frame->id >> 21) & 0xFF;
    uint8_t sidl = ((frame->id >> 13) & 0xE0) | 0x08 | ((frame->id >> 16) & 0x03);
    uint8_t eid8 = (frame->id >> 8) & 0xFF;
    uint8_t eid0 = frame->id & 0xFF;
    
    // Write to TX buffer 0
    MCP2515_WriteRegister(MCP2515_REG_TXB0SIDH, sidh);
    MCP2515_WriteRegister(MCP2515_REG_TXB0SIDL, sidl);
    MCP2515_WriteRegister(MCP2515_REG_TXB0EID8, eid8);
    MCP2515_WriteRegister(MCP2515_REG_TXB0EID0, eid0);
    MCP2515_WriteRegister(MCP2515_REG_TXB0DLC, frame->dlc & 0x0F);
    
    // Write data
    MCP2515_WriteRegisters(MCP2515_REG_TXB0DATA, frame->data, frame->dlc);
    
    // Request transmission
    MCP2515_ModifyRegister(MCP2515_REG_TXB0CTRL, MCP2515_TXB_TXREQ, MCP2515_TXB_TXREQ);
    
    return true;
}

/**
 * Receive a CAN frame
 */
bool MCP2515_ReceiveFrame(MCP2515_CANFrame_t *frame)
{
    // Check if RX buffer 0 has data
    uint8_t status = MCP2515_ReadRegister(MCP2515_REG_CANINTF);
    
    uint8_t buffer_offset;
    if (status & MCP2515_INT_RX0)
    {
        buffer_offset = 0x00;  // RX Buffer 0
    }
    else if (status & MCP2515_INT_RX1)
    {
        buffer_offset = 0x10;  // RX Buffer 1
    }
    else
    {
        return false;  // No data
    }
    
    // Read from RX buffer
    uint8_t sidh = MCP2515_ReadRegister(MCP2515_REG_RXB0SIDH + buffer_offset);
    uint8_t sidl = MCP2515_ReadRegister(MCP2515_REG_RXB0SIDL + buffer_offset);
    uint8_t eid8 = MCP2515_ReadRegister(MCP2515_REG_RXB0EID8 + buffer_offset);
    uint8_t eid0 = MCP2515_ReadRegister(MCP2515_REG_RXB0EID0 + buffer_offset);
    uint8_t dlc = MCP2515_ReadRegister(MCP2515_REG_RXB0DLC + buffer_offset);
    
    // Reconstruct extended ID
    frame->id = ((uint32_t)sidh << 21) |
                ((uint32_t)(sidl & 0xE0) << 13) |
                ((uint32_t)(sidl & 0x03) << 16) |
                ((uint32_t)eid8 << 8) |
                eid0;
    
    frame->dlc = dlc & 0x0F;
    frame->extended = (sidl & 0x08) ? true : false;
    frame->rtr = (dlc & 0x40) ? true : false;
    
    // Read data
    MCP2515_ReadRegisters(MCP2515_REG_RXB0DATA + buffer_offset, frame->data, frame->dlc);
    
    // Clear interrupt flag
    if (buffer_offset == 0x00)
    {
        MCP2515_ModifyRegister(MCP2515_REG_CANINTF, MCP2515_INT_RX0, 0);
    }
    else
    {
        MCP2515_ModifyRegister(MCP2515_REG_CANINTF, MCP2515_INT_RX1, 0);
    }
    
    return true;
}

/**
 * Check if there's a received message
 */
bool MCP2515_CheckReceive(void)
{
    uint8_t status = MCP2515_ReadRegister(MCP2515_REG_CANINTF);
    return (status & (MCP2515_INT_RX0 | MCP2515_INT_RX1)) != 0;
}

/**
 * Get error flags
 */
uint8_t MCP2515_GetErrorFlags(void)
{
    return MCP2515_ReadRegister(MCP2515_REG_EFLG);
}

/**
 * Initialize SPI peripheral
 */
static void MCP2515_SPI_Init(void)
{
    // Enable SPI clock
    __HAL_RCC_SPI1_CLK_ENABLE();
    
    hspi1.Instance = SPI1;
    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;  // 72MHz/8 = 9MHz
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial = 7;
    hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
    hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
    
    if (HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * Initialize GPIO for MCP2515
 */
static void MCP2515_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    // Enable GPIO clocks
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    // Configure SPI pins (PA5=SCK, PA6=MISO, PA7=MOSI)
    GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // Configure CS pin (PA4)
    GPIO_InitStruct.Pin = MCP2515_CS_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(MCP2515_CS_PORT, &GPIO_InitStruct);
    
    // CS initially high (inactive)
    HAL_GPIO_WritePin(MCP2515_CS_PORT, MCP2515_CS_PIN, GPIO_PIN_SET);
}

/**
 * CS pin control
 */
void MCP2515_CS_Low(void)
{
    HAL_GPIO_WritePin(MCP2515_CS_PORT, MCP2515_CS_PIN, GPIO_PIN_RESET);
}

void MCP2515_CS_High(void)
{
    HAL_GPIO_WritePin(MCP2515_CS_PORT, MCP2515_CS_PIN, GPIO_PIN_SET);
}

/**
 * SPI transfer
 */
uint8_t MCP2515_SPI_Transfer(uint8_t data)
{
    uint8_t rx_data;
    HAL_SPI_TransmitReceive(&hspi1, &data, &rx_data, 1, 100);
    return rx_data;
}

/**
 * Reset MCP2515
 */
void MCP2515_Reset(void)
{
    MCP2515_CS_Low();
    MCP2515_SPI_Transfer(MCP2515_CMD_RESET);
    MCP2515_CS_High();
}

/**
 * Read single register
 */
uint8_t MCP2515_ReadRegister(uint8_t address)
{
    uint8_t value;
    
    MCP2515_CS_Low();
    MCP2515_SPI_Transfer(MCP2515_CMD_READ);
    MCP2515_SPI_Transfer(address);
    value = MCP2515_SPI_Transfer(0xFF);
    MCP2515_CS_High();
    
    return value;
}

/**
 * Write single register
 */
void MCP2515_WriteRegister(uint8_t address, uint8_t value)
{
    MCP2515_CS_Low();
    MCP2515_SPI_Transfer(MCP2515_CMD_WRITE);
    MCP2515_SPI_Transfer(address);
    MCP2515_SPI_Transfer(value);
    MCP2515_CS_High();
}

/**
 * Modify register bits
 */
void MCP2515_ModifyRegister(uint8_t address, uint8_t mask, uint8_t value)
{
    MCP2515_CS_Low();
    MCP2515_SPI_Transfer(MCP2515_CMD_BIT_MODIFY);
    MCP2515_SPI_Transfer(address);
    MCP2515_SPI_Transfer(mask);
    MCP2515_SPI_Transfer(value);
    MCP2515_CS_High();
}

/**
 * Read multiple registers
 */
void MCP2515_ReadRegisters(uint8_t address, uint8_t *buffer, uint8_t length)
{
    MCP2515_CS_Low();
    MCP2515_SPI_Transfer(MCP2515_CMD_READ);
    MCP2515_SPI_Transfer(address);
    
    for (uint8_t i = 0; i < length; i++)
    {
        buffer[i] = MCP2515_SPI_Transfer(0xFF);
    }
    
    MCP2515_CS_High();
}

/**
 * Write multiple registers
 */
void MCP2515_WriteRegisters(uint8_t address, uint8_t *buffer, uint8_t length)
{
    MCP2515_CS_Low();
    MCP2515_SPI_Transfer(MCP2515_CMD_WRITE);
    MCP2515_SPI_Transfer(address);
    
    for (uint8_t i = 0; i < length; i++)
    {
        MCP2515_SPI_Transfer(buffer[i]);
    }
    
    MCP2515_CS_High();
}
