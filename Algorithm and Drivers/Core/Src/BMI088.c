/*
 * BMI088.c
 *
 *  Created on: Jun 1, 2025
 *      Author: AYŞENUR
 */
#include "BMI088.h"

extern I2C_HandleTypeDef hi2c1;
HAL_StatusTypeDef sts;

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
	HAL_I2C_Mem_Write(&hi2c1, BMI088_ACC_ADDR, BMI088_ACC_PWR_CTRL_R, 1, &temp,1, 100);

	//power mode is active mode
	temp = 0x00;
	HAL_I2C_Mem_Write(&hi2c1, BMI088_ACC_ADDR, BMI088_ACC_PWR_CFG_R, 1, &temp,1, 100);

	//range scale is +-24g
	temp = BMI->AccRange;
	HAL_I2C_Mem_Write(&hi2c1, BMI088_ACC_ADDR, BMI088_ACC_RANGE_R, 1, &temp, 1,100);

	//arranges low pass filter bandwidth and output data rate
	temp = BMI->AccBandwidth | BMI->AccODR;
	HAL_I2C_Mem_Write(&hi2c1, BMI088_ACC_ADDR, BMI088_ACC_CFG_R, 1, &temp, 1,100);

	/*********Gyroscope Settings*********/
	//range is +-125 degree per second(dps)
	temp = BMI->GyroRange;
	HAL_I2C_Mem_Write(&hi2c1, BMI088_GYRO_ADDR, BMI088_GYRO_RANGE_R, 1, &temp,1, 100);

	//arranges low pass filter bandwidth and output data rate
	temp = BMI->GyroBandwithODR;
	HAL_I2C_Mem_Write(&hi2c1, BMI088_GYRO_ADDR, BMI088_GYRO_BANDWIDTH_R, 1,&temp, 1, 100);

	//power mode is normal
	temp = BMI->GyroPowerMode;
	HAL_I2C_Mem_Write(&hi2c1, BMI088_GYRO_ADDR, BMI088_GYRO_LPM1, 1, &temp, 1,100);
}

/*
 * @brief reads raw accelerometer data
 *
 * @param rawAccelData keeps raw data
 *
 * @retval none
 * */
HAL_StatusTypeDef BMI088_Accel_ReadRawData(uint16_t *rawAccelData) {
	uint8_t recData[6] = { };
	sts = HAL_I2C_Mem_Read(&hi2c1, BMI088_ACC_ADDR, BMI088_ACC_DATA_R, 1, recData, 6,100);
	*rawAccelData = (recData[1] << 8) | recData[0];
	rawAccelData++;
	*rawAccelData = (recData[3] << 8) | recData[2];
	rawAccelData++;
	*rawAccelData = (recData[5] << 8) | recData[4];
	return sts;
}

/*
 * @brief reads raw gyroscope data
 *
 * @param rawGyroData keeps raw data
 *
 * @retval none
 * */
HAL_StatusTypeDef BMI088_Gyro_ReadRawData(uint16_t *rawGyroData) {
	uint8_t recData[6] = { };
	sts = HAL_I2C_Mem_Read(&hi2c1, BMI088_GYRO_ADDR, BMI088_GYRO_DATA_R, 1, recData, 6, 100);
	*rawGyroData = (recData[1] << 8) | recData[0];
	rawGyroData++;
	*rawGyroData = (recData[3] << 8) | recData[2];
	rawGyroData++;
	*rawGyroData = (recData[5] << 8) | recData[4];
	return sts;
}


/*
 * @brief reads raw gyroscope data
 *
 * @param rawGyroData keeps raw data
 *
 * @retval none
 * */
void GetData(uint16_t* Accel,uint16_t* Gyro,Accel_t *finAccel,Gyro_t * finGyro)
{
	//converts gyro data dps from LSB
	finGyro->pitch /= BMI088_GYRO_LSB;
	finGyro->roll /= BMI088_GYRO_LSB;
	finGyro->yaw /= BMI088_GYRO_LSB;

	//gets accel data in milig according to datasheet
	finAccel->accx = *Accel / 32768 * 1000 * powf(2,(float)0x03 + 1) * 1.5;
	finAccel->accy= *Accel / 32768 * 1000 * powf(2,(float)0x03 + 1) * 1.5;
	finAccel->accz = *Accel / 32768 * 1000 * powf(2,(float)0x03 + 1) * 1.5;

}

