/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : app_freertos.c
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
#include "cmsis_os.h"
#include "main.h"
#include "task.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_bridge.h"
#include "tim.h"
#include "wwdg.h"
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
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
    .name = "defaultTask", .priority = (osPriority_t)osPriorityNormal, .stack_size = 128 * 4
};
/* Definitions for resolverAdcTask */
osThreadId_t resolverAdcTaskHandle;
const osThreadAttr_t resolverAdcTask_attributes = {
    .name = "resolverAdcTask",
    .priority = (osPriority_t)osPriorityAboveNormal4,
    .stack_size = 512 * 4
};
/* Definitions for motorCalcTask */
osThreadId_t motorCalcTaskHandle;
const osThreadAttr_t motorCalcTask_attributes = {
    .name = "motorCalcTask", .priority = (osPriority_t)osPriorityHigh4, .stack_size = 512 * 4
};
/* Definitions for canReaderTask */
osThreadId_t canReaderTaskHandle;
const osThreadAttr_t canReaderTask_attributes = {
    .name = "canReaderTask", .priority = (osPriority_t)osPriorityAboveNormal3, .stack_size = 512 * 4
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartResolverAdcTask(void *argument);
void StartMotorCalcTask(void *argument);
void CanReaderTask(void *argument);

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
    /* creation of defaultTask */
    defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

    /* creation of resolverAdcTask */
    resolverAdcTaskHandle = osThreadNew(StartResolverAdcTask, NULL, &resolverAdcTask_attributes);

    /* creation of motorCalcTask */
    motorCalcTaskHandle = osThreadNew(StartMotorCalcTask, NULL, &motorCalcTask_attributes);

    /* creation of canReaderTask */
    canReaderTaskHandle = osThreadNew(CanReaderTask, NULL, &canReaderTask_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */
}

/* USER CODE BEGIN Header_StartDefaultTask */
// MARK: TASKS
/**
 * @brief  Function implementing the defaultTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument) {
    /* USER CODE BEGIN StartDefaultTask */
    /* Infinite loop */
    for (;;) {
        osDelay(10);

        if (HAL_WWDG_Refresh(&hwwdg) != HAL_OK) {
            Error_Handler();
        }
    }
    /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartResolverAdcTask */
/**
 * @brief Function implementing the resolverAdcTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartResolverAdcTask */
void StartResolverAdcTask(void *argument) {
    /* USER CODE BEGIN StartResolverAdcTask */
    /* Infinite loop */
    for (;;) {
        osDelay(1);
    }
    /* USER CODE END StartResolverAdcTask */
}

/* USER CODE BEGIN Header_StartMotorCalcTask */
/**
 * @brief Function implementing the motorCalcTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartMotorCalcTask */
void StartMotorCalcTask(void *argument) {
    /* USER CODE BEGIN StartMotorCalcTask */
    __HAL_TIM_CLEAR_FLAG(&htim7, TIM_FLAG_UPDATE);
    if (HAL_TIM_Base_Start_IT(&htim7) != HAL_OK) {
        Error_Handler();
    }

    /* Infinite loop */
    for (;;) {
        uint32_t flags = osThreadFlagsWait(1U, osFlagsWaitAny, osWaitForever);
        if ((flags & osFlagsError) != 0U) {
            // Handle error
            Error_Handler();
        }

        app_ResolverAdcTask();
        app_MotorCalcTask();
    }
    /* USER CODE END StartMotorCalcTask */
}

/* USER CODE BEGIN Header_CanReaderTask */
/**
 * @brief Function implementing the canReaderTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_CanReaderTask */
void CanReaderTask(void *argument) {
    /* USER CODE BEGIN CanReaderTask */
    /* Infinite loop */
    for (;;) {
        app_CanReaderTask();
        osDelay(1);
    }
    /* USER CODE END CanReaderTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
