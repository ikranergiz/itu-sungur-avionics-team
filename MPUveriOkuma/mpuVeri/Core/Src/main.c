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
#include <MPU6050.h>
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "MPU6050.h"
//#include "stm32f4xx_hal_iwdg.h"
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
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */
int16_t rawAcc[3];
float RawGyro[3];
uint32_t previousTime, CurrentTime;
double accel_g[3],dt;
double roll,pitch,yaw;
double gyro_angle;
HAL_StatusTypeDef status;
EKF kalman;
float Q[2] = {KALMAN_Q, KALMAN_Q};
float R[3] = {KALMAN_R, KALMAN_R, KALMAN_R};
//float KState,KUncertainity = 1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
//void I2C_ClearBusyFlagErratum(I2C_HandleTypeDef *hi2c);//--> bunsuz çalışıp çalışmadığına bir bak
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

//  I2C_ClearBus();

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
  MX_I2C1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(500);
  uint8_t check;
  status = HAL_I2C_IsDeviceReady(&hi2c1, (0x68 << 1) , 4, 100);
  int res = HAL_I2C_Mem_Read(&hi2c1, (0x68 << 1), 0x75, 1, &check, 1, 1000);

  MPU6050_Init(&hi2c1);
  HAL_TIM_Base_Start(&htim2);

  EKF_Init(&kalman, KALMAN_P_INIT, Q, R);
  //kalman.Q
    //roll = atan2(-rawAcc[1] , sqrt(rawAcc[0] * rawAcc[0] + rawAcc[2] * rawAcc[2])) * 180.0 / M_PI;
  //KState = roll;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  CurrentTime = __HAL_TIM_GET_COUNTER(&htim2);
	  dt = (float)(CurrentTime - previousTime) / 1000000.0;
	  previousTime = CurrentTime;





	  //HAL_IWDG_Refresh(&hiwdg);
	  MPU6050_Read_Accel(&hi2c1,rawAcc);
	  //abc = (rawAcc[0] - AccCalibV[0]) / 16384.0;
	  accel_g[0] = (rawAcc[0])/ 16384.0;//buraya bi bak
	  accel_g[1] = (rawAcc[1]) / 16384.0;
	  accel_g[2] = (rawAcc[2]) / 16384.0;
	  MPU6050_Read_Gyro(&hi2c1, RawGyro);
	  //HAL_Delay(2000);

	  gyro_angle += (RawGyro[2] / 131.0);

	  roll = atan2(-rawAcc[1] , sqrt(rawAcc[0] * rawAcc[0] + rawAcc[2] * rawAcc[2])) * 180.0 / M_PI;
	  pitch = atan2(-rawAcc[0], sqrt(rawAcc[1] * rawAcc[1] + rawAcc[2] * rawAcc[2])) * 180.0 / M_PI;
	  yaw += (double)((RawGyro[2] / 131.0) * dt);

	  RawGyro[0] *= MPU6050_GYR_RAW_TO_RPS;
	  RawGyro[1] *= MPU6050_GYR_RAW_TO_RPS;
	  RawGyro[2] *= MPU6050_GYR_RAW_TO_RPS;

	  //rawAcc[0] *=MPU6050_ACC_RAW_TO_MPS2;
	  //rawAcc[1] *=MPU6050_ACC_RAW_TO_MPS2;
	  //rawAcc[2] *=MPU6050_ACC_RAW_TO_MPS2;

	  EKF_Predict(&kalman, RawGyro[0], RawGyro[1],RawGyro[2] , 0.001f * KALMAN_PREDICT_PERIOD_MS);
	  EKF_Update(&kalman, accel_g[0]*9.8f, accel_g[1]*9.8f, accel_g[2]*9.8f);
	  kalman.phi_r *=180;
	  kalman.theta_r *=180;

	  HAL_Delay(500);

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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 50;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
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
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 49;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 0xFFFFFFFF;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/*int _write(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    ITM_SendChar(*ptr++);
  }
  return len;
}*/



void I2C_ClearBusyFlagErratum(I2C_HandleTypeDef *hi2c) {
    // 1. I2C'yi devre dışı bırak
    CLEAR_BIT(hi2c->Instance->CR1, I2C_CR1_PE);

    // 2. SCL ve SDA pinlerini GPIO çıkış olarak yapılandır
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    GPIO_InitStruct.Pin = GPIO_PIN_8;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 3. SCL ve SDA'yı HIGH yap
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);
    HAL_Delay(5);

    // 4. SDA'yı LOW yap ve kontrol et
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET);
    HAL_Delay(5);

    // 5. SCL'yi LOW yap ve kontrol et
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET);
    HAL_Delay(5);

    // 6. SCL'yi HIGH yap ve kontrol et
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);
    HAL_Delay(5);

    // 7. SDA'yı HIGH yap ve kontrol et
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);
    HAL_Delay(5);

    // 8. SCL ve SDA'yı tekrar alternatif fonksiyon moduna al
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 9. I2C yazılım sıfırlaması (SWRST)
    SET_BIT(hi2c->Instance->CR1, I2C_CR1_SWRST);
    HAL_Delay(5);
    CLEAR_BIT(hi2c->Instance->CR1, I2C_CR1_SWRST);
    HAL_Delay(5);

    // 10. I2C'yi tekrar etkinleştir
    SET_BIT(hi2c->Instance->CR1, I2C_CR1_PE);
}


void I2C_ClearBus(void) {
	 GPIO_InitTypeDef GPIO_InitStruct = {0};

	    // I2C hattını temizlemeden önce SDA ve SCL'yi input moduna al
	    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	    GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9; // SCL ve SDA
	    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);


	    HAL_Delay(10);
	    // SCL ve SDA hatlarını açık drençli (open drain) çıkış olarak ayarla
	    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;

	    // SCL için yapılandır
	    GPIO_InitStruct.Pin = GPIO_PIN_8; // SCL
	    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	    // SDA için yapılandır
	    GPIO_InitStruct.Pin = GPIO_PIN_9; // SDA
	    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	    // 9 clock pulse gönder (MPU6050'nin SDA'yı bırakması için)
	    for (int i = 0; i < 9; i++) {
	        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);
	        HAL_Delay(1);
	        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET);
	        HAL_Delay(1);
	    }

	    // I2C donanımını sıfırla
	    __HAL_RCC_I2C1_FORCE_RESET();
	    HAL_Delay(10);
	    __HAL_RCC_I2C1_RELEASE_RESET();
	    HAL_Delay(10);

	    // GPIO'ları tekrar I2C moduna al
	    MX_GPIO_Init();
	    MX_I2C1_Init();
	    HAL_Delay(50);

	    // MPU6050'nin dahili reset komutunu gönder
	    uint8_t reset_cmd = 0x80;
	    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 0x6B, 1, &reset_cmd, 1, 100);
	    HAL_Delay(100);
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
