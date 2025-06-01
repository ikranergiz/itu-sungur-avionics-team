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
#define COMPLEMENTARY_ALPHA (float)0.9f
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */
data Gyro_rps, Accel_mps2;
int16_t rawGyro[3], rawAccel[3];
uint32_t CurrentTime, PreviousTime;
float roll, pitch;
float dt;
euler_angles WFDots_rps, gyro_rad, compRates_rad;
HAL_StatusTypeDef status;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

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
	MX_I2C1_Init();
	/* USER CODE BEGIN 2 */
	HAL_Delay(100);
	status = HAL_I2C_IsDeviceReady(&hi2c1, (0x68 << 1), 4, 100);
	if (status == HAL_OK) {
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
		printf(" Device is ready\n");
		Calibrate_Accel();
		Calibrate_Gyro();
		HAL_Delay(1000);
	} else {
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
		printf(" Device is not ready\n");
		HAL_Delay(1000);
	}
	MPU6050_Init();

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (status == HAL_OK) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
		/*CurrentTime = __HAL_TIM_GET_COUNTER(&htim2);
		 dt = (float) (CurrentTime - PreviousTime) / 1000000.0;
		 PreviousTime = CurrentTime;*/

		Read_Accel(rawAccel);
		Read_Gyro(rawGyro);

		GetIMU(rawGyro, rawAccel);

		//accel calculations
		Accel_mps2.x = rawAccel[0] * G / Accel_LSB;
		Accel_mps2.y = rawAccel[1] * G / Accel_LSB;
		Accel_mps2.z = rawAccel[2] * G / Accel_LSB;

		//g birimiyle çalışıyo ama mps2 birimiyle de çalışacak mı bunu test edeceğiz
		roll = atan2f(-Accel_mps2.y,
				sqrt(
						Accel_mps2.x * Accel_mps2.x
								+ Accel_mps2.z * Accel_mps2.z));
		pitch = atan2f(-Accel_mps2.x,
				sqrt(
						Accel_mps2.y * Accel_mps2.y
								+ Accel_mps2.z * Accel_mps2.z));
		//printf("roll: %.4f,pitch: %.4f\n", roll * 180 / M_PI, pitch * 180 / M_PI);
		//bu formülün thetası çalışıyor ama phi açısı çok garip değerler veriyor.
		//accel_rad.phi   = tan(Accel_mps2.y / Accel_mps2.z);
		//accel_rad.theta = tan(Accel_mps2.x / G);
		//printf("phi of accel: %.4f ,theta of accel: %.4f\n", accel_rad.phi * 180 / M_PI,accel_rad.theta * 180 / M_PI);

		//gyro calculations
		Gyro_rps.x = (rawGyro[2] / Gyro_LSB) * M_PI / 180;
		Gyro_rps.y = (rawGyro[1] / Gyro_LSB) * M_PI / 180;
		Gyro_rps.z = (rawGyro[0] / Gyro_LSB) * M_PI / 180;

		WFDots_rps.phi = Gyro_rps.x	+ Gyro_rps.y * sinf(compRates_rad.phi)* tanf(compRates_rad.theta)+ Gyro_rps.z * cosf(compRates_rad.phi)	* tanf(compRates_rad.theta);
		WFDots_rps.theta = Gyro_rps.y * cosf(compRates_rad.phi)	- Gyro_rps.z * sinf(compRates_rad.theta);

		CurrentTime = HAL_GetTick();
		dt = (CurrentTime - PreviousTime) / 1000.0f;
		PreviousTime = HAL_GetTick();
		//printf("%.4f\n",dt);

		gyro_rad.phi += WFDots_rps.phi * dt * 2;
		gyro_rad.theta += WFDots_rps.theta * dt * 2;

		printf("phi by gyro: %.4f, theta by gyro %.4f dt: %.5f\n",
				gyro_rad.phi * 180 / M_PI, gyro_rad.theta * 180 / M_PI, dt);

		compRates_rad.phi = COMPLEMENTARY_ALPHA * roll
				+ (1 - COMPLEMENTARY_ALPHA ) * gyro_rad.phi;
		compRates_rad.theta = COMPLEMENTARY_ALPHA * pitch
				+ (1 - COMPLEMENTARY_ALPHA ) * gyro_rad.theta;
		//printf("complementary phi: %.4f, complementary theta: %.4f\n",compRates_rad.phi * 180 / M_PI,
		//		compRates_rad.theta * 180 / M_PI);

	}
	/* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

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
	RCC_OscInitStruct.PLL.PLLN = 168;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
	RCC_OscInitStruct.PLL.PLLQ = 7;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK) {
		Error_Handler();
	}
}

/**
 * @brief I2C1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C1_Init(void) {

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
	if (HAL_I2C_Init(&hi2c1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN I2C1_Init 2 */

	/* USER CODE END I2C1_Init 2 */

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };
	/* USER CODE BEGIN MX_GPIO_Init_1 */
	/* USER CODE END MX_GPIO_Init_1 */

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_14, GPIO_PIN_RESET);

	/*Configure GPIO pins : PD12 PD14 */
	GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_14;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	/* USER CODE BEGIN MX_GPIO_Init_2 */
	/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
int _write(int file, char *ptr, int len) {
	(void) file;
	int DataIdx;

	for (DataIdx = 0; DataIdx < len; DataIdx++) {
		ITM_SendChar(*ptr++);
	}
	return len;
}
/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
	/* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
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
