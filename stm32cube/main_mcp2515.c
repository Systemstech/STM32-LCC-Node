/*
 * Main Application for LCC Node with MCP2515
 * STM32F303RE Nucleo Board
 * 
 * Hardware Connections:
 * - MCP2515 VCC  → 3.3V
 * - MCP2515 GND  → GND
 * - MCP2515 CS   → PA4
 * - MCP2515 SI   → PA7 (SPI1_MOSI)
 * - MCP2515 SO   → PA6 (SPI1_MISO)
 * - MCP2515 SCK  → PA5 (SPI1_SCK)
 * - MCP2515 INT  → PB0 (optional)
 */

#include "stm32f3xx_hal.h"
#include "lcc_node.h"
#include "mcp2515.h"

// Function Prototypes
static void SystemClock_Config(void);
static void GPIO_Init(void);

/**
 * Main function
 */
int main(void)
{
    // Initialize HAL
    HAL_Init();
    
    // Configure system clock
    SystemClock_Config();
    
    // Initialize GPIO (LED for status)
    GPIO_Init();
    
    // Initialize LCC Node (this also initializes MCP2515)
    LCC_Node_Init();
    
    // Blink LED to indicate successful initialization
    for (int i = 0; i < 6; i++)
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        HAL_Delay(100);
    }
    
    // Main loop
    while (1)
    {
        // Process LCC messages
        LCC_Node_Process();
        
        // Your application code here
        // Examples:
        // - Read sensors
        // - Control outputs
        // - Send events on button press
        // - React to consumed events
        
        // Small delay
        HAL_Delay(10);
    }
}

/**
 * System Clock Configuration
 * Configure to 72 MHz using HSE (8 MHz crystal on Nucleo)
 */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    // Configure the main internal regulator output voltage
    HAL_PWR_EnableBkUpAccess();
    
    // Initialize the RCC Oscillators
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;  // 8MHz * 9 = 72MHz
    
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    
    // Initialize CPU, AHB and APB bus clocks
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;   // 72MHz
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;    // 36MHz
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;    // 72MHz
    
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * GPIO Initialization
 */
static void GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    // Enable GPIO clocks
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    // Configure LED (PA5 on Nucleo board)
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/**
 * SysTick Handler
 */
void SysTick_Handler(void)
{
    HAL_IncTick();
}
