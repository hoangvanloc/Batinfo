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
#include "can.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "canreg.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern bat_stt1_t     bat_stt1;
extern cell_volt_t    cell_volt;
extern cell_temp_t    cell_temp;
extern alarm_info_t   alarm_info;
extern bat_stt2_t     bat_stt2;
extern all_temp_t     all_temp;
extern bmserr_info_t  bmserr_info;
extern bms_info_t     bms_info;
extern BmsSwSta_t     BmsSwSta;
extern CellVol1_t     CellVol1;
extern CellVol2_t     CellVol2;
extern CellVol3_t     CellVol3;
extern CellVol4_t     CellVol4;
extern CellVol5_t     CellVol5;
extern Ctrl_Info_t    Ctrl_Info;
extern BmsChgInfo_t   BmsChgInfo;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
void CAN_Filter_Config(CAN_HandleTypeDef *hcan)
{
    CAN_FilterTypeDef sFilterConfig;

    sFilterConfig.FilterMode = CAN_FILTERMODE_IDLIST;     // List mode (no masking)
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;   // 32-bit to support Extended IDs
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
    sFilterConfig.FilterActivation = ENABLE;
    sFilterConfig.SlaveStartFilterBank = 14;

    // Helper Macros for Register Mapping
    // Standard: ID shifted left 21 bits
    // Extended: ID shifted left 3 bits + IDE bit (bit 2)
    #define PREP_STD(id) ((uint32_t)(id << 21))
    #define PREP_EXT(id) ((uint32_t)((id << 3) | CAN_ID_EXT))

    // Bank 0: 0x02F4 (Std) & 0x04F4 (Std)
    sFilterConfig.FilterBank = 0;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_STD(0x02F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_STD(0x02F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_STD(0x04F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_STD(0x04F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 1: 0x05F4 (Std) & 0x07F4 (Std)
    sFilterConfig.FilterBank = 1;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_STD(0x05F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_STD(0x05F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_STD(0x07F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_STD(0x07F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 2: 0x18F128F4 (Ext) & 0x18F228F4 (Ext)
    sFilterConfig.FilterBank = 2;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18F128F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18F128F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_EXT(0x18F228F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_EXT(0x18F228F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 3: 0x18F328F4 (Ext) & 0x18F428F4 (Ext)
    sFilterConfig.FilterBank = 3;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18F328F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18F328F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_EXT(0x18F428F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_EXT(0x18F428F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 4: 0x18F528F4 (Ext) & 0x18E028F4 (Ext)
    sFilterConfig.FilterBank = 4;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18F528F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18F528F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_EXT(0x18E028F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_EXT(0x18E028F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 5: 0x18E128F4 (Ext) & 0x18E228F4 (Ext)
    sFilterConfig.FilterBank = 5;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18E128F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18E128F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_EXT(0x18E228F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_EXT(0x18E228F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 6: 0x18E328F4 (Ext) & 0x18E428F4 (Ext)
    sFilterConfig.FilterBank = 6;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18E328F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18E328F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_EXT(0x18E428F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_EXT(0x18E428F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 7: 0x18E528F4 (Ext) & 0x1806E5F4 (Ext)
    sFilterConfig.FilterBank = 7;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18E528F4) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18E528F4));
    sFilterConfig.FilterMaskIdHigh = (uint16_t)(PREP_EXT(0x1806E5F4) >> 16);
    sFilterConfig.FilterMaskIdLow  = (uint16_t)(PREP_EXT(0x1806E5F4));
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);

    // Bank 8: 0x18F0F428 (Ext) ONLY
    sFilterConfig.FilterBank = 8;
    sFilterConfig.FilterIdHigh = (uint16_t)(PREP_EXT(0x18F0F428) >> 16);
    sFilterConfig.FilterIdLow  = (uint16_t)(PREP_EXT(0x18F0F428));
    sFilterConfig.FilterMaskIdHigh = 0; // Unused
    sFilterConfig.FilterMaskIdLow  = 0; // Unused
    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);
}

CAN_RxHeaderTypeDef   RxHeader;
uint8_t               RxData[8];
void handle_standard_id(uint16_t id, uint8_t* data)
{

}
void handle_ext_id(uint32_t id, uint8_t* data)
{

}
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
  {
    Error_Handler();
  }

  if (RxHeader.IDE == CAN_ID_STD) {

	  handle_standard_id(RxHeader.StdId, RxData);
  }
  else if (RxHeader.IDE == CAN_ID_EXT)
  {

	  handle_ext_id(RxHeader.ExtId, RxData);
  }
}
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
  MX_CAN_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
