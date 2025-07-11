/*
 * BME.c
 *
 *  Created on: Jun 30, 2025
 *      Author: AYŞENUR
 */
#include "BME280.h"

extern I2C_HandleTypeDef hi2c2;
int32_t t_fine;

/* @brief BME280_Init Initialization of BME280
 *
 * @param Init pointer to Initialization struct
 *
 * @retval none
 * */
void BME280_Init(BME_Init *Init) {
	uint8_t temp;
	//reset sensor
	temp = 0xB6;
	HAL_I2C_Mem_Write(&hi2c2, BME280ADDR, BME280_Reset_R, 1, &temp, 1, 100);

	temp = Init->PressOversampling | Init->TempOversampling | SLEEP_MODE;
	HAL_I2C_Mem_Write(&hi2c2, BME280ADDR, BME280_CTRL_Meas_R, 1, &temp, 1, 100);

	temp = 0;
	HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, BME280_CTRL_Hum, 1, &temp, 1, 100);

	temp |= Init->HumidOverSampling;
	HAL_I2C_Mem_Write(&hi2c2, BME280ADDR, BME280_CTRL_Hum, 1, &temp, 1, 100);

	temp = Init->tStandby | Init->FilterCoeff;
	HAL_I2C_Mem_Write(&hi2c2, BME280ADDR, BME280_Config_R, 1, &temp, 1, 100);

	temp = Init->PressOversampling | Init->TempOversampling | Init->powerMode;
	HAL_I2C_Mem_Write(&hi2c2, BME280ADDR, BME280_CTRL_Meas_R, 1, &temp, 1, 100);
}

/* @brief BME280_GetDigs Geta Digs(trimming parameters) from sensor to compensation
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param HumDigs pointer to humidity digs
 *
 * @retval none
 * */
void BME280_GetDigs(BME280_Digs *digs, BME280_Hum_Digs *HumDigs) {
	uint8_t theCalibData1[25], theCalibData2[7];

	HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, 0x88, 1, theCalibData1, 25, 300);
	HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, 0xE1, 1, theCalibData2, 7, 200);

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
}

/* @brief BME280_ReadTempVal reads raw temperature value and converts it
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param tmp pointer to variable that keeps temperature
 *
 * @retval none
 * */
void BME280_ReadTempVal(BME280_Digs *digs, float *tmp, uint8_t *recTemp) {
	int32_t rawTemp;
	uint8_t temp[3];
	if (recTemp == NULL) {
		HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, BME280_Temp_R, 1, temp, 3, 200);
	} else {
		temp[0] = recTemp[0];
		temp[1] = recTemp[1];
		temp[2] = recTemp[2];
	}
	rawTemp = (temp[2] >> 4) | (temp[1] << 4) | (temp[0] << 12);

	//converts raw data to temperature in degree celcius
	int32_t var1, var2, T;
	var1 = ((((rawTemp >> 3) - ((int32_t) digs->dig_T1 << 1)))
			* ((int32_t) digs->dig_T2)) >> 11;
	var2 = (((((rawTemp >> 4) - ((int32_t) digs->dig_T1))
			* ((rawTemp >> 4) - ((int32_t) digs->dig_T1))) >> 12)
			* ((int32_t) digs->dig_T3)) >> 14;
	t_fine = var1 + var2;
	T = (t_fine * 5 + 128) >> 8;
	*tmp = T / 100.0f;
}

/* @brief BME280_ReadPressVal reads raw pressure value and converts it to altitude
 *
 * @param digs pointer to first part of digs(trimming parameters)
 *
 * @param altit pointer to variable that keeps altitude
 *
 * @retval none
 * */
void BME280_ReadPressVal(BME280_Digs *digs, float *press, uint8_t *recPress) {
	int32_t rawPress;
	uint8_t temp[3];
	if (recPress == NULL) {
		//reads raw pressure data from sensor by bits and bit shifting
		HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, BME280_Press_R, 1, temp, 3, 200);
	} else {
		temp[0] = recPress[0];
		temp[1] = recPress[1];
		temp[2] = recPress[2];
	}
	rawPress = (temp[2] >> 4) | (temp[1] << 4) | (temp[0] << 12);
	//*rawpre = rawPress;
	//t_fine = 121423;
	//*t_f = t_fine;

	//converts raw pressure data to altitude in meters
	int64_t var1, var2, p;
	var1 = ((int64_t) t_fine) - 128000;
	var2 = var1 * var1 * (int64_t) digs->dig_P6;
	var2 = var2 + ((var1 * (int64_t) digs->dig_P5) << 17);
	var2 = var2 + (((int64_t) digs->dig_P4) << 35);
	var1 = ((var1 * var1 * (int64_t) digs->dig_P3) >> 8)
			+ ((var1 * (int64_t) digs->dig_P2) << 12);
	var1 = (((((int64_t) 1) << 47) + var1)) * ((int64_t) digs->dig_P1) >> 33;
	if (var1 == 0) {
		return;
	}
	p = 1048576 - rawPress;
	p = (((p << 31) - var2) * 3125) / var1;
	var1 = (((int64_t) digs->dig_P9) * (p >> 13) * (p >> 13)) >> 25;
	var2 = (((int64_t) digs->dig_P8) * p) >> 19;
	p = ((p + var1 + var2) >> 8) + (((int64_t) digs->dig_P7) << 4);
	*press = p / 256.0f;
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
void BME280_ReadHumidVal(BME280_Digs *digs, BME280_Hum_Digs *HumDigs,
		float *humid) {
	int32_t rawHumid;
	uint8_t temp[2];
	//reads raw humidity data from sensor by bits and bit shifting
	HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, BME280_Humid_R, 1, temp, 2, 200);
	rawHumid = (temp[0] << 8) | temp[1];

	//converts raw humidity data to humidity in %RH
	int32_t v_x1_u32r;
	v_x1_u32r = (t_fine - ((int32_t) 76800));
	v_x1_u32r = (((((rawHumid << 14) - (((int32_t) HumDigs->dig_H4) << 20)
			- (((int32_t) HumDigs->dig_H5) * v_x1_u32r)) + ((int32_t) 16384)) >> 15)
			* (((((((v_x1_u32r * ((int32_t) HumDigs->dig_H6)) >> 10) * (((v_x1_u32r * ((int32_t) HumDigs->dig_H3)) >> 11)
			+ ((int32_t) 32768))) >> 10) + ((int32_t) 2097152)) * ((int32_t) HumDigs->dig_H2) + 8192) >> 14));
	v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) * ((int32_t) digs->dig_H1)) >> 4));
	v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
	v_x1_u32r = (v_x1_u32r > 419430400 ? 41930400 : v_x1_u32r);
	v_x1_u32r = (v_x1_u32r >> 12);
	*humid = v_x1_u32r / 1024.0f;
}

/* @brief IsBMEReadyToRead reads raw pressure value and converts it to altitude
 *
 * @retval Is BME280 ready to read data
 * */
HAL_StatusTypeDef IsBME280ReadyToRead() {
	uint8_t temp = 0x09, isReady = 0;
	HAL_I2C_Mem_Read(&hi2c2, BME280ADDR, BME280_Status_R, 1, &isReady, 1, 100);

	isReady &= temp;
	if (isReady == 0x00) {
		return HAL_OK;
	} else {
		return HAL_ERROR;
	}

}

/* @brief PressuretoAltitude converts pressure and temperature data to altitude
 *
 * @param t0 pointer to initial temperature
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
	float temp = (*press / *p0);
	*altit *= (1 - powf(temp, 0.1903));
}
