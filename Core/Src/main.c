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
#include "main.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "eeprom.h"
#include "ask.h"
#include "ask_hal.h"
#include "stdbool.h"
#include "lcd.h"
#include "stdio.h"
int value ;
char str[16];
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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t inputCode[3] = { 0 };
uint16_t SavedCode[4][3] = { 0 };
bool SaveFlag = 0, ResetFlag = 0;
uint16_t Select = 0;
uint32_t lastSendTime = 0UL;
uint8_t SaveStage = 0; // 0: idle, 1: waiting for ON code, 2: waiting for OFF code
uint32_t saveStageTimestamp = 0;

/////////////////////////////
void delay_us(uint32_t us);
///////////////////////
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
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
	HAL_FLASH_Unlock();
	EE_Init();

//	EE_ReadVariable(0, &Select);

//	EE_ReadVariable(1, &SavedCode[0][0]);
//	EE_ReadVariable(2, &SavedCode[0][1]);
//	EE_ReadVariable(3, &SavedCode[0][2]);

//	EE_ReadVariable(4, &SavedCode[1][0]);
//	EE_ReadVariable(5, &SavedCode[1][1]);
//	EE_ReadVariable(6, &SavedCode[1][2]);
    for (uint8_t c = 0; c < 4; c++) {
        for (uint8_t i = 0; i < 3; i++) {
            EE_ReadVariable(1 + c * 3 + i, &SavedCode[c][i]);
        }
    }

	HAL_FLASH_Lock();

	ask433.fn_init_rx = ask_init_rx433;
	ask433.fn_init_tx = ask_init_tx433;
	ask433.fn_micros = ask_micros_433;
	ask433.fn_read_pin = ask_read_pin_433;
	ask433.fn_write_pin = ask_write_pin_433;
	ask433.fn_delay_ms = ask_delay_ms_433;
	ask433.fn_delay_us = ask_delay_us_433;
	ask_init(&ask433);
		
	lcd_clear();
	lcd_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
			HAL_Delay(10000);
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
			HAL_Delay(100);
//        if (!HAL_GPIO_ReadPin(Save_GPIO_Port, Save_Pin)) {
//            HAL_Delay(50);
//            if (!HAL_GPIO_ReadPin(Save_GPIO_Port, Save_Pin)) {
//                SaveStage = 1;
//                lcd_clear();
//                lcd_gotoxy(0, 0);
//                lcd_puts("Send Code");
//                while (!HAL_GPIO_ReadPin(Save_GPIO_Port, Save_Pin));
//            }
//        }

//        if (ask_available(&ask433)) {
//            ask_read_bytes(&ask433, inputCode);

//            sprintf(str, "%02X,%02X,%02X", inputCode[0], inputCode[1], inputCode[2]);
//            lcd_gotoxy(0, 1);
//            lcd_puts(str);

//            if (SaveStage >= 1 && SaveStage <= 4) {
//                uint8_t index = SaveStage - 1;
//                for (uint8_t i = 0; i < 3; i++) {
//                    SavedCode[index][i] = inputCode[i];
//                }
//                HAL_FLASH_Unlock();
//                for (uint8_t i = 0; i < 3; i++) {
//                    EE_WriteVariable(1 + index * 3 + i, SavedCode[index][i]);
//                    HAL_Delay(10);
//                }
//                HAL_FLASH_Lock();

//                const char *messages[] = {"ON1 Saved", "ON2 Saved", "OFF1 Saved", "OFF2 Saved"};
//                lcd_gotoxy(0, 0);
//                lcd_puts(messages[index]);

//                HAL_Delay(500);
//                SaveStage++;
//                if (SaveStage <= 4) {
//                    const char *prompts[] = {"Send ON2", "Send OFF1", "Send OFF2", ""};
//                    lcd_gotoxy(0, 0);
//                    lcd_puts(prompts[index]);
//                } else {
//                    for (uint8_t i = 0; i < 3; i++) {
//                        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
//                        HAL_Delay(100);
//                        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
//                        HAL_Delay(100);
//                    }
//                    lcd_gotoxy(0, 0);
//                    lcd_puts("Save Done");
//                    SaveStage = 0;
//                }
//            } else if (SaveStage == 0) {
//                uint8_t match_on = 0, match_off = 0;
//                for (uint8_t c = 0; c < 2; c++) {
//                    if (inputCode[0] == SavedCode[c][0] && inputCode[1] == SavedCode[c][1] && inputCode[2] == SavedCode[c][2]) {
//                        match_on = 1;
//                    }
//                }
//                for (uint8_t c = 2; c < 4; c++) {
//                    if (inputCode[0] == SavedCode[c][0] && inputCode[1] == SavedCode[c][1] && inputCode[2] == SavedCode[c][2]) {
//                        match_off = 1;
//                    }
//                }
//                if (match_on) {
//                    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
//                    HAL_GPIO_WritePin(Relay_GPIO_Port, Relay_Pin, GPIO_PIN_SET);
//                    lcd_gotoxy(0, 0);
//                    lcd_puts("LED ON      ");
//										
//									////////////////////////////////////////////Buzzer 
////										uint32_t startTick = HAL_GetTick();
////										while(HAL_GetTick() - startTick < 4000)  // for 2 seconds
////										{
////												HAL_GPIO_TogglePin(Buzzer_GPIO_Port, Buzzer_Pin); // 
////												HAL_Delay(1); // each 1ms switching---> for 500Hz
////										}
////										HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
//										////////////////////////////////////////////////////
//										uint32_t startTick = HAL_GetTick();
//										while(HAL_GetTick() - startTick < 2000)  // 2 ?????
//										{
//											HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);   // High
//											delay_us(500);  // 0.5ms

//											HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET); // Low
//											delay_us(500);  // 0.5ms
//										}
//										
//										////////////////////////////////
//                }
//                if (match_off) {
//                    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
//                    HAL_GPIO_WritePin(Relay_GPIO_Port, Relay_Pin, GPIO_PIN_RESET);
//                    lcd_gotoxy(0, 0);
//                    lcd_puts("LED OFF     ");
//                }
//            }
//            ask_wait(&ask433);
//        }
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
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
}

/* USER CODE BEGIN 4 */

//////////////////////////////////////////////////////
void delay_us(uint32_t us)
{
    us *= (SystemCoreClock / 1000000) / 5;
    while(us--);
}
///////////////////////
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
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
