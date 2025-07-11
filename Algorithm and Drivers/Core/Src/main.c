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
//#define BMP280ADDR (0x76 << 1)
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;
DMA_HandleTypeDef hdma_i2c1_rx;
DMA_HandleTypeDef hdma_i2c2_rx;

UART_HandleTypeDef huart4;
UART_HandleTypeDef huart5;

/* USER CODE BEGIN PV */

//SIT, SUT variables
uint8_t testCommand[5] = { };
TestFlag_t flag = STOP;
TestData_t SensorTestData;

//BMI088 IMU variables
HAL_StatusTypeDef BMI088_status;
BMI088_TypeDef BMI088;
Accel_t accel_m2ps;
Gyro_t gyro_dps;
int16_t Raw_Accel[3];
int16_t Raw_Gyro[3];

//BME280 variables
HAL_StatusTypeDef BME280_status;
BME_Init BME280;
BME280_Digs digs;
BME280_Hum_Digs HumDigs;
float temperature;
int32_t rawPressure;
float pressure;
int32_t T_fine;
float pressure;
float altitude;

float p_init,t_init;

uint8_t Rec_Press[3],Rec_Temp[3],Rec_Accel[6],Rec_Gyro[6];

int8_t counter_hi2c1;
int8_t counter_hi2c2;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_UART4_Init(void);
static void MX_UART5_Init(void);
/* USER CODE BEGIN PFP */
//HAL_StatusTypeDef ReadSensors(uint8_t *recPress,uint8_t *recTemp,uint8_t *recAccel,uint8_t *recGyro);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c) {
	if(hi2c == &hi2c1){
		counter_hi2c1++;
	}
	else if(hi2c == &hi2c2){
		counter_hi2c2++;
	}
	//cur = HAL_GetTick();
	if((counter_hi2c1 % 2) == 1){
		HAL_I2C_Mem_Read_DMA(&hi2c1, BMI088_GYRO_ADDR, BMI088_GYRO_DATA_R, 1, Rec_Gyro, 6);
		//mputime = HAL_GetTick();
	}
	else if((counter_hi2c2 % 2) == 1){
		HAL_I2C_Mem_Read_DMA(&hi2c2, BME280ADDR, BME280_Press_R, 1, Rec_Press, 3);
		//bmetime = HAL_GetTick();
	}
}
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
	MX_UART4_Init();
	MX_UART5_Init();
	/* USER CODE BEGIN 2 */
	HAL_Delay(50);

	BME280_status = HAL_I2C_IsDeviceReady(&hi2c2, BME280ADDR, 3, 100);
	BMI088_status = HAL_I2C_IsDeviceReady(&hi2c1, BMI088_ACC_ADDR, 3, 100) && HAL_I2C_IsDeviceReady(&hi2c1, BMI088_GYRO_ADDR, 3, 100);
	//what if status variables are not okey we cant end the process we should add a loop for this

	//BMI088 initialization
	BMI088.AccBandwidth = ACC_CFG_BWP_NORMAL;
	BMI088.AccODR = ACC_CFG_ODR_100;
	BMI088.AccPowerConfig = ACC_POWERM_ACTIVE_MODE;
	BMI088.AccPowerControl = ACC_ON;
	BMI088.AccRange = ACC_RANGE_24;

	BMI088.GyroBandwithODR = GYRO_BWODR_100_12;
	BMI088.GyroPowerMode = GYRO_POWERM_NORMAL_MODE;
	BMI088.GyroRange = GYRO_RANGE_500;
	BMI088_Init(&BMI088);

	//bme280 initialization
	BME280.tStandby = T_SB_125;
	BME280.powerMode = NORMAL_MODE;
	BME280.TempOversampling = OVERSAMPLING_T_2x;
	BME280.PressOversampling = OVERSAMPLING_P_16x;
	BME280.HumidOverSampling = OVERSAMPLING_H_1x;
	BME280.FilterCoeff = FILTER_OFF;
	BME280_Init(&BME280);
	BME280_GetDigs(&digs, &HumDigs);

	//calculation of p0 and t0
	while (1) {
		if (HAL_OK == IsBME280ReadyToRead() && HAL_OK == ReadSensors(Rec_Press, Rec_Temp, Rec_Accel,Rec_Gyro)) {

			//conversion of received data to temperature and pressure in degree Celsius and Pascal
			BME280_ReadTempVal(&digs, &t_init, Rec_Temp);
			BME280_ReadPressVal(&digs, &p_init, Rec_Press);

			BME280_status = HAL_OK;

			break;
		}
	}
	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (HAL_OK == BME280_status && HAL_OK == BMI088_status) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
		 //does any data come from rs232 / does any test started
		if (flag == STOP) {
			HAL_UART_Receive(&huart5, testCommand, 5, 100);
			DoesTestStarted(&flag, testCommand);
			if (flag == SIT_START) {
				SITMode(&flag, &SensorTestData);

			} else if (flag == SUT_START) {
				//SUTMode();
			}
		}

		if(HAL_OK == IsBME280ReadyToRead()){
			//receiving data from sensor by DMA reading
			BME280_status = ReadSensors(Rec_Press, Rec_Temp, Rec_Accel, Rec_Gyro);
			//what will be happen if we can't read sensors properly

			//conversion of received data to raw data
			BMI088_Accel_ProcessRecData(Raw_Accel, Rec_Accel);
			BMI088_Gyro_ProcessRecData(Raw_Gyro, Rec_Gyro);

			//conversion of units to m2ps and degree ps
			GetData(Raw_Accel, Raw_Gyro, &accel_m2ps, &gyro_dps);

			//conversion of received data to temperature and pressure in degree Celsius and Pascal
			BME280_ReadTempVal(&digs, &temperature, Rec_Temp);
			BME280_ReadPressVal(&digs, &pressure, Rec_Press);
			PressuretoAltitude(&t_init, &p_init, &altitude, &pressure);

			//body frame to world frame

			//kalman

			//first condition

			//second condition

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
 * @brief UART4 Initialization Function
 * @param None
 * @retval None
 */
static void MX_UART4_Init(void) {

	/* USER CODE BEGIN UART4_Init 0 */

	/* USER CODE END UART4_Init 0 */

	/* USER CODE BEGIN UART4_Init 1 */

	/* USER CODE END UART4_Init 1 */
	huart4.Instance = UART4;
	huart4.Init.BaudRate = 9600;
	huart4.Init.WordLength = UART_WORDLENGTH_8B;
	huart4.Init.StopBits = UART_STOPBITS_1;
	huart4.Init.Parity = UART_PARITY_NONE;
	huart4.Init.Mode = UART_MODE_RX;
	huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart4.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart4) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN UART4_Init 2 */

	/* USER CODE END UART4_Init 2 */

}

/**
 * @brief UART5 Initialization Function
 * @param None
 * @retval None
 */
static void MX_UART5_Init(void) {

	/* USER CODE BEGIN UART5_Init 0 */

	/* USER CODE END UART5_Init 0 */

	/* USER CODE BEGIN UART5_Init 1 */

	/* USER CODE END UART5_Init 1 */
	huart5.Instance = UART5;
	huart5.Init.BaudRate = 115200;
	huart5.Init.WordLength = UART_WORDLENGTH_8B;
	huart5.Init.StopBits = UART_STOPBITS_1;
	huart5.Init.Parity = UART_PARITY_NONE;
	huart5.Init.Mode = UART_MODE_TX_RX;
	huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart5.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart5) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN UART5_Init 2 */

	/* USER CODE END UART5_Init 2 */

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
	/* DMA1_Stream2_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA1_Stream2_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream2_IRQn);

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	/* USER CODE BEGIN MX_GPIO_Init_1 */

	/* USER CODE END MX_GPIO_Init_1 */

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();

	/* USER CODE BEGIN MX_GPIO_Init_2 */

	/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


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
