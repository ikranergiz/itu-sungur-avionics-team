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
#include <string.h>
#include "bme280.h"
#include "bmi088.h"
#include "l86.h"
#include "sit_sut.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SAMPLE_TIME_MS  1
#define BUFFER_SIZE 80

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;

UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;
UART_HandleTypeDef huart6;
DMA_HandleTypeDef hdma_usart2_rx;

/* USER CODE BEGIN PV */
HAL_StatusTypeDef bme280Status = HAL_ERROR;
HAL_StatusTypeDef bmi088Status = HAL_ERROR;
HAL_StatusTypeDef l86Status = HAL_ERROR;
HAL_StatusTypeDef halDmaStatus = HAL_ERROR;
HAL_StatusTypeDef statusRocket = HAL_ERROR;

uint8_t rx_buffer[1];
char tx_buffer[100];

BME280_Digs digs;

float p_init, t_init;

uint8_t Rec_Press[3], Rec_Temp[3];
float temperature, pressure, altitude;

uint32_t timerUSB = 0;

Accel_t a;
Gyro_t g;
Kalman_t kalman;
uint32_t timePredict, prevTime;
float dt;
float pitch = 0.0f;

int counter = 0;
uint8_t rocketData[48];

HAL_UART_StateTypeDef UART_status;
uint8_t start_command[5], dataPacket[36];
TestFlag_t SITSUT_flag = STOP;
TestData_t SIT_data;

typedef union {
	float sayi;
	uint8_t array[4];
} floatToChar;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_USART6_UART_Init(void);
static void MX_USART3_UART_Init(void);
/* USER CODE BEGIN PFP */
void FillRocketDataArray(void);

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
	MX_USART2_UART_Init();
	MX_USART6_UART_Init();
	MX_USART3_UART_Init();
	SIT_data.header = 0xAB;
	SIT_data.footer1 = 0x0D;
	SIT_data.footer2 = 0x0A;
	/* USER CODE BEGIN 2 */

	if (BMI088_Sensor_Init() != 0) {
		printf("BMI088 init error!\n");
		return -1;
	}

	KalmanInit();

	if (BME280_Sensor_Init() != 0) {
		printf("BME280 init error!\n");
		return -1;
	}

	l86Status = HAL_UART_Receive_DMA(&huart2, rx_buffer, sizeof(rx_buffer));

	if (l86Status != HAL_OK) {
		printf("huart6 not initialized!\n");
		return -1;
	}

	rocketData[0] = 0xBB;
	rocketData[46] = '\r';
	rocketData[47] = '\n';
	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */

		if (0 == IsBME280ReadyToRead()) {
			if (HAL_GetTick() - timerUSB >= (SAMPLE_TIME_MS)) {

				if (BME280_ReadTempVal(&digs, &temperature, Rec_Temp) != 0) {
					printf("BME280_ReadTempVal not initialized!\n");
					break;
				}

				if (BME280_ReadPressVal(&digs, &pressure, Rec_Press) != 0) {
					printf("BME280_ReadTempVal not initialized!\n");
					break;
				}

				PressuretoAltitude(&t_init, &p_init, &altitude, &pressure);

				SIT_data.altitude = altitude;
				SIT_data.pressure = pressure / 100.0f;

				BMI088_Accel_ProcessRecData(&a);
				BMI088_Gyro_ProcessRecData(&g);
				MedianFilter();

				timePredict = HAL_GetTick();
				dt = (timePredict - prevTime) / 1000.0f;
				prevTime = timePredict;

				PredictionStep(&dt);
				UpdateStep();

				pitch = kalman.theta_rad * 57.2958;

				timerUSB = HAL_GetTick();
				//printf("%f %f %f %f %f %f %f %f %f %f %f %f %f\r\n", altitude,
				//gps.altit, gps.lat_d, gps.lat_m, gps.lon_d, gps.lon_m,
				//a.x, a.y, a.z, g.x, g.y, g.z, theta);

				FillRocketDataArray();
				counter++;
				if (counter % 2 == 0) {
					statusRocket = HAL_UART_Transmit(&huart6, rocketData, 48, 10);
				}


				/*s =
				 snprintf(tx_buffer, sizeof(tx_buffer),
				 "$%.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f\n",
				 altitude, a.accx, a.accy,
				 a.accz, g.x, g.y,
				 g.z, theta);


				 if (s >= sizeof(tx_buffer)) {
				 printf("ERROR! Buffer overflow\n");
				 }

				 if (HAL_UART_Transmit(&huart6, (uint8_t*) tx_buffer, s,
				 1000) == HAL_OK) {
				 HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_RESET); // LED ON
				 HAL_Delay(500);
				 HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
				 }*/

			}
		}
	}/* USER CODE BEGIN 3 */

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
 * @brief USART2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART2_UART_Init(void) {

	/* USER CODE BEGIN USART2_Init 0 */

	/* USER CODE END USART2_Init 0 */

	/* USER CODE BEGIN USART2_Init 1 */

	/* USER CODE END USART2_Init 1 */
	huart2.Instance = USART2;
	huart2.Init.BaudRate = 9600;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart2) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART2_Init 2 */

	/* USER CODE END USART2_Init 2 */

}

/**
 * @brief USART3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART3_UART_Init(void) {

	/* USER CODE BEGIN USART3_Init 0 */

	/* USER CODE END USART3_Init 0 */

	/* USER CODE BEGIN USART3_Init 1 */

	/* USER CODE END USART3_Init 1 */
	huart3.Instance = USART3;
	huart3.Init.BaudRate = 115200;
	huart3.Init.WordLength = UART_WORDLENGTH_8B;
	huart3.Init.StopBits = UART_STOPBITS_1;
	huart3.Init.Parity = UART_PARITY_NONE;
	huart3.Init.Mode = UART_MODE_TX_RX;
	huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart3.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart3) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART3_Init 2 */

	/* USER CODE END USART3_Init 2 */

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
	huart6.Init.BaudRate = 57600;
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
	/* DMA1_Stream5_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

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
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_RESET);

	/*Configure GPIO pin : PD13 */
	GPIO_InitStruct.Pin = GPIO_PIN_13;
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

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart == &huart2) {
		if (gpsTemp == '$') {
			// Önceki mesajı işleme al
			if (gpsCount > 0) {
				gpsBuffer[gpsCount] = '\0';

				if (strstr(gpsBuffer, "$GPGGA") != NULL) {
					sscanf(gpsBuffer, "$GPGGA,%*f,%f,%c,%f,%c,%*d,%*d,%*f,%f",
							&lat, &lat_NS, &lon, &lon_EW, &GPS_altit);

					// Derece ve dakika hesapla
					gps.lat_d = floor(lat / 100);
					gps.lat_m = fmod(lat, 100);
					gps.lon_d = floor(lon / 100);
					gps.lon_m = fmod(lon, 100);

					gps.lat_NS = lat_NS;
					gps.lon_EW = lon_EW;
					gps.altit = GPS_altit;
				}
			}
			gpsCount = 0; // yeni mesaj için sıfırla
		}

		// Buffer’a veri ekle
		if (gpsCount < GPS_BUFFER_SIZE - 1) {
			gpsBuffer[gpsCount++] = gpsTemp;
		}

		// DMA tekrar başlat
		halDmaStatus = HAL_UART_Receive_DMA(&huart2, &gpsTemp, 1);
	}
}
void FillRocketDataArray() {
	floatToChar tempConv;

	//tempConv.sayi = altitude;
	tempConv.sayi = 123.4f;
	rocketData[1] = tempConv.array[0];
	rocketData[2] = tempConv.array[1];
	rocketData[3] = tempConv.array[2];
	rocketData[4] = tempConv.array[3];

	//alt
	tempConv.sayi = (float) (rand() % 3000) / 10.0f;
	rocketData[5] = tempConv.array[0];
	rocketData[6] = tempConv.array[1];
	rocketData[7] = tempConv.array[2];
	rocketData[8] = tempConv.array[3];

	//lat
	tempConv.sayi = (float) (rand() % 3000) / 10.0f;
	rocketData[9] = tempConv.array[0];
	rocketData[10] = tempConv.array[1];
	rocketData[11] = tempConv.array[2];
	rocketData[12] = tempConv.array[3];

	//long
	tempConv.sayi = (float) (rand() % 3000) / 10.0f;
	rocketData[13] = tempConv.array[0];
	rocketData[14] = tempConv.array[1];
	rocketData[15] = tempConv.array[2];
	rocketData[16] = tempConv.array[3];

	tempConv.sayi = g.x;
	rocketData[17] = tempConv.array[0];
	rocketData[18] = tempConv.array[1];
	rocketData[19] = tempConv.array[2];
	rocketData[20] = tempConv.array[3];

	tempConv.sayi = g.y;
	rocketData[21] = tempConv.array[0];
	rocketData[22] = tempConv.array[1];
	rocketData[23] = tempConv.array[2];
	rocketData[24] = tempConv.array[3];

	tempConv.sayi = g.z;
	rocketData[25] = tempConv.array[0];
	rocketData[26] = tempConv.array[1];
	rocketData[27] = tempConv.array[2];
	rocketData[28] = tempConv.array[3];

	tempConv.sayi = a.x;
	rocketData[29] = tempConv.array[0];
	rocketData[30] = tempConv.array[1];
	rocketData[31] = tempConv.array[2];
	rocketData[32] = tempConv.array[3];

	tempConv.sayi = a.y;
	rocketData[33] = tempConv.array[0];
	rocketData[34] = tempConv.array[1];
	rocketData[35] = tempConv.array[2];
	rocketData[36] = tempConv.array[3];

	tempConv.sayi = a.z;
	rocketData[37] = tempConv.array[0];
	rocketData[38] = tempConv.array[1];
	rocketData[39] = tempConv.array[2];
	rocketData[40] = tempConv.array[3];

	tempConv.sayi = pitch;
	rocketData[41] = tempConv.array[0];
	rocketData[42] = tempConv.array[1];
	rocketData[43] = tempConv.array[2];
	rocketData[44] = tempConv.array[3];

	rocketData[45] = check_sum_hesapla(rocketData);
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
