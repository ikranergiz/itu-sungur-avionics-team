/*
 * BME280.h
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_BME280_H_
#define INC_BME280_H_

#include "BME280_defs.h"
#include "main.h"

typedef struct{
	uint16_t dig_T1;
	int16_t dig_T2;
	int16_t dig_T3;

	uint16_t dig_P1;
	int16_t dig_P2;
	int16_t dig_P3;
	int16_t dig_P4;
	int16_t dig_P5;
	int16_t dig_P6;
	int16_t dig_P7;
	int16_t dig_P8;
	int16_t dig_P9;

	uint8_t dig_H1;
}BME280_Digs;

typedef struct {
	int16_t dig_H2;
	uint8_t dig_H3;
	int16_t dig_H4;
	int16_t dig_H5;
	int8_t dig_H6;
}BME280_Hum_Digs;

void BME280_Init();
void BME280_GetDigs(BME280_Digs *digs);
void BME280_ReadTempVal(BME280_Digs *digs, float *tmp);
void BME280_ReadPressVal(BME280_Digs *digs, uint32_t *press);
HAL_StatusTypeDef IsBMEReadyToRead();
void PressuretoAltitude(float *altit,uint32_t *pressure);



#endif /* INC_BME280_H_ */
