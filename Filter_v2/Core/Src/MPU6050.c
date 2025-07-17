/*
 * MPU6050.c
 *
 *  Created on: Jul 11, 2025
 *      Author: AYŞENUR
 */

#include "MPU6050.h"

extern I2C_HandleTypeDef hi2c1;

/*
 * @brief MPU6050 Initialization
 *
 * @retval none*/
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
		data = 0x02;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, CFG_REG, 1, &data, 1,
				100);

		//gyroscope configuration
		data = 0x08;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, GYRO_CONFIG, 1, &data, 1,
				100);

		//accelerometer configuration
		data = 0x18;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, ACCEL_CONFIG, 1, &data, 1,
				100);

	}
}

/*
 * @brief reads raw accel values from MPU6050
 *
 * @param accel the array that keeps raw accel data
 *
 * @retval none*/
void Read_Accel(Accel_t *accel) {
	uint8_t Rec_Data[6] = { };
	int16_t temp[3];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, ACCEL_XOUT, 1, Rec_Data, 6, 1000);

	temp[0] = (Rec_Data[0] << 8) | Rec_Data[1];
	temp[1] = (Rec_Data[2] << 8) | Rec_Data[3];
	temp[2] = (Rec_Data[4] << 8) | Rec_Data[5];

	accel->accelx = (temp[0] - 293) * G / Accel_LSB;
	accel->accely = (temp[1] - 11)  * G / Accel_LSB;
	accel->accelz = (temp[2] + 46)  * G / Accel_LSB;
}
/*
 * @brief reads raw gyro values from MPU6050
 *
 * @param gyro the array that keeps raw gyro data
 *
 * @retval none*/
void Read_Gyro(Gyro_t *gyro) {
	uint8_t RecData[6] = { };
	int16_t temp[3];

	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, GYRO_XOUT, 1, RecData, 6, 100);

	temp[0] = ((RecData[0] << 8) | RecData[1]);
	temp[1] = ((RecData[2] << 8) | RecData[3]);
	temp[2] = ((RecData[4] << 8) | RecData[5]);

	gyro->x = (temp[0] + 110) / Gyro_LSB;
	gyro->y = (temp[1] - 69) / Gyro_LSB;
	gyro->z = (temp[2] + 31) / Gyro_LSB;

	gyro->x *= M_PI / 180.0f;
	gyro->y *= M_PI / 180.0f;
	gyro->z *= M_PI / 180.0f;


}
