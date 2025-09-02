/*
 * BMI088.c
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */
#include "BMI088.h"

extern I2C_HandleTypeDef hi2c2;
HAL_StatusTypeDef stat;

/*
 * @brief Initialization of BMI088
 *
 * @param acc_lpf_bw low pass filter bandwidth of accelerometer
 *
 * @param acc_odr output data rate of accelerometer
 *
 * @param gyro_bwodr low pass filter bandwidth and output data rate of gyroscope
 *
 * @retval none
 * */
void BMI088_Init(BMI088_TypeDef *BMI) {
	uint8_t temp;
	/*********Accelerometer Settings*********/
	//turns accelerometer on
	temp = 0x04;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_PWR_CTRL_R, 1, &temp,1, 100);

	temp = 0x00;
	stat = HAL_I2C_Mem_Read(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_PWR_CTRL_R, 1, &temp,1, 100);

	//power mode is active mode
	temp = 0x00;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_PWR_CFG_R, 1, &temp,1, 100);

	//range scale is +-24g
	temp = BMI->AccRange;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_RANGE_R, 1, &temp, 1,100);

	//arranges low pass filter bandwidth and output data rate
	temp = BMI->AccBandwidth | BMI->AccODR;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_CFG_R, 1, &temp, 1,100);

	/*********Gyroscope Settings*********/
	//range is +-125 degree per second(dps)
	temp = BMI->GyroRange;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_RANGE_R, 1, &temp,1, 100);

	//arranges low pass filter bandwidth and output data rate
	temp = BMI->GyroBandwithODR;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_BANDWIDTH_R, 1,&temp, 1, 100);

	//power mode is normal
	temp = BMI->GyroPowerMode;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_LPM1, 1, &temp, 1,100);
}

/*
 * @brief reads raw accelerometer data
 *
 * @param rawAccelData keeps raw data
 *
 * @retval none
 * */
HAL_StatusTypeDef BMI088_Accel_ProcessRecData(Accel_t *finAccel) {
	uint8_t recData[6] = {};
	int16_t rawAccelData[3] = {};

	stat = HAL_I2C_Mem_Read(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_DATA_R, 1, recData, 6,100);

	if(stat != HAL_OK){
		return stat;
	}

	rawAccelData[0] = (recData[1] << 8) | recData[0];
	rawAccelData[1] = (recData[3] << 8) | recData[2];
	rawAccelData[2] = (recData[5] << 8) | recData[4];

	/********function?*********/
	//gets accel data in milig according to datasheet
	finAccel->accx = (float)rawAccelData[0] / 32768 * 1000 * powf(2,4) * 1.5;
	finAccel->accy = (float)rawAccelData[1] / 32768 * 1000 * powf(2,4) * 1.5;
	finAccel->accz = (float)rawAccelData[2] / 32768 * 1000 * powf(2,4) * 1.5;


	//conversion of milig to m2ps
	finAccel->accx /= 1000 ;
	finAccel->accy /= 1000 ;
	finAccel->accz /= 1000 ;
	/***************/
	finAccel->accx += 0.76;
	finAccel->accy += 0.02;
	finAccel->accz += 0.005;
	return stat;
}

/*
 * @brief reads raw gyroscope data
 *
 * @param rawGyroData keeps raw data
 *
 * @retval none
 * */
HAL_StatusTypeDef BMI088_Gyro_ProcessRecData(Gyro_t *finGyro) {
	uint8_t recData[6];
	uint16_t rawGyroData[3];
	stat = HAL_I2C_Mem_Read(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_DATA_R, 1, recData, 6, 100);

	if(stat != HAL_OK){
		return stat;
	}

	rawGyroData[0] = (recData[1] << 8) | recData[0];
	rawGyroData[1] = (recData[3] << 8) | recData[2];
	rawGyroData[2] = (recData[5] << 8) | recData[4];

	//converts gyro data dps from LSB
	finGyro->gyrox = rawGyroData[0] /  (float)BMI088_GYRO_LSB;
	finGyro->gyroy = rawGyroData[1] / (float)BMI088_GYRO_LSB;
	finGyro->gyroz = rawGyroData[2] / (float)BMI088_GYRO_LSB;

	finGyro->gyrox *= M_PI / 180.0f;
	finGyro->gyroy *= M_PI / 180.0f;
	finGyro->gyroz *= M_PI / 180.0f;

	return stat;
}





