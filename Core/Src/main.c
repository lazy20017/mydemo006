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
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fifo.h"
#include "morse.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>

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
FIFO_HandleTypeDef rx_fifo;
GameContext_t game_ctx;

/* USER CODE BEGIN PV */
volatile uint8_t beep_interrupt_flag = 0;
volatile uint8_t key1_pressed = 0;
volatile uint8_t key2_pressed = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

void PlaySuccessMusic(void);
void PlayErrorMusic(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void BeepPlay_Active(int tone, int volumeLevel)
{
    if (tone == 0)
    {
        __HAL_TIM_SET_AUTORELOAD(&htim4, 1);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 0);
    }
    else
    {
        int x1 = 20000 / tone;
        __HAL_TIM_SET_AUTORELOAD(&htim4, x1);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, x1 / 2);
        __HAL_TIM_SET_COUNTER(&htim4, 0);
    }
}

void BeepPlay_Passive(int tone, int volumeLevel)
{
    if (tone == 0)
    {
        __HAL_TIM_SET_AUTORELOAD(&htim3, 1);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
    }
    else
    {
        int x1 = 20000 / tone;
        __HAL_TIM_SET_AUTORELOAD(&htim3, x1);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, x1 / 2);
        __HAL_TIM_SET_COUNTER(&htim3, 0);
    }
}

void Beep_Delay_Active(uint32_t ms)
{
    uint32_t start = HAL_GetTick();
    while ((HAL_GetTick() - start) < ms)
    {
        if (beep_interrupt_flag)
        {
            beep_interrupt_flag = 0;
            BeepPlay_Active(0, 0);
            return;
        }
    }
}

void Beep_Delay_Passive(uint32_t ms)
{
    uint32_t start = HAL_GetTick();
    while ((HAL_GetTick() - start) < ms)
    {
        if (beep_interrupt_flag)
        {
            beep_interrupt_flag = 0;
            BeepPlay_Passive(0, 0);
            return;
        }
    }
}

void PlaySuccessMusic(void)
{
	BeepPlay_Passive(523,5);
	Beep_Delay_Passive(80);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
	
	BeepPlay_Passive(659,5);
	Beep_Delay_Passive(80);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
	
	BeepPlay_Passive(784,5);
	Beep_Delay_Passive(80);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
	
	BeepPlay_Passive(1046,5);
	Beep_Delay_Passive(150);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
}

void PlayErrorMusic(void)
{
	BeepPlay_Passive(370,5);
	Beep_Delay_Passive(150);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
	
	BeepPlay_Passive(349,5);
	Beep_Delay_Passive(300);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
	
	BeepPlay_Passive(196,5);
	Beep_Delay_Passive(400);
	BeepPlay_Passive(0,5);
	Beep_Delay_Passive(120);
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
  MX_GPIO_Init();
  MX_RTC_Init();
  MX_TIM6_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
    uint8_t rx_data;
	
	FIFO_Init(&rx_fifo);
	Game_Init(&game_ctx);
    srand(HAL_GetTick());
    HAL_UART_Receive_IT(&huart1, &rx_data, 1);

	HAL_GPIO_WritePin(GPIOE,GPIO_PIN_5,GPIO_PIN_RESET);

	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_2);

	BeepPlay_Active(533,6);

	printf("\r\n========================================\r\n");
	printf("   Morse Code Training System\r\n");
	printf("========================================\r\n");
	printf("Press Key1 to start game\r\n");
	printf("Press Key2 to interrupt/replay\r\n");

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
  {
		// Key2: 打断（最高优先级）或重播
		if (key2_pressed)
		{
			key2_pressed = 0;
			beep_interrupt_flag = 1;
			if (game_ctx.state == GAME_STATE_PLAYING)
			{
				Game_Replay(&game_ctx);
			}
		}

		// Key1: 开始游戏
		if (key1_pressed)
		{
			key1_pressed = 0;
			if (game_ctx.state == GAME_STATE_IDLE || game_ctx.state == GAME_STATE_GAMEOVER)
			{
				Game_Start(&game_ctx);
			}
			else if (game_ctx.state == GAME_STATE_PLAYING)
			{
				Game_Replay(&game_ctx);
			}
		}

		if (!FIFO_IsEmpty(&rx_fifo))
		{
			uint8_t data;
			if (FIFO_Get(&rx_fifo, &data))
			{
				if (data >= 'A' && data <= 'Z')
				{
					if (game_ctx.state == GAME_STATE_PLAYING)
					{
						if (Game_Guess(&game_ctx, data))
						{
							Game_Success(&game_ctx);
						}
						else
						{
							Game_Fail(&game_ctx, data);
						}
					}
				}
			}
		}
		
		if (game_ctx.state == GAME_STATE_GAMEOVER)
		{
			uint32_t gameover_start = HAL_GetTick();
			while ((HAL_GetTick() - gameover_start) < 2000)
			{
				__WFI();
			}
			Game_Reset(&game_ctx);
		}
    
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
