/*
 * BME.c
 *
 *  Created on: Jun 30, 2025
 *      Author: AYŞENUR
 */
#include "BME280.h"
#include <stdio.h>
#include <math.h>
#include "utils.h"

extern I2C_HandleTypeDef hi2c1;
int32_t t_fine;

BME280_Config bmeConfig;
extern BME280_Digs digs;
BME280_Hum_Digs HumDigs;

extern float p_init, t_init;

extern uint8_t Rec_Press[3];
extern uint8_t Rec_Temp[3];
extern float temperature;
extern float pressure;
extern float altitude;

/* @brief BME280_Init Initialization of BME280
 *
 * @param Init pointer to Initialization struct
 *
 * @retval none
 * */

uint8_t BME280_Init(BME280_Config *bme280Config) {

	HAL_StatusTypeDef status = HAL_ERROR;
	uint8_t temp = 0;

	temp = 0xB6;
	status = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_Reset_R, 1, &temp, 1,
			100);

	if (status != HAL_OK) {
		return error_status(status, "BME280_Reset_R");
	}

	temp = bme280Config->PressOversampling | bme280Config->TempOversampling
			| SLEEP_MODE;

	status = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_CTRL_Meas_R, 1, &temp,
			1, 100);
	if (status != HAL_OK) {
		return error_status(status, "BME280_CTRL_Meas_R");
	}

	temp = 0;
	status = HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_CTRL_Hum, 1, &temp, 1,
			100);
	if (status != HAL_OK) {
		return error_status(status, "BME280_CTRL_Hum");
	}

	temp |= bme280Config->HumidOverSampling;
	status = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_CTRL_Hum, 1, &temp, 1,
			100);
	if (status != HAL_OK) {
		return error_status(status, "BME280_CTRL_Hum");
	}

	temp = bme280Config->tStandby | bme280Config->FilterCoeff;
	status = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_Config_R, 1, &temp, 1,
			100);
	if (status != HAL_OK) {
		return error_status(status, "BME280_Config_R");
	}

	temp = bme280Config->PressOversampling | bme280Config->TempOversampling
			| bme280Config->powerMode;
	status = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_CTRL_Meas_R, 1, &temp,
			1, 100);
	if (status != HAL_OK) {
		return error_status(status, "BME280_CTRL_Meas_R");
	}
	printf("BME280 bme280Configialized Successfully\n");
	return 0;
}

/* @brief BME280_GetDigs Geta Digs(trimming parameters) from sensor to compensation
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param HumDigs pointer to humidity digs
 *
 * @retval none
 * */

uint8_t BME280_Sensor_Init(void) {

	bmeConfig.tStandby = T_SB_0_5;
	bmeConfig.powerMode = NORMAL_MODE;
	bmeConfig.TempOversampling = OVERSAMPLING_T_2x;
	bmeConfig.PressOversampling = OVERSAMPLING_P_8x;
	bmeConfig.HumidOverSampling = OVERSAMPLING_H_2x;
	bmeConfig.FilterCoeff = FILTER_8;

	HAL_Delay(100);

	if (BME280_Init(&bmeConfig) != 0) {
		printf("BME280_Init not initialized!\n");
		return -1;
	}

	if (BME280_GetDigs(&digs, &HumDigs) != 0) {
		printf("BME280_GetDigs not initialized!\n");
		return -1;
	}

	// İlk okuma, sensör hazır olana kadar bekle
	while (1) {
		if (0 == IsBME280ReadyToRead()) {

			if (BME280_ReadTempVal(&digs, &t_init, Rec_Temp) != 0) {
				printf("BME280_ReadTempVal not initialized!\n");
				break;
			}

			if (BME280_ReadPressVal(&digs, &p_init, Rec_Press) != 0) {
				printf("BME280_ReadTempVal not initialized!\n");
				break;
			}
			break;
		}
	}

	return 0; // başarılı
}
uint8_t BME280_GetDigs(BME280_Digs *digs, BME280_Hum_Digs *HumDigs) {
	uint8_t theCalibData1[25] = { 0 }, theCalibData2[7] = { 0 };
	HAL_StatusTypeDef status = HAL_ERROR;

	status = HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, 0x88, 1, theCalibData1, 25,
			300);
	if (status != HAL_OK) {
		return -1;
	}

	status = HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, 0xE1, 1, theCalibData2, 7,
			200);
	if (status != HAL_OK) {
		return -1;
	}

	//trimming parameters of temperature sensor
	digs->dig_T1 = ((theCalibData1[1] << 8) | (theCalibData1[0]));
	digs->dig_T2 = ((theCalibData1[3] << 8) | (theCalibData1[2]));
	digs->dig_T3 = ((theCalibData1[5] << 8) | (theCalibData1[4]));

	//trimming parameters of pressure sensor
	digs->dig_P1 = ((theCalibData1[7] << 8) | (theCalibData1[6]));
	digs->dig_P2 = ((theCalibData1[9] << 8) | (theCalibData1[8]));
	digs->dig_P3 = ((theCalibData1[11] << 8) | (theCalibData1[10]));
	digs->dig_P4 = ((theCalibData1[13] << 8) | (theCalibData1[12]));
	digs->dig_P5 = ((theCalibData1[15] << 8) | (theCalibData1[14]));
	digs->dig_P6 = ((theCalibData1[17] << 8) | (theCalibData1[16]));
	digs->dig_P7 = ((theCalibData1[19] << 8) | (theCalibData1[18]));
	digs->dig_P8 = ((theCalibData1[21] << 8) | (theCalibData1[20]));
	digs->dig_P9 = ((theCalibData1[23] << 8) | (theCalibData1[22]));

	//trimming parameters of humidity sensor
	digs->dig_H1 = (theCalibData1[24]);
	HumDigs->dig_H2 = (theCalibData2[1] << 8) | theCalibData2[0];
	HumDigs->dig_H3 = theCalibData2[2];
	HumDigs->dig_H4 = (theCalibData2[3] << 4) | theCalibData2[3];
	HumDigs->dig_H5 = (theCalibData2[4] >> 4) | (theCalibData2[5] << 4);
	HumDigs->dig_H5 = theCalibData2[6];
	return 0;
}

/* @brief BME280_ReadTempVal reads raw temperature value and converts it
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param tmp pointer to variable that keeps temperature
 *
 * @retval none
 * */
uint8_t BME280_ReadTempVal(BME280_Digs *digs, float *tmp, uint8_t *recTemp) {
	int32_t rawTemp = 0;
	uint8_t temp[3] = { 0 };
	HAL_StatusTypeDef status = HAL_ERROR;

	if (recTemp[0] == 0 && recTemp[1] == 0 && recTemp[2] == 0) {
		status = HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Temp_R, 1, temp, 3,
				200);
		if (status != HAL_OK) {
			return -1;
		}
		recTemp[0] = temp[0];
		recTemp[1] = temp[1];
		recTemp[2] = temp[2];

	} else {
		temp[0] = recTemp[0];
		temp[1] = recTemp[1];
		temp[2] = recTemp[2];

	}
	rawTemp = (temp[2] >> 4) | (temp[1] << 4) | (temp[0] << 12);

	//converts raw data to temperature in degree celcius
	int32_t var1 = 0, var2 = 0, T = 0;
	var1 = ((((rawTemp >> 3) - ((int32_t) digs->dig_T1 << 1)))
			* ((int32_t) digs->dig_T2)) >> 11;
	var2 = (((((rawTemp >> 4) - ((int32_t) digs->dig_T1))
			* ((rawTemp >> 4) - ((int32_t) digs->dig_T1))) >> 12)
			* ((int32_t) digs->dig_T3)) >> 14;
	t_fine = var1 + var2;
	T = (t_fine * 5 + 128) >> 8;
	*tmp = T / 100.0f;
	return 0;
}

/* @brief BME280_ReadPressVal reads raw pressure value and converts it to altitude
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param altit pointer to variable that keeps altitude
 *
 * @retval none
 * */
uint8_t BME280_ReadPressVal(BME280_Digs *digs, float *press, uint8_t *recPress) {
	int32_t rawPress = 0;
	uint8_t temp[3] = { 0 };
	HAL_StatusTypeDef status = HAL_ERROR;

	if (recPress[0] == 0 && recPress[1] == 0 && recPress[2] == 0) {
		//reads raw pressure data from sensor by bits and bit shifting
		status = HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Press_R, 1, temp,
				3, 200);
		if (status != HAL_OK) {
			return -1;
		}
		recPress[0] = temp[0];
		recPress[1] = temp[1];
		recPress[2] = temp[2];
	}

	else {
		temp[0] = recPress[0];
		temp[1] = recPress[1];
		temp[2] = recPress[2];
	}
	rawPress = (temp[2] >> 4) | (temp[1] << 4) | (temp[0] << 12);
	//*rawpre = rawPress;
	//t_fine = 121423;
	//*t_f = t_fine;

	//converts raw pressure data to altitude in meters
	int64_t var1 = 0, var2 = 0, p = 0;
	var1 = ((int64_t) t_fine) - 128000;
	var2 = var1 * var1 * (int64_t) digs->dig_P6;
	var2 = var2 + ((var1 * (int64_t) digs->dig_P5) << 17);
	var2 = var2 + (((int64_t) digs->dig_P4) << 35);
	var1 = ((var1 * var1 * (int64_t) digs->dig_P3) >> 8)
			+ ((var1 * (int64_t) digs->dig_P2) << 12);
	var1 = (((((int64_t) 1) << 47) + var1)) * ((int64_t) digs->dig_P1) >> 33;
	if (var1 == 0) {
		return -1;
	}
	p = 1048576 - rawPress;
	p = (((p << 31) - var2) * 3125) / var1;
	var1 = (((int64_t) digs->dig_P9) * (p >> 13) * (p >> 13)) >> 25;
	var2 = (((int64_t) digs->dig_P8) * p) >> 19;
	p = ((p + var1 + var2) >> 8) + (((int64_t) digs->dig_P7) << 4);
	*press = p / 256.0f;
	return 0;
}

/* @brief BME280_ReadPressVal reads raw pressure value and converts it to altitude
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param HumDigs pointer to rest of the digs
 *
 * @param humid pointer to variable that keeps humidity
 *
 * @retval none
 * */
uint8_t BME280_ReadHumidVal(BME280_Digs *digs, BME280_Hum_Digs *HumDigs,
		float *humid) {
	int32_t rawHumid = 0;
	uint8_t temp[2] = { 0, 0 };
	HAL_StatusTypeDef status = HAL_ERROR;

	//reads raw humidity data from sensor by bits and bit shifting
	status = HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Humid_R, 1, temp, 2,
			200);
	if (status != HAL_OK) {
		return -1;
	}
	rawHumid = (temp[0] << 8) | temp[1];

	//converts raw humidity data to humidity in %RH
	int32_t v_x1_u32r = 0;
	v_x1_u32r = (t_fine - ((int32_t) 76800));
	v_x1_u32r = (((((rawHumid << 14) - (((int32_t) HumDigs->dig_H4) << 20)
			- (((int32_t) HumDigs->dig_H5) * v_x1_u32r)) + ((int32_t) 16384))
			>> 15)
			* (((((((v_x1_u32r * ((int32_t) HumDigs->dig_H6)) >> 10)
					* (((v_x1_u32r * ((int32_t) HumDigs->dig_H3)) >> 11)
							+ ((int32_t) 32768))) >> 10) + ((int32_t) 2097152))
					* ((int32_t) HumDigs->dig_H2) + 8192) >> 14));
	v_x1_u32r = (v_x1_u32r
			- (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7)
					* ((int32_t) digs->dig_H1)) >> 4));
	v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
	v_x1_u32r = (v_x1_u32r > 419430400 ? 41930400 : v_x1_u32r);
	v_x1_u32r = (v_x1_u32r >> 12);
	*humid = v_x1_u32r / 1024.0f;
	return 0;
}

/* @brief IsBMEReadyToRead reads raw pressure value and converts it to altitude
 *
 * @retval Is BME280 ready to read data
 * */
uint8_t IsBME280ReadyToRead() {
	uint8_t isReady = 0;
	HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Status_R, 1, &isReady, 1, 100);

	if (!(isReady & (1 << 3)) && !(isReady & (1 << 0))) {
		return 0;
	} else {
		return -1;
	}

}

/* @brief PressuretoAltitude converts pressure and temperature data to altitude
 *
 * @param t0 pointer to bme280Configial temperature
 *
 * @param p0 pointer to initial pressure
 *
 * @param altit pointer to variable that keeps altitude
 *
 * @param press pointer to variable that keeps pressure
 *
 * @retval none
 * */
void PressuretoAltitude(float *t0, float *p0, float *altit, float *press) {
	*altit = (*t0 + 273.15) / 0.0065;
	float temp = (*press / 101400);
	*altit *= (1 - powf(temp, 0.1903));

}
