/*
 * BME280.c
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */
#include "BME280.h"

extern I2C_HandleTypeDef hi2c1;

HAL_StatusTypeDef sts;
int32_t t_fine;

void BME280_Init(){
	uint8_t temp = 0;

	temp = 0x00 ;
	sts = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_CTRL_Meas_R, 1, &temp, 1, 100);

	temp = 0x48;
	sts = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_Config_R, 1, &temp, 1, 100);

	temp = BME280_OSRST_x8 | BME280_OSRSP_x8 | BME280_POW_NORMAL;
	sts = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_CTRL_Meas_R, 1, &temp, 1, 100);

	temp = 0x01;
	sts = HAL_I2C_Mem_Write(&hi2c1, BME280ADDR, BME280_CTRL_Hum, 1, &temp, 1, 100);
}


void BME280_GetDigs(BME280_Digs *digs){
	uint8_t theCalibData1[25],theCalibData2[7];

	HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, 0x88, 1, theCalibData1, 25, 300);
	HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, 0xE1, 1, theCalibData2, 7, 200);
	digs->dig_T1 = ((theCalibData1[1] << 8)  | (theCalibData1[0]));
	digs->dig_T2 = ((theCalibData1[3] << 8)  | (theCalibData1[2]));
	digs->dig_T3 = ((theCalibData1[5] << 8)  | (theCalibData1[4]));

	digs->dig_P1 = ((theCalibData1[7] << 8)  | (theCalibData1[6]));
	digs->dig_P2 = ((theCalibData1[9] << 8)  | (theCalibData1[8]));
	digs->dig_P3 = ((theCalibData1[11] << 8) | (theCalibData1[10]));
	digs->dig_P4 = ((theCalibData1[13] << 8) | (theCalibData1[12]));
	digs->dig_P5 = ((theCalibData1[15] << 8) | (theCalibData1[14]));
	digs->dig_P6 = ((theCalibData1[17] << 8) | (theCalibData1[16]));
	digs->dig_P7 = ((theCalibData1[19] << 8) | (theCalibData1[18]));
	digs->dig_P8 = ((theCalibData1[21] << 8) | (theCalibData1[20]));
	digs->dig_P9 = ((theCalibData1[23] << 8) | (theCalibData1[22]));

	digs->dig_H1 = (theCalibData1[24]);
}


void BME280_ReadTempVal(BME280_Digs *digs, float *tmp){
	int32_t rawTemp;
		uint8_t temp[3];
		HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Temp_R, 1, temp, 3, 100);
		rawTemp = (temp[2] >> 4) | (temp[1] << 4) | (temp[0] << 12);


	int32_t var1,var2,T;
	var1 = ((((rawTemp >> 3) - ((int32_t)digs->dig_T1 << 1))) * ((int32_t)digs->dig_T2)) >> 11;
	var2 = (((((rawTemp>>4) - ((int32_t)digs->dig_T1)) * ((rawTemp >> 4) - ((int32_t)digs->dig_T1))) >>12)*((int32_t)digs->dig_T3)) >> 14;
	t_fine =var1 + var2;
	T = (t_fine * 5 + 128) >> 8;
	*tmp = T / 100.0f;
}

void BME280_ReadPressVal(BME280_Digs *digs, uint32_t *press){
	uint8_t recVal[3];
	uint32_t rawPress;

	HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Press_R, 1, recVal, 3, 300);
	rawPress = (recVal[2] >> 4) | (recVal[1] << 4) | (recVal[0] << 12);

	int32_t var1,var2;
	uint32_t p;

	var1 = (((int32_t)t_fine) >> 1) - (int32_t)64000;
	var2 = (((var1 >> 2) * (var1 >> 2)) >> 11) * ((int32_t) digs->dig_P6);
	var2 = var2 + ((var1 * ((int32_t) digs->dig_P5)) << 1);
	var2 = (var2 >> 2) + (((int32_t) digs->dig_P4) << 16);
	var1 = (((digs->dig_P3) * (((var1 >> 2)) >> 13)) >> 3)
			+ ((((int32_t) digs->dig_P2) * (var1 >> 1))) >> 18;
	var1 = ((((32768 + var1)) * ((int32_t) digs->dig_P1)) >> 15);
	if (var1 == 0) {
		return;
	}
	p = (((uint32_t) (((int32_t) 1048576) - rawPress) - (var2 >> 12))) * 3125;
	if (p < 0x80000000) {
		p = (p << 1) / ((uint32_t) var1);
	} else {
		p = (p / (uint32_t) var1) * 2;
	}
	var1 =
			(((int32_t) digs->dig_P9)
					* ((int32_t) (((p >> 3) * (p >> 3)) >> 13))) >> 12;
	var2 = (((int32_t) (p >> 2)) * ((int32_t) digs->dig_P8)) >> 13;
	p = (uint32_t) ((int32_t) p + ((var1 + var2 + digs->dig_P7) >> 4));
	*press = p;

}

HAL_StatusTypeDef IsBMEReadyToRead(){
	uint8_t temp = 0x09,isReady = 0;
	HAL_I2C_Mem_Read(&hi2c1, BME280ADDR, BME280_Status_R, 1, &isReady, 1, 100);

	isReady &= temp;
	if(isReady == 0x00){
		return HAL_OK;
	}
	else
	{
		return HAL_ERROR;
	}
}

void PressuretoAltitude(float *altit,uint32_t *pressure){
	*altit  = (T_0 + 273.15) / 0.0065;
	float temp = (*pressure / P_0);
	*altit *= (1 - powf(temp,0.1903));
	//*altit = 44330.0f*(1-powf(p/101325.0f,1.0f/5.255f));
}

