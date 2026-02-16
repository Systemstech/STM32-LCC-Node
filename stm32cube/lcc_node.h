/*
 * LCC Node Header File
 * Public API for LCC node functionality
 */

#ifndef LCC_NODE_H
#define LCC_NODE_H

#include <stdint.h>
#include <stdbool.h>

// Public Function Declarations

/**
 * Initialize the LCC node
 * Must be called before using any other LCC functions
 */
void LCC_Node_Init(void);

/**
 * Process LCC messages and events
 * Call this regularly in main loop or from a timer
 */
void LCC_Node_Process(void);

/**
 * Error handler for critical errors
 */
void Error_Handler(void);

#endif // LCC_NODE_H
