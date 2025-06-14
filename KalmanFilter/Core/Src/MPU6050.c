/*
 * MPU6050.c
 *
 *  Created on: May 9, 2025
 *      Author: AYŞENUR
 */

#include "MPU6050.h"

extern I2C_HandleTypeDef hi2c1;

/*
 * @brief MPU6050 Initialization
 *
 * @retval none
 * */
void MPU6050_Init() {
	uint8_t check = 0, data = 0;
	HAL_StatusTypeDef sts;

	// MPU6050'yi kontrol et
	sts = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, WHO_AM_I, 1, &check, 1, 100);
	if (check == 0x68) {
		data = 0;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, PWR_MGMT_1, 1, &data, 1,
				100);  // Sleep mode kapat

		//enable low-pass filter
		//data = 0x02;
		//sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, CFG_REG, 1, &data, 1, 100);

		//gyroscope configuration
		data = 0x08;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, GYRO_CONFIG, 1, &data, 1,
				100);

		//accelerometer configuration
		data = 0x10;
		//sts = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, ACCEL_CONFIG, 1, &data, 1, 100);

	}
}


/*
 * @brief reads raw accel values from MPU6050
 *
 * @param accel the array that keeps raw accel data
 *
 * @retval none
 * */
void Read_Accel(int16_t *accel) {
	uint8_t Rec_Data[6] = { };
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, ACCEL_XOUT, 1, Rec_Data, 6, 1000);

	*accel = ((Rec_Data[0] << 8) | Rec_Data[1]);
	accel++;
	*accel = ((Rec_Data[2] << 8) | Rec_Data[3]);
	accel++;
	*accel = ((Rec_Data[4] << 8) | Rec_Data[5]);
}

/*
 * @brief reads raw gyro values from MPU6050
 *
 * @param gyro the array that keeps raw gyro data
 *
 * @retval none
 * */
void Read_Gyro(int16_t *gyro) {
	uint8_t RecData[6] = { };
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, GYRO_XOUT, 1, RecData, 6, 100);

	*(gyro++) = (RecData[0] << 8) | RecData[1];
	*(gyro++) = (RecData[2] << 8) | RecData[3];
	*gyro = (RecData[4] << 8) | RecData[5];

}


