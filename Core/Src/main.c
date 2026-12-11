/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* One name per task. TASK_COUNT, last, is the number of tasks. */
typedef enum
{
  TASK_BMI088_READ = 0,
  TASK_SCH16T_READ,
  TASK_RM3100_START,
  TASK_MMC5983_START,
  TASK_RM3100_COLLECT,
  TASK_MMC5983_COLLECT,
  TASK_TEMPERATURES,
  TASK_CALIBRATION,
  TASK_STORAGE,
  TASK_WATCHDOG,
  TASK_COUNT
} task_id_t;

/* One row of the schedule. */
typedef struct
{
  task_id_t id;
  uint32_t period_ticks;   /* runs every this many ticks, never 0      */
  uint32_t offset_ticks;   /* first tick it runs on, less than period  */
} task_entry_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define TICK_MS   (1U)    /* length of one scheduler tick, in milliseconds */

/* Periods and delays: written in milliseconds, converted to ticks. */
#define PERIOD_100HZ        (10U / TICK_MS)
#define PERIOD_1HZ          (1000U / TICK_MS)
#define PERIOD_MAG          (27U / TICK_MS)    /* 27 ms = 37.04 Hz        */
#define MAG_COLLECT_OFFSET  (12U / TICK_MS)    /* 12 ms after the start   */

_Static_assert((10U % TICK_MS) == 0U, "TICK_MS must divide 10 ms exactly");
_Static_assert((27U % TICK_MS) == 0U, "TICK_MS must divide 27 ms exactly");
_Static_assert((12U % TICK_MS) == 0U, "TICK_MS must divide 12 ms exactly");
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static volatile uint32_t g_tick_count;   /* ticks so far; written by SysTick only */
static uint32_t g_ticks_handled;         /* ticks the main loop has dealt with    */
static uint32_t g_task_runs[TASK_COUNT]; /* how often each task has run           */

/* The schedule. Row order is the run order within a tick. */
static const task_entry_t k_task_table[TASK_COUNT] =
{
  /* id                    period         offset             */
  { TASK_BMI088_READ,     PERIOD_100HZ,  0U                 },
  { TASK_SCH16T_READ,     PERIOD_100HZ,  0U                 },
  { TASK_RM3100_START,     PERIOD_MAG,    0U                 },
  { TASK_MMC5983_START,    PERIOD_MAG,    0U                 },
  { TASK_RM3100_COLLECT,   PERIOD_MAG,    MAG_COLLECT_OFFSET },
  { TASK_MMC5983_COLLECT,  PERIOD_MAG,    MAG_COLLECT_OFFSET },
  { TASK_TEMPERATURES,     PERIOD_1HZ,    0U                 },
  { TASK_CALIBRATION,      PERIOD_100HZ,  0U                 },
  { TASK_STORAGE,          PERIOD_100HZ,  0U                 },
  { TASK_WATCHDOG,         PERIOD_100HZ,  0U                 }
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Replaces the HAL's weak function of the same name. SysTick calls it every
 * 1 ms. It keeps the HAL time running and counts scheduler ticks, nothing else. */
void HAL_IncTick(void)
{
  static uint32_t ms_in_tick = 0U;

  uwTick += (uint32_t)uwTickFreq;          /* the HAL's normal job */

  ms_in_tick += (uint32_t)uwTickFreq;
  if (ms_in_tick >= TICK_MS)
  {
    ms_in_tick = 0U;
    g_tick_count++;
  }
}

/* True once for every tick that has not been handled yet. */
static bool tick_pending(void)
{
  bool pending = false;

  if (g_tick_count != g_ticks_handled)     /* a 32-bit read cannot be torn */
  {
    g_ticks_handled++;
    pending = true;
  }
  return pending;
}

/* Check the table once at start-up: every row present, in order, and with a
 * usable period and offset. A missing row is all zeros and fails here. */
static bool schedule_is_valid(void)
{
  bool valid = true;
  uint32_t i;

  for (i = 0U; i < (uint32_t)TASK_COUNT; i++)
  {
    if (((uint32_t)k_task_table[i].id != i) ||
        (k_task_table[i].period_ticks == 0U) ||
        (k_task_table[i].offset_ticks >= k_task_table[i].period_ticks))
    {
      valid = false;
    }
  }
  return valid;
}

/* ---- Tasks. Empty for now. Rule: never wait inside a task. ---- */

static void task_bmi088_read(void)
{
  /* PLACEHOLDER: pick up the last sample, start the next transfer */
}

static void task_sch16t_read(void)
{
  /* PLACEHOLDER: pick up the last sample, start the next transfer */
}

static void task_rm3100_start(void)
{
  /* PLACEHOLDER: start one measurement */
}

static void task_mmc5983_start(void)
{
  /* PLACEHOLDER: start one measurement */
}

static void task_rm3100_collect(void)
{
  /* PLACEHOLDER: read the result if it is ready */
}

static void task_mmc5983_collect(void)
{
  /* PLACEHOLDER: read the result if it is ready */
}

static void task_temperatures(void)
{
  /* PLACEHOLDER: read all temperature sensors */
}

static void task_calibration(void)
{
  /* PLACEHOLDER: one short calibration step */
}

static void task_storage(void)
{
  /* PLACEHOLDER: send data towards the FRAM */
}

static void task_watchdog(void)
{
  /* PLACEHOLDER: refresh the watchdog */
}

/* ---- Dispatcher ---- */

/* Call the function that belongs to one task ID. A switch is used instead of
 * function pointers. */
static void run_task(task_id_t id)
{
  switch (id)
  {
    case TASK_BMI088_READ:     task_bmi088_read();     break;
    case TASK_SCH16T_READ:     task_sch16t_read();     break;
    case TASK_RM3100_START:    task_rm3100_start();    break;
    case TASK_MMC5983_START:   task_mmc5983_start();   break;
    case TASK_RM3100_COLLECT:  task_rm3100_collect();  break;
    case TASK_MMC5983_COLLECT: task_mmc5983_collect(); break;
    case TASK_TEMPERATURES:    task_temperatures();    break;
    case TASK_CALIBRATION:     task_calibration();     break;
    case TASK_STORAGE:         task_storage();         break;
    case TASK_WATCHDOG:        task_watchdog();        break;
    default:                   /* not a task */        break;
  }
}

/* Run every task that is due on this tick, in table order. */
static void run_tick(uint32_t tick)
{
  uint32_t i;

  for (i = 0U; i < (uint32_t)TASK_COUNT; i++)
  {
    if ((tick % k_task_table[i].period_ticks) == k_task_table[i].offset_ticks)
    {
      run_task(k_task_table[i].id);
      g_task_runs[i]++;
    }
  }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  /* USER CODE BEGIN 2 */
  if (!schedule_is_valid())
  {
    Error_Handler();                       /* programming mistake in the table */
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    if (tick_pending())
    {
      run_tick(g_ticks_handled - 1U);      /* first tick is number 0 */
    }
    else
    {
      __WFI();                             /* sleep until the next interrupt */
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE4) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_4;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @param None
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
