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

/*
 * ============================================================================
 *  BYU Racing - Inverter Controller : RTOS task layout
 * ============================================================================
 *
 *  Tasks are created by CubeMX in MX_FREERTOS_Init(). Task names, priorities,
 *  stack sizes and entry-function names are set in the .ioc file
 *  (Middleware > FREERTOS > Tasks and Queues), not here.
 *
 *  Task             Priority          Stack   Runs when            Job
 *  ---------------  ----------------  ------  -------------------  -------------------------
 *  motorCalcTask    High4 (highest)   2 KB    every TIM7 tick      resolver angle + motor control
 *  resolverAdcTask  AboveNormal4      2 KB    every 1 ms           PLACEHOLDER - does nothing
 *  canReaderTask    AboveNormal3      2 KB    every 1 ms (poll)    read vehicle CAN bus
 *  defaultTask      Normal (lowest)   512 B   every 10 ms          refresh window watchdog
 *
 *  Stack sizes are in BYTES (CMSIS-RTOS2); CubeMX writes them as words * 4.
 *
 *  Control-loop timing chain
 *  -------------------------
 *    TIM7 update IRQ (main.c, HAL_TIM_PeriodElapsedCallback)
 *      -> osThreadFlagsSet(motorCalcTaskHandle, MOTOR_CALC_TICK_FLAG)
 *      -> motorCalcTask wakes (highest priority, preempts everything else)
 *      -> app_ResolverAdcTask()  : turn resolver samples into rotor angle
 *      -> app_MotorCalcTask()    : control math, update PWM duty
 *      -> back to waiting for the next tick
 *    Control-loop rate = TIM7 update rate (see tim.c / .ioc).
 *
 *  Watchdog
 *  --------
 *  The WWDG is refreshed only from defaultTask, the LOWEST priority task.
 *  If any higher-priority task hogs the CPU, defaultTask starves and the
 *  MCU resets. Note: this does not prove motorCalcTask is still running.
 * ============================================================================
 */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_bridge.h"   /* app_* application entry points                */
#include "tim.h"          /* htim7 - control-loop tick timer               */
#include "wwdg.h"         /* hwwdg - window watchdog                       */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* How often defaultTask refreshes the WWDG. Must land inside the WWDG
 * refresh window configured in MX_WWDG_Init(), or the MCU resets. */
#define WWDG_REFRESH_PERIOD_MS   10U

/* Poll periods for tasks that are not interrupt-driven yet. */
#define CAN_POLL_PERIOD_MS       1U
#define RESOLVER_IDLE_PERIOD_MS  1U

/* MOTOR_CALC_TICK_FLAG is defined in main.h (shared with the TIM7 ISR). */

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
  .name = "defaultTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 128 * 4
};
/* Definitions for resolverAdcTask */
osThreadId_t resolverAdcTaskHandle;
const osThreadAttr_t resolverAdcTask_attributes = {
  .name = "resolverAdcTask",
  .priority = (osPriority_t) osPriorityAboveNormal4,
  .stack_size = 512 * 4
};
/* Definitions for motorCalcTask */
osThreadId_t motorCalcTaskHandle;
const osThreadAttr_t motorCalcTask_attributes = {
  .name = "motorCalcTask",
  .priority = (osPriority_t) osPriorityHigh4,
  .stack_size = 512 * 4
};
/* Definitions for canReaderTask */
osThreadId_t canReaderTaskHandle;
const osThreadAttr_t canReaderTask_attributes = {
  .name = "canReaderTask",
  .priority = (osPriority_t) osPriorityAboveNormal3,
  .stack_size = 512 * 4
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
    /* Called from main() before osKernelStart(). Tasks created below do not
     * run until the scheduler starts. */
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
    /* No mutexes yet. */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
    /* No semaphores yet. motorCalcTask is woken by a thread flag instead. */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
    /* No software timers. TIM7 is started inside StartMotorCalcTask(). */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
    /* No queues yet. */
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
    /* Add threads in the .ioc so CubeMX keeps the definitions above. */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
    /* No event flags/groups yet. */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
// MARK: Tasks
/**
 * @brief  defaultTask - watchdog keeper (lowest priority).
 *
 *         Refreshes the WWDG every WWDG_REFRESH_PERIOD_MS. Because this is
 *         the lowest-priority task, a refresh only happens if every higher
 *         task leaves CPU time free. A stuck or runaway task -> no refresh
 *         -> hardware reset.
 *
 * @note   The WWDG has a window: refreshing too EARLY also resets the MCU.
 *         If you change WWDG_REFRESH_PERIOD_MS or the WWDG settings,
 *         recheck that the refresh still lands inside the window.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
    (void)argument;

    for (;;) {
        osDelay(WWDG_REFRESH_PERIOD_MS);

        if (HAL_WWDG_Refresh(&hwwdg) != HAL_OK) {
            Error_Handler();
        }
    }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartResolverAdcTask */
/**
 * @brief  resolverAdcTask - PLACEHOLDER, currently does nothing.
 *
 *         Resolver processing actually runs inside motorCalcTask via
 *         app_ResolverAdcTask(), so it stays in lockstep with the control
 *         loop. This task only sleeps and uses 2 KB of RAM.
 *
 *         Either give it a real job or delete it in the .ioc
 *         (deleting it here alone will be undone by CubeMX).
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartResolverAdcTask */
void StartResolverAdcTask(void *argument)
{
  /* USER CODE BEGIN StartResolverAdcTask */
    (void)argument;

    for (;;) {
        osDelay(RESOLVER_IDLE_PERIOD_MS);
    }
  /* USER CODE END StartResolverAdcTask */
}

/* USER CODE BEGIN Header_StartMotorCalcTask */
/**
 * @brief  motorCalcTask - the control loop (highest priority).
 *
 *         1. Starts TIM7 (the control-loop tick). It is started here,
 *            not in main(), so the TIM7 ISR can never fire before
 *            motorCalcTaskHandle is valid.
 *         2. Sleeps until the TIM7 ISR sets MOTOR_CALC_TICK_FLAG.
 *         3. On each tick: update rotor angle from the resolver, then
 *            run the motor control math / PWM update.
 *
 * @note   If one iteration takes longer than a TIM7 period, the next
 *         tick is already pending and missed ticks are silently merged
 *         (thread flags do not count). Keep the loop body well under
 *         one TIM7 period; TIM17 (1 us) can be used to measure it.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartMotorCalcTask */
void StartMotorCalcTask(void *argument)
{
  /* USER CODE BEGIN StartMotorCalcTask */
    (void)argument;

    /* Clear any update flag left over from init so the first IRQ is a
     * real period, then start TIM7 with its update interrupt enabled. */
    __HAL_TIM_CLEAR_FLAG(&htim7, TIM_FLAG_UPDATE);
    if (HAL_TIM_Base_Start_IT(&htim7) != HAL_OK) {
        Error_Handler();
    }

    for (;;) {
        /* Block until the next control tick. The flag auto-clears. */
        uint32_t flags = osThreadFlagsWait(MOTOR_CALC_TICK_FLAG,
                                           osFlagsWaitAny,
                                           osWaitForever);
        if ((flags & osFlagsError) != 0U) {
            /* Should never happen with osWaitForever; treat as fatal. */
            Error_Handler();
        }

        app_ResolverAdcTask();   /* resolver samples -> rotor angle/speed */
        app_MotorCalcTask();     /* control math -> TIM1 duty cycles      */
    }
  /* USER CODE END StartMotorCalcTask */
}

/* USER CODE BEGIN Header_CanReaderTask */
/**
 * @brief  canReaderTask - reads the vehicle CAN bus.
 *
 *         Polls app_CanReaderTask() every CAN_POLL_PERIOD_MS. That is
 *         where torque/speed requests from the car are expected to come in.
 *
 * @note   Entry function is named CanReaderTask (not StartCanReaderTask)
 *         because that is what the .ioc says. Rename it there if you want
 *         it consistent with the other tasks.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_CanReaderTask */
void CanReaderTask(void *argument)
{
  /* USER CODE BEGIN CanReaderTask */
    (void)argument;

    for (;;) {
        app_CanReaderTask();
        osDelay(CAN_POLL_PERIOD_MS);
    }
  /* USER CODE END CanReaderTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */