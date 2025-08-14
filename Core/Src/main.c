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
#include <math.h>
#include <stdio.h>
#include "mpu6050.h"
#include "bme280.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SAMPLE_TIME_MS  1

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;
DMA_HandleTypeDef hdma_i2c1_rx;

UART_HandleTypeDef huart6;

/* USER CODE BEGIN PV */
float Ax = 0.0f, Ay = 0.0f, Az = 0.0f;
float Gx = 0.0f, Gy = 0.0f, Gz = 0.0f;

float PhiHatAccRad = 0.0f, ThetaHatAccRad = 0.0f;

float PhiHatRad = 0.0f, ThetaHatRad = 0.0f;
float PhiDotRad = 0.0f, ThetaDotRad = 0.0f;

float PhiHatDeg = 0.0f, ThetaHatDeg = 0.0f;
float PhiHatAccDeg = 0.0f, ThetaHatAccDeg = 0.0f;

float ax = 0.0f, ay = 0.0f, az = 0.0f;
float gx = 0.0f, gy = 0.0f, gz = 0.0f;

char tx_buffer[100];
uint32_t timerUSB = 0;
GyroData gyroData = { 0 };
AccelData accelData = { 0 };

int stat_init = 0;

//BME280 variables
HAL_StatusTypeDef BME280_status = HAL_ERROR;
BME_Init BME280;
BME280_Digs digs;
//BME280_Hum_Digs HumDigs;

float temperature = 0.0f;
int32_t rawPressure = 0;

int32_t T_fine = 0;
float pressure = 0.0f;
float altitude = 0.0f;

float p_init = 0.0f, t_init = 0.0f;
uint8_t Rec_Press[3] = { 0 };
uint8_t Rec_Temp[3] = { 0 };
uint8_t Rec_Accel[6] = { 0 };
uint8_t Rec_Gyro[6] = { 0 };

HAL_StatusTypeDef sensorsStatus = HAL_ERROR;

uint8_t temp_msb, temp_lsb, temp_xlsb;
int32_t raw_temp;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART6_UART_Init(void);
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
	MX_DMA_Init();
	MX_I2C1_Init();
	MX_I2C2_Init();
	MX_USART6_UART_Init();
	/* USER CODE BEGIN 2 */
	mpu6050_init();
	//calibrate_gyro(2000);
	//calibrate_accel(2000);

	BME280_status = HAL_I2C_IsDeviceReady(&hi2c1, BME280ADDR, 3, 1000);

	//bme280 initialization
	BME280.tStandby = T_SB_125;
	BME280.powerMode = NORMAL_MODE;
	BME280.TempOversampling = OVERSAMPLING_T_2x;
	BME280.PressOversampling = OVERSAMPLING_P_16x;
	BME280.HumidOverSampling = OVERSAMPLING_H_1x;
	BME280.FilterCoeff = FILTER_OFF;

	stat_init = BME280_Init(&BME280);
	if (stat_init != 0) {
		printf("BME280_Init not initialized!\n");
		return -1;
	}

	/*stat_init = BME280_GetDigs(&digs, &HumDigs);
	if (stat_init != 0) {
		printf("BME280_GetDigs not initialized!\n");
		return -1;
	}*/

	while (1) {
		if (0 == IsBME280ReadyToRead()) {

			stat_init = BME280_ReadTempVal(&digs, &t_init, Rec_Temp);
			if (stat_init != 0) {
				printf("BME280_ReadTempVal not initialized!\n");
				break;
			}

			stat_init = BME280_ReadPressVal(&digs, &p_init, Rec_Press);
			if (stat_init != 0) {
				printf("BME280_ReadTempVal not initialized!\n");
				break;
			}
			printf("Rec_Temp: %u %u %u\n", Rec_Temp[0], Rec_Temp[1],
					Rec_Temp[2]);
			printf("Rec_Press: %u %u %u\n", Rec_Press[0], Rec_Press[1],
					Rec_Press[2]);
			break;
		}
	}

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */

		if (HAL_GetTick() - timerUSB >= (SAMPLE_TIME_MS)) {
			while (0 == IsBME280ReadyToRead()) {

				stat_init = BME280_ReadTempVal(&digs, &temperature, Rec_Temp);
				if (stat_init != 0) {
					printf("BME280_ReadTempVal not initialized!\n");
					break;
				}

				stat_init = BME280_ReadPressVal(&digs, &pressure, Rec_Press);
				if (stat_init != 0) {
					printf("BME280_ReadTempVal not initialized!\n");
					break;
				}
				PressuretoAltitude(&t_init, &p_init, &altitude, &pressure);
				printf("%f, %f, %f, %f \n", t_init, p_init, altitude, pressure);

				read_accel_data(&accelData);
				read_gyro_data(&gyroData);

				get_imu_data(&accelData, &gyroData);

				ax = accelData.ax;
				ay = accelData.ay;
				az = accelData.az;

				gx = gyroData.gx;
				gy = gyroData.gy;
				gz = gyroData.gz;

				printf("%f, %f, %f, %f, %f, %f \n", ax, ay, az, gx, gy, gx);

				/*int s = snprintf(tx_buffer, sizeof(tx_buffer),
				 "%.2f %.2f %.2f %.2f %.2f %.2f", ax, ay, az, gx, gy, gz);
				 printf("%d %d\n", s, sizeof(tx_buffer));
				 if (s <= sizeof(tx_buffer)) {
				 printf("ERROR!\n");
				 }*/
				/*if (HAL_UART_Transmit(&huart1, (uint8_t*) tx_buffer,
				 sizeof(tx_buffer), 1000) == HAL_OK) {
				 HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); // LED ON
				 HAL_Delay(500);
				 HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);*/

				/*
				 *
				 * Roll, pitch and yaw estimate using accelerometer
				 *
				 */
				printf("pitch: %.2f\n", ThetaHatAccDeg);
				get_accel_angles(&accelData, &PhiHatAccRad, &ThetaHatAccRad);
				rad_to_deg(&PhiHatAccRad, &PhiHatAccDeg);
				rad_to_deg(&ThetaHatAccRad, &ThetaHatAccDeg);

				/*
				 *
				 * Roll, pitch and yaw estimate using gyroscope
				 *
				 */

				/*get_gyro_angles(&GyroData, &PhiHatRad, &ThetaHatRad, &PhiDotRad, &ThetaDotRad);


				 rad_to_deg(&PhiHatRad, &PhiHatDeg);
				 rad_to_deg(&ThetaHatRad, &ThetaHatDeg);

				 printf("roll: %.2f, pitch: %.2f\n", PhiHatDeg, ThetaHatDeg);*/

				timerUSB = HAL_GetTick();
			}

		}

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
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 4;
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
 * @brief I2C2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C2_Init(void) {

	/* USER CODE BEGIN I2C2_Init 0 */

	/* USER CODE END I2C2_Init 0 */

	/* USER CODE BEGIN I2C2_Init 1 */

	/* USER CODE END I2C2_Init 1 */
	hi2c2.Instance = I2C2;
	hi2c2.Init.ClockSpeed = 100000;
	hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
	hi2c2.Init.OwnAddress1 = 0;
	hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
	hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
	hi2c2.Init.OwnAddress2 = 0;
	hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
	hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
	if (HAL_I2C_Init(&hi2c2) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN I2C2_Init 2 */

	/* USER CODE END I2C2_Init 2 */

}

/**
 * @brief USART6 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART6_UART_Init(void) {

	/* USER CODE BEGIN USART6_Init 0 */

	/* USER CODE END USART6_Init 0 */

	/* USER CODE BEGIN USART6_Init 1 */

	/* USER CODE END USART6_Init 1 */
	huart6.Instance = USART6;
	huart6.Init.BaudRate = 115200;
	huart6.Init.WordLength = UART_WORDLENGTH_8B;
	huart6.Init.StopBits = UART_STOPBITS_1;
	huart6.Init.Parity = UART_PARITY_NONE;
	huart6.Init.Mode = UART_MODE_TX_RX;
	huart6.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart6.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart6) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART6_Init 2 */

	/* USER CODE END USART6_Init 2 */

}

/**
 * Enable DMA controller clock
 */
static void MX_DMA_Init(void) {

	/* DMA controller clock enable */
	__HAL_RCC_DMA1_CLK_ENABLE();

	/* DMA interrupt init */
	/* DMA1_Stream0_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);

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
	__HAL_RCC_GPIOH_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOD,
	GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_7, GPIO_PIN_RESET);

	/*Configure GPIO pins : PD12 PD13 PD14 PD7 */
	GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_7;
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
