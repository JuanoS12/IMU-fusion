/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"      // Main header (contains global definitions)
#include "can.h"       // CAN bus functions
#include "dma.h"       // DMA (Direct Memory Access) functions
#include "i2c.h"       // I2C (Inter-Integrated Circuit) functions
#include "usart.h"     // USART (serial communication) functions
#include "gpio.h"      // GPIO (General Purpose Input/Output) functions
#include "config.h" // Hardware configuration parameters

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <assert.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define LOG(msg)    printf("[LOG] %s\n", msg)
#define ASSERT(expr)    assert(expr)
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
/**
 * @brief  Main entry point for the application.
 *         Initializes hardware and runs the main loop.
 */
int main(void)
{
  /* Step 1: Reset peripherals, initialize Flash interface and Systick timer */
  HAL_Init();

  /* Step 2: Configure the system clock (sets up CPU and bus speeds) */
  SystemClock_Config();

  /* Step 3: Initialize all configured peripherals */
  MX_GPIO_Init();      // Set up input/output pins
  MX_DMA_Init();       // Set up DMA for fast data transfer
  MX_USART1_UART_Init(); // Set up serial communication
  MX_CAN1_Init();      // Set up CAN bus for device communication
  MX_I2C1_Init();      // Set up I2C for sensor communication

  /* Step 4: Main application loop */
  while (1)
  {
    // TODO: Add your application logic here
    // Example: Read sensor data, process it, send results
    // This loop runs forever, handling all real-time tasks
  }
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
/**
 * @brief  Configures the system clock for the microcontroller.
 *         Sets up oscillators and bus speeds.
 */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  // Enable power control clock and set voltage scaling
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  // Configure oscillators (HSI, PLL)
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 160;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler(); // If oscillator config fails, handle error
  }

  // Set up CPU and bus clocks
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler(); // If clock config fails, handle error
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
/**
 * @brief  Handles errors by disabling interrupts and entering infinite loop.
 *         User can add custom error reporting here.
 */
void Error_Handler(void)
{
  __disable_irq(); // Disable all interrupts
  while (1)
  {
    // Optionally blink LED or send error message for debugging
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  printf("Wrong parameters value: file %s on line %lu\r\n", file, line);
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
