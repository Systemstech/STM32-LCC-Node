/*
 * LCC (Layout Command Control / OpenLCB) Node Implementation
 * For STM32F303RE with MCP2515 CAN Controller
 * 
 * This implements a basic LCC node using MCP2515 via SPI
 */

#include "stm32f3xx_hal.h"
#include "lcc_node.h"
#include "mcp2515.h"
#include <string.h>
#include <stdbool.h>

// LCC Node Configuration
#define LCC_NODE_ID_HIGH    0x02  // Customize for your node
#define LCC_NODE_ID_MID     0x01
#define LCC_NODE_ID_LOW     0x99AABBCC

// LCC Message Type Identifiers (MTI)
#define MTI_INITIALIZATION_COMPLETE         0x0100
#define MTI_VERIFY_NODE_ID_ADDRESSED        0x0488
#define MTI_VERIFY_NODE_ID_GLOBAL           0x0490
#define MTI_VERIFIED_NODE_ID                0x0170
#define MTI_OPTIONAL_INTERACTION_REJECTED   0x0068
#define MTI_PROTOCOL_SUPPORT_INQUIRY        0x0828
#define MTI_PROTOCOL_SUPPORT_REPLY          0x0668
#define MTI_SIMPLE_NODE_IDENT_INFO          0x0A08
#define MTI_PRODUCER_IDENTIFIED_VALID       0x0544
#define MTI_PRODUCER_IDENTIFIED_INVALID     0x0545

// Node State
static bool node_initialized = false;
static uint16_t node_alias = 0;
static uint64_t node_id = 0;

// Function Prototypes
static void LCC_Send_InitializationComplete(void);
static void LCC_Send_VerifiedNodeID(void);
static void LCC_Process_Message(uint32_t id, uint8_t *data, uint8_t len);
static uint16_t LCC_Generate_Alias(void);
static void LCC_Send_CAN_Frame(uint32_t id, uint8_t *data, uint8_t len);

/**
 * Initialize the LCC Node
 */
void LCC_Node_Init(void)
{
    // Construct full node ID
    node_id = ((uint64_t)LCC_NODE_ID_HIGH << 40) |
              ((uint64_t)LCC_NODE_ID_MID << 32) |
              ((uint64_t)LCC_NODE_ID_LOW);
    
    // Initialize MCP2515
    if (!MCP2515_Init())
    {
        Error_Handler();
    }
    
    // Generate alias for this node
    node_alias = LCC_Generate_Alias();
    
    // Small delay to ensure MCP2515 is ready
    HAL_Delay(100);
    
    // Send initialization complete
    LCC_Send_InitializationComplete();
    
    node_initialized = true;
}

/**
 * Generate a unique alias for this node
 * In production, this should use a proper algorithm
 */
static uint16_t LCC_Generate_Alias(void)
{
    // Simple alias generation - should be based on node ID
    // For production, implement proper alias algorithm
    uint16_t alias = (uint16_t)((node_id >> 24) & 0x0FFF);
    
    // Ensure alias is in valid range (0x001 to 0xFFF)
    if (alias == 0)
        alias = 0x123;
    
    return alias;
}

/**
 * Send Initialization Complete message
 */
static void LCC_Send_InitializationComplete(void)
{
    uint8_t data[6];
    
    // Pack node ID into data
    data[0] = (node_id >> 40) & 0xFF;
    data[1] = (node_id >> 32) & 0xFF;
    data[2] = (node_id >> 24) & 0xFF;
    data[3] = (node_id >> 16) & 0xFF;
    data[4] = (node_id >> 8) & 0xFF;
    data[5] = node_id & 0xFF;
    
    // Create CAN ID with MTI and alias
    uint32_t can_id = ((uint32_t)MTI_INITIALIZATION_COMPLETE << 12) | node_alias;
    
    LCC_Send_CAN_Frame(can_id, data, 6);
}

/**
 * Send Verified Node ID message
 */
static void LCC_Send_VerifiedNodeID(void)
{
    uint8_t data[6];
    
    // Pack node ID into data
    data[0] = (node_id >> 40) & 0xFF;
    data[1] = (node_id >> 32) & 0xFF;
    data[2] = (node_id >> 24) & 0xFF;
    data[3] = (node_id >> 16) & 0xFF;
    data[4] = (node_id >> 8) & 0xFF;
    data[5] = node_id & 0xFF;
    
    // Create CAN ID with MTI and alias
    uint32_t can_id = ((uint32_t)MTI_VERIFIED_NODE_ID << 12) | node_alias;
    
    LCC_Send_CAN_Frame(can_id, data, 6);
}

/**
 * Send a CAN frame using MCP2515
 */
static void LCC_Send_CAN_Frame(uint32_t id, uint8_t *data, uint8_t len)
{
    MCP2515_CANFrame_t frame;
    
    frame.id = id;
    frame.dlc = len;
    frame.extended = true;  // LCC uses extended frames
    frame.rtr = false;
    
    // Copy data
    if (len > 8) len = 8;
    memcpy(frame.data, data, len);
    
    // Send via MCP2515
    if (!MCP2515_SendFrame(&frame))
    {
        // TX buffer full - could implement retry logic here
    }
}

/**
 * Process incoming LCC message
 */
static void LCC_Process_Message(uint32_t id, uint8_t *data, uint8_t len)
{
    // Extract MTI and source alias from CAN ID
    uint16_t mti = (id >> 12) & 0x0FFF;
    uint16_t src_alias = id & 0x0FFF;
    
    switch (mti)
    {
        case MTI_VERIFY_NODE_ID_GLOBAL:
            // Respond with our node ID
            LCC_Send_VerifiedNodeID();
            break;
            
        case MTI_VERIFY_NODE_ID_ADDRESSED:
            // Check if addressed to us
            if (len >= 6)
            {
                uint64_t target_id = ((uint64_t)data[0] << 40) |
                                    ((uint64_t)data[1] << 32) |
                                    ((uint64_t)data[2] << 24) |
                                    ((uint64_t)data[3] << 16) |
                                    ((uint64_t)data[4] << 8) |
                                    data[5];
                
                if (target_id == node_id)
                {
                    LCC_Send_VerifiedNodeID();
                }
            }
            break;
            
        case MTI_PROTOCOL_SUPPORT_INQUIRY:
            // Respond with supported protocols
            // Implementation depends on features
            break;
            
        default:
            // Unknown or unhandled MTI
            break;
    }
}

/**
 * Main processing loop - call this regularly
 */
void LCC_Node_Process(void)
{
    if (!node_initialized)
        return;
    
    // Check for received messages
    if (MCP2515_CheckReceive())
    {
        MCP2515_CANFrame_t frame;
        
        if (MCP2515_ReceiveFrame(&frame))
        {
            // Only process extended frames (LCC standard)
            if (frame.extended)
            {
                LCC_Process_Message(frame.id, frame.data, frame.dlc);
            }
        }
    }
}

/**
 * Send an event (for producers)
 */
void LCC_Send_Event(uint64_t event_id, bool valid)
{
    uint8_t data[8];
    
    // Pack event ID into data bytes
    data[0] = (event_id >> 56) & 0xFF;
    data[1] = (event_id >> 48) & 0xFF;
    data[2] = (event_id >> 40) & 0xFF;
    data[3] = (event_id >> 32) & 0xFF;
    data[4] = (event_id >> 24) & 0xFF;
    data[5] = (event_id >> 16) & 0xFF;
    data[6] = (event_id >> 8) & 0xFF;
    data[7] = event_id & 0xFF;
    
    // Send via CAN
    uint16_t mti = valid ? MTI_PRODUCER_IDENTIFIED_VALID : MTI_PRODUCER_IDENTIFIED_INVALID;
    uint32_t can_id = ((uint32_t)mti << 12) | node_alias;
    
    LCC_Send_CAN_Frame(can_id, data, 8);
}

/**
 * Get node ID
 */
uint64_t LCC_Get_NodeID(void)
{
    return node_id;
}

/**
 * Get node alias
 */
uint16_t LCC_Get_Alias(void)
{
    return node_alias;
}

/**
 * Error Handler
 */
void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
        // Stay here in error state
        // Optional: Toggle LED to indicate error
    }
}
