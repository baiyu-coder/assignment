/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for LED */
osThreadId_t LEDHandle;
const osThreadAttr_t LED_attributes = {
  .name = "LED",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for MOTOR */
osThreadId_t MOTORHandle;
const osThreadAttr_t MOTOR_attributes = {
  .name = "MOTOR",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for BUTTON */
osThreadId_t BUTTONHandle;
const osThreadAttr_t BUTTON_attributes = {
  .name = "BUTTON",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for UART */
osThreadId_t UARTHandle;
const osThreadAttr_t UART_attributes = {
  .name = "UART",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ADC */
osThreadId_t ADCHandle;
const osThreadAttr_t ADC_attributes = {
  .name = "ADC",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for UART_BUF */
osMessageQueueId_t UART_BUFHandle;
const osMessageQueueAttr_t UART_BUF_attributes = {
  .name = "UART_BUF"
};
/* Definitions for safeguard */
osTimerId_t safeguardHandle;
const osTimerAttr_t safeguard_attributes = {
  .name = "safeguard"
};
/* Definitions for datamutex */
osMutexId_t datamutexHandle;
const osMutexAttr_t datamutex_attributes = {
  .name = "datamutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void LED_F(void *argument);
void MOTER_F(void *argument);
void BUTTON_F(void *argument);
void UART_F(void *argument);
void ADC_F(void *argument);
void safeguardCallback(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of datamutex */
  datamutexHandle = osMutexNew(&datamutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* Create the timer(s) */
  /* creation of safeguard */
  safeguardHandle = osTimerNew(safeguardCallback, osTimerOnce, NULL, &safeguard_attributes);

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of UART_BUF */
  UART_BUFHandle = osMessageQueueNew (16, sizeof(uint8_t), &UART_BUF_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of LED */
  LEDHandle = osThreadNew(LED_F, NULL, &LED_attributes);

  /* creation of MOTOR */
  MOTORHandle = osThreadNew(MOTER_F, NULL, &MOTOR_attributes);

  /* creation of BUTTON */
  BUTTONHandle = osThreadNew(BUTTON_F, NULL, &BUTTON_attributes);

  /* creation of UART */
  UARTHandle = osThreadNew(UART_F, NULL, &UART_attributes);

  /* creation of ADC */
  ADCHandle = osThreadNew(ADC_F, NULL, &ADC_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_LED_F */
/**
  * @brief  Function implementing the LED thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_LED_F */
__weak void LED_F(void *argument)
{
  /* USER CODE BEGIN LED_F */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END LED_F */
}

/* USER CODE BEGIN Header_MOTER_F */
/**
* @brief Function implementing the MOTOR thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_MOTER_F */
__weak void MOTER_F(void *argument)
{
  /* USER CODE BEGIN MOTER_F */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END MOTER_F */
}

/* USER CODE BEGIN Header_BUTTON_F */
/**
* @brief Function implementing the BUTTON thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_BUTTON_F */
__weak void BUTTON_F(void *argument)
{
  /* USER CODE BEGIN BUTTON_F */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END BUTTON_F */
}

/* USER CODE BEGIN Header_UART_F */
/**
* @brief Function implementing the UART thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_UART_F */
__weak void UART_F(void *argument)
{
  /* USER CODE BEGIN UART_F */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END UART_F */
}

/* USER CODE BEGIN Header_ADC_F */
/**
* @brief Function implementing the ADC thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ADC_F */
__weak void ADC_F(void *argument)
{
  /* USER CODE BEGIN ADC_F */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END ADC_F */
}

/* safeguardCallback function */
__weak void safeguardCallback(void *argument)
{
  /* USER CODE BEGIN safeguardCallback */

  /* USER CODE END safeguardCallback */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

