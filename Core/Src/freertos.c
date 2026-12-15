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
#include "mpu6050.h"
#include "stdio.h"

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
extern TIM_HandleTypeDef htim4;
/* USER CODE END Variables */
/* Definitions for startSensorTask */
osThreadId_t startSensorTaskHandle;
const osThreadAttr_t startSensorTask_attributes = {
  .name = "startSensorTask",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for startUartTask */
osThreadId_t startUartTaskHandle;
const osThreadAttr_t startUartTask_attributes = {
  .name = "startUartTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for uartTxDoneSem */
osSemaphoreId_t uartTxDoneSemHandle;
const osSemaphoreAttr_t uartTxDoneSem_attributes = {
  .name = "uartTxDoneSem"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartSensorTask(void *argument);
void StartUartTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of uartTxDoneSem */
  uartTxDoneSemHandle = osSemaphoreNew(1, 1, &uartTxDoneSem_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of startSensorTask */
  startSensorTaskHandle = osThreadNew(StartSensorTask, NULL, &startSensorTask_attributes);

  /* creation of startUartTask */
  startUartTaskHandle = osThreadNew(StartUartTask, NULL, &startUartTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartSensorTask */
/**
  * @brief  Function implementing the startSensorTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartSensorTask */
void StartSensorTask(void *argument)
{
  /* USER CODE BEGIN StartSensorTask */
  mpu6050_data_t mpu_data;
  // char fmt_buf[128];
  // uint8_t uart_div = 0; // 計數器

  MPU6050_Init();
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1); 

  uint32_t tick = osKernelGetTickCount();

  /* Infinite loop */
  for(;;)
  {
    MPU6050_Read(&mpu_data);
    uint32_t pwm_value = MPU_FilterToPWM(&mpu_data);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, pwm_value);

    // if (++uart_div >= 5) {
    //   uart_div = 0;
    //   int len = snprintf(fmt_buf, sizeof(fmt_buf),
    //                       "Acc: X=%.2f, Y=%.2f, Z=%.2f (g) | Gyro: X=%.2f, Y=%.2f, Z=%.2f (deg/s)\r\n",
    //                       mpu_data.ax, mpu_data.ay, mpu_data.az,
    //                       mpu_data.gx, mpu_data.gy, mpu_data.gz);

    //   if (len > 0) {
    //     uint16_t write_len = (len >= sizeof(fmt_buf)) ? (sizeof(fmt_buf) - 1) : (uint16_t)len;
    //     TxRB_Write((uint8_t *)fmt_buf, write_len);
    //   }
    // }
    tick += 20;
    osDelayUntil(tick);
  }
  /* USER CODE END StartSensorTask */
}

/* USER CODE BEGIN Header_StartUartTask */
/**
* @brief Function implementing the startUartTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUartTask */
void StartUartTask(void *argument)
{
  /* USER CODE BEGIN StartUartTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartUartTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

