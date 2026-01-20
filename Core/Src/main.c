/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
ADC_HandleTypeDef hadc1;

DAC_HandleTypeDef hdac1;

I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim16;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
uint8_t middle_button = 0;
uint8_t left_button = 0;
uint8_t right_button = 0;
uint32_t lastPressedMid = 0;
uint32_t lastPressedLeft = 0;
uint32_t lastPressedRight = 0;
uint32_t lastStrobe = 0;
uint8_t prevMid = 1;
uint8_t prevLeft = 1;
uint8_t prevRight = 1;
uint8_t rxBuf[1];
uint32_t ADCoriginal;
uint32_t ADCconverted;
uint32_t ADCconvertedsquared;
int mode = 0;
uint8_t modeEmergency = 0;
int sliderPrev = -10;
uint16_t ADCAveragebuf[100] = {0};
uint16_t AverageCounter = 0;
uint16_t AverageSum = 0;
uint16_t ADCAverage = 0;
uint8_t sliderChanged = 0;
char SystemState[19] = "#:MF:000:000:000:$\n";
char SystemStateTemp[19] = "#:MF:000:000:000:$\n";
char SystemStateMood[19] = "#:MF:000:000:000:$\n";
uint8_t OnState = 0;
char CustomMsg[3] = "SOS";
char SOSMsg[3] = "SOS";
//Uart variables
uint8_t cur_indicator = 0;
char message[19] = {0};
uint8_t message_complete = 0;
uint16_t State = 0;
uint16_t RedLED = 0;
uint16_t GreenLED= 0;
uint16_t BlueLED = 0;
uint16_t Param1 = 0;
uint8_t StrobeOn = 0;
//DAC
float DacTemp;
uint16_t Dac;
char MorseBuf[37][11] = {{". -"}, {"- . . ."}, {"- . - ."}, {"- . ."}, {"."}, {". . - ."}, {"- - ."}, {". . . ."}, {". ."}, {". - - -"}, {"- . -"}, {". - . ."}, {"- -"}, {"- ."}, {"- - -"}, {". - - ."}, {"- - . -"}, {". - ."}, {". . ."}, {"-"}, {". . -"}, {". . . -"}, {". - -"}, {"- . . -"}, {"- . - -"}, {"- - . ."}, {". - - - -"}, {". . - - -"}, {". . . - -"}, {". . . . -"}, {". . . . ."}, {"- . . . ."}, {"- - . . ."}, {"- - - . ."}, {"- - - - ."}, {"- - - - -"}};
char MorseRef[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890";
uint8_t MorseMsgCount = 0;
uint8_t letterPos = 0;
uint8_t MorsePos = 0;
uint8_t MorseOn = 0;
uint8_t TimeUnit = 0;
uint32_t lastMorse = 0;
int ReadyFlag = 0;
uint32_t  elapsedTime;
uint32_t maxElapsedTime;
uint32_t minElapsedTime;
uint32_t aveElapsedTime;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_ADC1_Init(void);
static void MX_DAC1_Init(void);
static void MX_TIM3_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM16_Init(void);
/* USER CODE BEGIN PFP */
void store_message();
void ADC();
void UART();
void Buttons();
void Slider();
void ModeSet();
void EModeSet();
void Strobe();
void SOSfunc();
void Customfunc();
void StatusLED();
void MainLED();
void waitForReady();
extern void Touchpad();
extern void initialise();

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
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_DAC1_Init();
  MX_TIM3_Init();
  MX_I2C1_Init();
  MX_TIM16_Init();
  /* USER CODE BEGIN 2 */
  HAL_GPIO_WritePin(GPIOA, Trackpad_Reset_Pin, 0);
  HAL_Delay(10);
  HAL_GPIO_WritePin(GPIOA, Trackpad_Reset_Pin, 1);
  initialise();


  char studnum[13] = "#:23551127:$\n";
  HAL_UART_Transmit(&huart2, (uint8_t*)studnum, 13, 100);
  HAL_UART_Receive_IT(&huart2, rxBuf, 1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
  HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	  // While loop statistics code used was acquired from DesignE314_2023_PDD_v0.7//

	  // Prepare timer 17 to get execution time statistics
	  __HAL_TIM_SET_COUNTER(&htim16, 0); // Reset the counter
	  HAL_TIM_Base_Start(&htim16); // Start Timer16 to get cycle time in usec

	  // User functions
	  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
	  ADC();
	  UART();
	  if(mode != 2){
		  Slider();
	  }
	  Touchpad();
	  Buttons();
	  StatusLED();
	  MainLED();

	  // Gather execution time statistics
	  HAL_TIM_Base_Stop(&htim16); // Stop Timer16
	  elapsedTime = __HAL_TIM_GET_COUNTER(&htim16);
	  if (elapsedTime > maxElapsedTime) // Update the maximum stats
	  maxElapsedTime = elapsedTime;
	  if (elapsedTime < minElapsedTime) // Update the minimum stats
	  minElapsedTime = elapsedTime;
	  // Average stats: Discrete IIR filter with 1/100 bandwidth
	  aveElapsedTime = 0.99 * aveElapsedTime + 0.01 * elapsedTime;
	  __WFI(); // Wait for the next interrupt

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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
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
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART2|RCC_PERIPHCLK_I2C1
                              |RCC_PERIPHCLK_TIM16|RCC_PERIPHCLK_ADC12
                              |RCC_PERIPHCLK_TIM34;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  PeriphClkInit.Adc12ClockSelection = RCC_ADC12PLLCLK_DIV1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  PeriphClkInit.Tim16ClockSelection = RCC_TIM16CLK_HCLK;
  PeriphClkInit.Tim34ClockSelection = RCC_TIM34CLK_HCLK;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief DAC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC1_Init(void)
{

  /* USER CODE BEGIN DAC1_Init 0 */

  /* USER CODE END DAC1_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC1_Init 1 */

  /* USER CODE END DAC1_Init 1 */

  /** DAC Initialization
  */
  hdac1.Instance = DAC1;
  if (HAL_DAC_Init(&hdac1) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_DISABLE;
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC1_Init 2 */

  /* USER CODE END DAC1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x0000020B;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 512;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief TIM16 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM16_Init(void)
{

  /* USER CODE BEGIN TIM16_Init 0 */

  /* USER CODE END TIM16_Init 0 */

  /* USER CODE BEGIN TIM16_Init 1 */

  /* USER CODE END TIM16_Init 1 */
  htim16.Instance = TIM16;
  htim16.Init.Prescaler = 71;
  htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim16.Init.Period = 65535;
  htim16.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim16.Init.RepetitionCounter = 0;
  htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM16_Init 2 */

  /* USER CODE END TIM16_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 57600;
  huart2.Init.WordLength = UART_WORDLENGTH_9B;
  huart2.Init.StopBits = UART_STOPBITS_2;
  huart2.Init.Parity = UART_PARITY_EVEN;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LED_D5_Pin|LED_D2_Pin|LED_D3_Pin|LED_D4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Trackpad_Reset_GPIO_Port, Trackpad_Reset_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : Middle_Button_Pin Left_Button_Pin Right_Button_Pin */
  GPIO_InitStruct.Pin = Middle_Button_Pin|Left_Button_Pin|Right_Button_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_D5_Pin LED_D2_Pin LED_D3_Pin LED_D4_Pin */
  GPIO_InitStruct.Pin = LED_D5_Pin|LED_D2_Pin|LED_D3_Pin|LED_D4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : Trackpad_Ready_Pin */
  GPIO_InitStruct.Pin = Trackpad_Ready_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(Trackpad_Ready_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Trackpad_Reset_Pin */
  GPIO_InitStruct.Pin = Trackpad_Reset_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Trackpad_Reset_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

}

/* USER CODE BEGIN 4 */
void ADC(){
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
	ADCoriginal = HAL_ADC_GetValue(&hadc1);
	ADCconverted = (ADCoriginal/(8));
	ADCconvertedsquared= ADCconverted*ADCconverted;
	ADCconverted = -10.5416 + 0.715*ADCconverted + (6.4144/10000)*ADCconvertedsquared;
	if (ADCconverted > 512){
		ADCconverted = 512;
	}
	if (ADCconverted < 1){
		ADCconverted = 1;
	}
}

void Slider(){
	ADCAveragebuf[AverageCounter] = ADCconverted;
	for (int j = 0; j<=100; j++){
		AverageSum = AverageSum + ADCAveragebuf[j];
	}
	ADCAverage = AverageSum/100;
	if(abs(ADCAverage - sliderPrev) > 10){
		sliderPrev = ADCAverage;
		if(OnState == 1){
			SystemState[5] = 48 + (ADCconverted / 100);
			SystemState[6] = 48 + ((ADCconverted % 100) / 10);
			SystemState[7] = 48 + (((ADCconverted % 100) % 10));
		}
		SystemStateTemp[5] = 48 + (ADCconverted / 100);
		SystemStateTemp[6] = 48 + ((ADCconverted % 100) / 10);
		SystemStateTemp[7] = 48 + (((ADCconverted % 100) % 10));
		sliderChanged = 1;
	}
	AverageCounter++;

	if(AverageCounter == 100){
			AverageCounter = 0;
	}
	AverageSum = 0;
	ADCAverage = 0;

}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
		store_message();
		HAL_UART_Receive_IT(&huart2, rxBuf, 1);
}

void store_message(){
	if(rxBuf[0] == 35){
		cur_indicator = 0;
		message[cur_indicator] = rxBuf[0];
		cur_indicator++;
	} else if(rxBuf[0] != 10){
		message[cur_indicator] = rxBuf[0];
		cur_indicator++;
	} else if (rxBuf[0] == 10){
		message[cur_indicator] = rxBuf[0];
		message_complete=1;
	}
}

void UART(){
	if(message_complete == 1){
	  if (message[5] == 36){
		  if ((message[0] == 35) && (message[1] == 58) && (message[4] == 58)){
			  HAL_UART_Transmit(&huart2, (uint8_t*)SystemState, 19, 50);
		  }
	  }
	  if (message[17] == 36){
		  if ((message[0] == 35) && (message[1] == 58) && (message[4] == 58) && (message[8] == 58) && (message[12] == 58) && (message[16] == 58)){
			  ModeSet();
			  SystemState[5] = message[5];
			  SystemState[6] = message[6];
			  SystemState[7] = message[7];
			  SystemState[9] = message[9];
			  SystemState[10] = message[10];
			  SystemState[11] = message[11];
			  SystemState[13] = message[13];
			  SystemState[14] = message[14];
			  SystemState[15] = message[15];
			  if((mode == 0) || mode == 1){
				  SystemStateTemp[5] = message[5];
				  SystemStateTemp[6] = message[6];
				  SystemStateTemp[7] = message[7];
				  SystemStateTemp[9] = message[9];
				  SystemStateTemp[10] = message[10];
				  SystemStateTemp[11] = message[11];
				  SystemStateTemp[13] = message[13];
				  SystemStateTemp[14] = message[14];
				  SystemStateTemp[15] = message[15];
			  }
			  if (mode == 1){
				  EModeSet();
				  if (modeEmergency == 2){
					  CustomMsg[0] =  SystemState[13];
					  CustomMsg[1] =  SystemState[14];
					  CustomMsg[2] =  SystemState[15];
				  }
				  if (((message[13] == 48) && (message[14] == 48) && (message[15] == 48))){
					  CustomMsg[0] = SOSMsg[0];
					  CustomMsg[1] = SOSMsg[1];
					  CustomMsg[2] = SOSMsg[2];
				  }
			  }
		  }
		  if((((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + (SystemState[7] - 48)) == 0){
			  OnState = 0;
		  }
		  else{
			  OnState = 1;
		  }
		  if(mode == 2){
			  if(((((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + (SystemState[7] - 48)) == 0) && ((((SystemState[9] - 48) * 100) + ((SystemState[10] - 48) * 10) + (SystemState[11] - 48)) == 0) && ((((SystemState[13] - 48) * 100) + ((SystemState[14] - 48) * 10) + (SystemState[15] - 48)) == 0)){
				  OnState = 0;
			  }
			  else{
				  OnState = 1;
				  SystemStateMood[5] = message[5];
				  SystemStateMood[6] = message[6];
				  SystemStateMood[7] = message[7];
				  SystemStateMood[9] = message[9];
				  SystemStateMood[10] = message[10];
				  SystemStateMood[11] = message[11];
				  SystemStateMood[13] = message[13];
				  SystemStateMood[14] = message[14];
				  SystemStateMood[15] = message[15];
			  }
		  }
	  }
	  for(int i = 0; i <= 18; i++){
		  message[i] = 48;
	  }
	  message_complete = 0;
	}

}

void ModeSet(){
	if((message[2] == 77) && (message[3] == 70)){
		mode = 0;
		SystemState[2] = 77;
		SystemState[3] = 70;
	}
	if((message[2] == 77) && (message[3] == 69)){
		mode = 1;
		SystemState[2] = 77;
		SystemState[3] = 69;
	}
	if((message[2] == 77) && (message[3] == 77)){
		mode = 2;
		SystemState[2] = 77;
		SystemState[3] = 77;
	}
}

void EModeSet(){
	if((message[9] == 48) && (message[10] == 48) && (message[11] == 48)){
		if(((message[13] == 83) && (message[14] == 79) && (message[15] == 83)) || ((message[13] == 48) && (message[14] == 48) && (message[15] == 48))){
			modeEmergency = 1;
		}
		else{
			modeEmergency = 2;
		}

	}
	else{
		modeEmergency = 0;
	}
}

void Buttons(){
  if (left_button){
	   mode += 1;
	   if (mode == 3){
		   mode = 0;
	   }
	   if (mode == 0){
		   SystemState[2] = 77;
		   SystemState[3] = 70;
		   SystemState[5] = 48;
		   SystemState[6] = 48;
		   SystemState[7] = 48;
		   SystemState[9] = 48;
		   SystemState[10] = 48;
		   SystemState[11] = 48;
		   SystemState[13] = 48;
		   SystemState[14] = 48;
		   SystemState[15] = 48;
		   htim3.Instance->CCR1 = 1;
		   htim3.Instance->CCR2 = 1;
		   htim3.Instance->CCR4 = 1;
		   OnState = 0;
	   }
	   if (mode == 1){
		   modeEmergency = 0;
		   SystemState[2] = 77;
		   SystemState[3] = 69;
		   SystemState[5] = 48;
		   SystemState[6] = 48;
		   SystemState[7] = 48;
		   SystemState[9] = 53;
		   SystemState[10] = 49;
		   SystemState[11] = 50;
		   SystemState[13] = SOSMsg[0];
		   SystemState[14] = SOSMsg[1];
		   SystemState[15] = SOSMsg[2];
		   htim3.Instance->CCR1 = 1;
		   htim3.Instance->CCR2 = 1;
		   htim3.Instance->CCR4 = 1;
		   OnState = 0;
	   }
	   if (mode == 2){
		   SystemState[2] = 77;
		   SystemState[3] = 77;
		   SystemState[5] = 48;
		   SystemState[6] = 48;
		   SystemState[7] = 48;
		   SystemState[9] = 48;
		   SystemState[10] = 48;
		   SystemState[11] = 48;
		   SystemState[13] = 48;
		   SystemState[14] = 48;
		   SystemState[15] = 48;

		   SystemStateMood[5] = 49;
		   SystemStateMood[6] = 50;
		   SystemStateMood[7] = 56;
		   SystemStateMood[9] = 49;
		   SystemStateMood[10] = 50;
		   SystemStateMood[11] = 56;
		   SystemStateMood[13] = 49;
		   SystemStateMood[14] = 50;
		   SystemStateMood[15] = 56;
		   Dac = 1;
		   HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		   htim3.Instance->CCR3 = 1;
		   OnState = 0;
	   }

	   left_button = 0;
  }
  //Switching between emergency modes
  if(mode == 1){
	  if (right_button){
		  modeEmergency += 1;
		  if (modeEmergency == 3){
			  modeEmergency = 0;
		  }
		  if (modeEmergency == 0){
			  SystemState[9] = 53;
			  SystemState[10] = 49;
			  SystemState[11] = 50;
			  SystemState[13] = SOSMsg[0];
			  SystemState[14] = SOSMsg[1];
			  SystemState[15] = SOSMsg[2];
		  }
		  if (modeEmergency == 1){
			  SystemState[9] = 48;
			  SystemState[10] = 48;
			  SystemState[11] = 48;
			  SystemState[13] = SOSMsg[0];
			  SystemState[14] = SOSMsg[1];
			  SystemState[15] = SOSMsg[2];
			  MorseMsgCount = 0;
			  letterPos = 0;
			  MorsePos = 0;
			  MorseOn = 0;
			  TimeUnit = 0;
		  }
		  if (modeEmergency == 2){
			  SystemState[9] = 48;
			  SystemState[10] = 48;
			  SystemState[11] = 48;
			  SystemState[13] = CustomMsg[0];
			  SystemState[14] = CustomMsg[1];
			  SystemState[15] = CustomMsg[2];
			  MorseMsgCount = 0;
			  letterPos = 0;
			  MorsePos = 0;
			  MorseOn = 0;
			  TimeUnit = 0;
					  }

		  right_button = 0;
	  }
  }


  if (middle_button) {
	  if (OnState == 0){
		  OnState = 1;
		  if (mode == 0){
			  SystemState[5] = SystemStateTemp[5];
			  SystemState[6] = SystemStateTemp[6];
			  SystemState[7] = SystemStateTemp[7];
		  }
		  if (mode == 1){
			  SystemState[5] = SystemStateTemp[5];
			  SystemState[6] = SystemStateTemp[6];
			  SystemState[7] = SystemStateTemp[7];
			  MorseMsgCount = 0;
			  letterPos = 0;
			  MorsePos = 0;
			  MorseOn = 0;
			  TimeUnit = 0;
		  }
		  if (mode == 2){
			  SystemState[5] = SystemStateMood[5];
			  SystemState[6] = SystemStateMood[6];
			  SystemState[7] = SystemStateMood[7];
			  SystemState[9] = SystemStateMood[9];
			  SystemState[10] = SystemStateMood[10];
			  SystemState[11] = SystemStateMood[11];
			  SystemState[13] = SystemStateMood[13];
			  SystemState[14] = SystemStateMood[14];
			  SystemState[15] = SystemStateMood[15];
		  }
	  }
	  else{
		  OnState = 0;
		  if (mode == 0){
			  SystemState[5] = 48;
			  SystemState[6] = 48;
			  SystemState[7] = 48;
			  Dac = 1;
			  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
			  htim3.Instance->CCR3 = 1;

		  }
		  if (mode == 1){
			  SystemState[5] = 48;
			  SystemState[6] = 48;
			  SystemState[7] = 48;
			  Dac = 1;
			  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
			  htim3.Instance->CCR3 = 1;

		  }
		  if (mode == 2){
			  SystemState[5] = 48;
			  SystemState[6] = 48;
			  SystemState[7] = 48;
			  SystemState[9] = 48;
			  SystemState[10] = 48;
			  SystemState[11] = 48;
			  SystemState[13] = 48;
			  SystemState[14] = 48;
			  SystemState[15] = 48;
			  htim3.Instance->CCR1 = 1;
			  htim3.Instance->CCR2 = 1;
			  htim3.Instance->CCR4 = 1;
		  }
	  }
	  middle_button = 0;
  }
}

void StatusLED(){
	if(mode == 0){
		HAL_GPIO_WritePin(GPIOB, LED_D2_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, LED_D3_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, LED_D4_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, LED_D5_Pin, 0);
	}

	if(mode == 1){
		if(modeEmergency == 0){
			HAL_GPIO_WritePin(GPIOB, LED_D2_Pin, 0);
			HAL_GPIO_WritePin(GPIOB, LED_D3_Pin, 1);
			HAL_GPIO_WritePin(GPIOB, LED_D4_Pin, 0);
			HAL_GPIO_WritePin(GPIOB, LED_D5_Pin, 0);
		}
		if((modeEmergency == 1) || (modeEmergency == 2)){
			HAL_GPIO_WritePin(GPIOB, LED_D2_Pin, 0);
			HAL_GPIO_WritePin(GPIOB, LED_D3_Pin, 1);
			HAL_GPIO_WritePin(GPIOB, LED_D4_Pin, 0);
			HAL_GPIO_WritePin(GPIOB, LED_D5_Pin, 1);
		}

	}

	if(mode == 2){
		HAL_GPIO_WritePin(GPIOB, LED_D2_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, LED_D3_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, LED_D4_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, LED_D5_Pin, 0);
	}
}

void MainLED(){
 if(mode == 0){
		State = 0;
		State = (((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + ((SystemState[7] - 48)));
		DacTemp = State*4095/512;
		Dac = DacTemp/1;
		if(State == 0){
			Dac = 1;
			State = 1;
		}
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = State;
		htim3.Instance->CCR1 = 1;
		htim3.Instance->CCR2 = 1;
		htim3.Instance->CCR4 = 1;
  }
  if(mode == 1){
		State = 0;
		State = (((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + ((SystemState[7] - 48)));
		if(modeEmergency == 0){
				Param1 = 0;
				Param1 = ((SystemState[9] - 48)*100 + (SystemState[10] - 48)*10 + SystemState[11] - 48);
				Strobe();
				htim3.Instance->CCR1 = 1;
				htim3.Instance->CCR2 = 1;
				htim3.Instance->CCR4 = 1;
		}
		if(modeEmergency == 1){
			SOSfunc();
		    htim3.Instance->CCR1 = 1;
		    htim3.Instance->CCR2 = 1;
		    htim3.Instance->CCR4 = 1;
		}
		if(modeEmergency == 2){
			Customfunc();
			htim3.Instance->CCR1 = 1;
			htim3.Instance->CCR2 = 1;
			htim3.Instance->CCR4 = 1;
		}
  }
  if(mode == 2){
	  RedLED = 0;
	  GreenLED = 0;
	  BlueLED = 0;
	  RedLED = (((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + ((SystemState[7] - 48)));
	  GreenLED = (((SystemState[9] - 48) * 100) + ((SystemState[10] - 48) * 10) + ((SystemState[11] - 48)));
	  BlueLED = (((SystemState[13] - 48) * 100) + ((SystemState[14] - 48) * 10) + ((SystemState[15] - 48)));
	  htim3.Instance->CCR1 = RedLED;
	  htim3.Instance->CCR2 = GreenLED;
	  htim3.Instance->CCR4 = BlueLED;
	  htim3.Instance->CCR3 = 1;
  }
}

void SOSfunc(){
	if(MorseOn == 1){
		DacTemp = State*4095/512;
		Dac = DacTemp/1;
		if(State == 0){
			Dac = 1;
			State = 1;
		}
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = State;
	}
	if(MorseOn == 0){
		Dac = 1;
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = 1;
	}
	if((HAL_GetTick() - lastMorse) >= (512*TimeUnit)){
		if(MorseOn == 0){
			for(int i = 0; i<=36; i++){
				if (MorseRef[i] == SOSMsg[MorseMsgCount]){
					letterPos = i;
				}
			}
			if(MorseBuf[letterPos][MorsePos] == 46){
				TimeUnit = 1;
			}
			if(MorseBuf[letterPos][MorsePos] == 45){
				TimeUnit = 3;
			}
			MorsePos++;
		}
		if(MorseOn == 1){
			if(MorseBuf[letterPos][MorsePos] == 32){
				TimeUnit = 1;
			}
			if((MorseBuf[letterPos][MorsePos] != 46) && (MorseBuf[letterPos][MorsePos] != 45) && (MorseBuf[letterPos][MorsePos] != 32)){
				MorseMsgCount++;
				MorsePos = -1;
				TimeUnit = 3;
				if(MorseMsgCount > 2){
					MorseMsgCount = 0;
					TimeUnit = 7;
				}
			}
			MorsePos++;
		}
		lastMorse = HAL_GetTick();
		MorseOn++;
		if (MorseOn == 2){
			MorseOn = 0;
		}
	}
}

void Customfunc(){
	if(MorseOn == 1){
		DacTemp = State*4095/512;
		Dac = DacTemp/1;
		if(State == 0){
			Dac = 1;
			State = 1;
		}
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = State;
	}
	if(MorseOn == 0){
		Dac = 1;
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = 1;
	}
	if((HAL_GetTick() - lastMorse) >= (512*TimeUnit)){
		if(MorseOn == 0){
			for(int i = 0; i<=36; i++){
				if (MorseRef[i] == CustomMsg[MorseMsgCount]){
					letterPos = i;
				}
			}
			if(MorseBuf[letterPos][MorsePos] == 46){
				TimeUnit = 1;
			}
			if(MorseBuf[letterPos][MorsePos] == 45){
				TimeUnit = 3;
			}
			MorsePos++;

		}
		if(MorseOn == 1){
			if(MorseBuf[letterPos][MorsePos] == 32){
				TimeUnit = 1;
			}
			if((MorseBuf[letterPos][MorsePos] != 46) && (MorseBuf[letterPos][MorsePos] != 45) && (MorseBuf[letterPos][MorsePos] != 32)){
				MorseMsgCount++;
				MorsePos = -1;
				TimeUnit = 3;
				if(MorseMsgCount > 2){
					MorseMsgCount = 0;
					TimeUnit = 7;
				}
			}
			MorsePos++;
		}
		lastMorse = HAL_GetTick();
		MorseOn++;
		if (MorseOn == 2){
			MorseOn = 0;
		}
	}
}

void Strobe(){
	if(StrobeOn == 0){
		DacTemp = State*4095/512;
		Dac = DacTemp/1;
		if(State == 0){
			Dac = 1;
			State = 1;
		}
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = State;
	}
	if (StrobeOn == 1){
		Dac = 1;
		HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, Dac);
		htim3.Instance->CCR3 = 1;
	}
	if ((HAL_GetTick() - lastStrobe) >= Param1){
			lastStrobe = HAL_GetTick();
			StrobeOn++;
			if (StrobeOn == 2){
				StrobeOn = 0;
			}
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){

	if (GPIO_Pin == GPIO_PIN_7) {
		if ((HAL_GetTick() - lastPressedMid) >= 20){
				if ((prevMid == 1) && (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == 0)){
					middle_button = 1;
					prevMid = 0;
					lastPressedMid = HAL_GetTick();
				}
				if ((prevMid == 0) && (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == 1)){
					prevMid = 1;
					lastPressedMid = HAL_GetTick();
				}

		}
	}
	if (GPIO_Pin == GPIO_PIN_8) {
			if ((HAL_GetTick() - lastPressedLeft) >= 20){
					if ((prevLeft == 1) && (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8) == 0)){
						left_button = 1;
						prevLeft = 0;
						lastPressedLeft = HAL_GetTick();
					}
					if ((prevLeft == 0) && (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8) == 1)){
						prevLeft = 1;
						lastPressedLeft = HAL_GetTick();
					}

			}
	}
	if (GPIO_Pin == GPIO_PIN_9) {
			if ((HAL_GetTick() - lastPressedRight) >= 20){
					if ((prevRight == 1) && (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9) == 0)){
						right_button = 1;
						prevRight = 0;
						lastPressedRight = HAL_GetTick();
					}
					if ((prevRight == 0) && (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9) == 1)){
						prevRight = 1;
						lastPressedRight = HAL_GetTick();
					}

			}
	}
	if(GPIO_Pin == GPIO_PIN_12){
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 0){
			ReadyFlag = 1;
		}
	}
}

void waitForReady(void)
{
		while (ReadyFlag == 0){
		}
}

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
