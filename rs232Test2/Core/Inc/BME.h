/*
 * BME.h
 *
 *  Created on: Aug 7, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_BME_H_
#define INC_BME_H_

#include "main.h"

//SDO is connected to GND pin
#define BME280ADDR (0x76 << 1)

/*
 * BMP280 Registers
 *
 * */
#define BME280_ID_R        0xD0
//you should read 0x60 from this register for BME280
#define BME280_Reset_R     0xE0
//write only register "0xB6" should be written to reset
#define BME280_CTRL_Hum    0xF2
//sets the humidity data acquisition options
//note:changes in this register only becomes effective
//after a write operation to  "ctr meas"
#define BME280_Status_R    0xF3
//is device ready to data reading
#define BME280_CTRL_Meas_R 0xF4
//oversampling time of pressure and temperature data and power mode
#define BME280_Config_R    0xF5
//inactive duration, constant of iir filter, interface delection
//note: writes in normal mode can be ignored
#define BME280_Press_R     0xF7//8 9
#define BME280_Temp_R      0xFA
#define BME280_Humid_R     0xFD

#define P_0 101400.0f
#define T_0 25.0f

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


#endif /* INC_BME_H_ */
