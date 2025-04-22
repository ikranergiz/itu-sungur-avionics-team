/*
 * mpu6050.c
 *
 *  Created on: Apr 3, 2025
 *      Author: ikranergiz
 */

#include "mpu6050.h"
#include "main.h"
#include <stdio.h>
Accel_Data data;

// extern - defined in another file.

extern I2C_HandleTypeDef hi2c1;

static void Check_Status(HAL_StatusTypeDef status, const char *msg) {
	if (status == HAL_OK) {
		printf("%s: HAL_OK\n", msg);
	} else {
		printf("%s: ERROR\n", msg);
	}
}
uint8_t ReadDeviceId() {
	HAL_StatusTypeDef status;
	uint8_t id = 0;

	status = HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, WHO_AM_I, 1, &id, 1,
			1000);
	Check_Status(status, "ReadDeviceId");
	return id;
}

void MPU6050_Init(void) {
	HAL_StatusTypeDef status;
	uint8_t buffer = 0;
	uint8_t id = 0;

	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, PWR_MNGMT_1, 1,
			&buffer, 1, 1000);
	Check_Status(status, "PWR_MNGMT_1");

	status = HAL_I2C_IsDeviceReady(&hi2c1, MPU6050_DEV_ADDR, 1, 1000);
	Check_Status(status, "IsDeviceReady");

	id = ReadDeviceId();

	if (id == MPU6050_WHO_AM_I_EXPECTED) {
		printf("MPU6050 Initialized Successfully (WHO_AM_I = 0x%02X)\n", id);
	} else {
		printf("MPU6050 failed \n");
	}
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, CONFIG, 1, &buffer, 1, 1000);
	printf("HAL_I2C_Mem_Read CONFIG %u\n", buffer);

	// Set DATA RATE of 8KHz by writing SMPLRT_DIV register
	buffer = 0x01; // activate DLPF
	//buffer = 0x0; // deactivate DLPF
	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, SMPRT_DIV, 1, &buffer,
			1, 1000);
	Check_Status(status, "SMPRT_DIV");

	buffer = (0x1 << 3) | (0x1 << 4);
	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, ACCEL_CONFIG, 1,
			&buffer, 1, 1000);
	Check_Status(status, "ACCEL_CONFIG");

	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, GYRO_CONFIG, 1,
			&buffer, 1, 1000);
	Check_Status(status, "GYRO_CONFIG");

	printf("MPU6050 Initialized Successfully\n");

}

Accel_Data ReadAccelData(void) {

	uint8_t AccelData[6];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, ACCEL_XOUT_H, 1, AccelData, 6,
			1000);

	float Accel_X_RAW = (int16_t) (AccelData[0] << 8 | AccelData[1]);
	float Accel_Y_RAW = (int16_t) (AccelData[2] << 8 | AccelData[3]);
	float Accel_Z_RAW = (int16_t) (AccelData[4] << 8 | AccelData[5]);

	Accel_Data data;
	data.Ax = (float) (Accel_X_RAW / (float) (LSB_ACCEL));
	data.Ay = (float) (Accel_Y_RAW / (float) (LSB_ACCEL));
	data.Az = (float) (Accel_Z_RAW / (float) (LSB_ACCEL));

	return data;
}

Gyro_Data ReadGyroData(void) {

	uint8_t GyroData[6];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, GYRO_XOUT_H, 1, GyroData, 6,
			1000);

	int16_t Gyro_X_RAW = (int16_t) (GyroData[0] << 8 | GyroData[1]);
	int16_t Gyro_Y_RAW = (int16_t) (GyroData[2] << 8 | GyroData[3]);
	int16_t Gyro_Z_RAW = (int16_t) (GyroData[4] << 8 | GyroData[5]);

	Gyro_Data data;
	data.Gx = (float) (Gyro_X_RAW / (float) (LSB_GYRO));
	data.Gy = (float) (Gyro_Y_RAW / (float) (LSB_GYRO));
	data.Gz = (float) (Gyro_Z_RAW / (float) (LSB_GYRO));

	return data;
}



