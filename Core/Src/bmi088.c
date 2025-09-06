/*
 * BMI088.c
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */
#include "BMI088.h"
#include "utils.h"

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
uint8_t BMI088_Init(BMI088_TypeDef *BMI) {
	uint8_t temp;
	/*********Accelerometer Settings*********/
	//turns accelerometer on
	temp = 0x04;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_PWR_CTRL_R, 1,
			&temp, 1, 100);

	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_ACC_PWR_CTRL_R");
	}
	temp = 0x00;
	stat = HAL_I2C_Mem_Read(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_PWR_CTRL_R, 1,
			&temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_ACC_PWR_CTRL_R");
	}
	//power mode is active mode
	temp = 0x00;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_PWR_CFG_R, 1,
			&temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_ACC_PWR_CFG_R");
	}
	//range scale is +-24g
	temp = BMI->AccRange;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_RANGE_R, 1,
			&temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_ACC_RANGE_R");
	}
	//arranges low pass filter bandwidth and output data rate
	temp = BMI->AccBandwidth | BMI->AccODR;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_CFG_R, 1,
			&temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_ACC_CFG_R");
	}
	/*********Gyroscope Settings*********/
	//range is +-125 degree per second(dps)
	temp = BMI->GyroRange;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_RANGE_R, 1,
			&temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_GYRO_RANGE_R");
	}
	//arranges low pass filter bandwidth and output data rate
	temp = BMI->GyroBandwithODR;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_BANDWIDTH_R,
			1, &temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_GYRO_BANDWIDTH_R");
	}
	//power mode is normal
	temp = BMI->GyroPowerMode;
	stat = HAL_I2C_Mem_Write(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_LPM1, 1,
			&temp, 1, 100);
	if (stat != HAL_OK) {
		return error_status(stat, "BMI088_GYRO_LPM1");
	}
	return 0;
}

/*
 * @brief reads raw accelerometer data
 *
 * @param rawAccelData keeps raw data
 *
 * @retval none
 * */
HAL_StatusTypeDef BMI088_Accel_ProcessRecData(Accel_t *accel) {
	uint8_t recData[6] = { };
	int16_t rawAccelData[3] = { };

	stat = HAL_I2C_Mem_Read(&hi2c2, BMI088_ACC_ADDR, BMI088_ACC_DATA_R, 1,
			recData, 6, 100);

	if (stat != HAL_OK) {
		return stat;
	}

	rawAccelData[0] = (recData[1] << 8) | recData[0];
	rawAccelData[1] = (recData[3] << 8) | recData[2];
	rawAccelData[2] = (recData[5] << 8) | recData[4];

	/********function?*********/
	//gets accel data in milig according to datasheet
	accel->y = (float) rawAccelData[0] / 32768 * 1000 * powf(2, 4) * 1.5;
	accel->z = (float) rawAccelData[1] / 32768 * 1000 * powf(2, 4) * 1.5;
	accel->x = (float) rawAccelData[2] / 32768 * 1000 * powf(2, 4) * 1.5;

	//conversion of milig to m2ps
	accel->x /= 1000;
	accel->y /= 1000;
	accel->z /= 1000;
	/***************/
	return stat;
}

/*
 * @brief reads raw gyroscope data
 *
 * @param rawGyroData keeps raw data
 *
 * @retval none
 * */
HAL_StatusTypeDef BMI088_Gyro_ProcessRecData(Gyro_t *gyro) {
	uint8_t recData[6];
	uint16_t rawGyroData[3];
	stat = HAL_I2C_Mem_Read(&hi2c2, BMI088_GYRO_ADDR, BMI088_GYRO_DATA_R, 1,
			recData, 6, 100);

	if (stat != HAL_OK) {
		return stat;
	}

	rawGyroData[0] = (recData[1] << 8) | recData[0];
	rawGyroData[1] = (recData[3] << 8) | recData[2];
	rawGyroData[2] = (recData[5] << 8) | recData[4];

	//converts gyro data dps from LSB
	gyro->y = rawGyroData[0] / (float) BMI088_GYRO_LSB;
	gyro->z = rawGyroData[1] / (float) BMI088_GYRO_LSB;
	gyro->x = rawGyroData[2] / (float) BMI088_GYRO_LSB;

	gyro->x *= M_PI / 180.0f;
	gyro->y *= M_PI / 180.0f;
	gyro->z *= M_PI / 180.0f;

	return stat;
}

uint8_t BMI088_Sensor_Init(void) {
    BMI088_TypeDef bmi088Config;

    bmi088Config.AccPowerConfig  = ACC_POWERM_ACTIVE_MODE;
    bmi088Config.AccPowerControl = ACC_ON;
    bmi088Config.AccRange        = ACC_RANGE_24;
    bmi088Config.GyroPowerMode   = GYRO_POWERM_NORMAL_MODE;

    // Ayarlanabilir parametreler
    bmi088Config.AccBandwidth    = ACC_CFG_BWP_NORMAL;
    bmi088Config.AccODR          = ACC_CFG_ODR_100;
    bmi088Config.GyroRange       = GYRO_RANGE_500;

    HAL_Delay(100);

    if (BMI088_Init(&bmi088Config) != 0) {
        printf("BMI088_init not initialized!\n");
        return -1;
    }

    return 0; // Başarılı
}
