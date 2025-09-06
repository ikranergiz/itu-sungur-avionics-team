/*
 * BME280.h
 *
 *  Created on: Jul 1, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_BME280_H_
#define INC_BME280_H_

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

/*
 * BME280_CTRL_Hum parameters
 *
 * */
//humidity oversampling
#define OVERSAMPLING_H_1x  0b00000001//0x01
#define OVERSAMPLING_H_2x  0b00000010//0x02
#define OVERSAMPLING_H_4x  0b00000011//0x03
#define OVERSAMPLING_H_8x  0b00000100//0x04
#define OVERSAMPLING_H_16x 0b00000101//0x05

//76543210
/*
 * BME280_CTRL_Meas_R parameters
 *
 * */
//pressure oversampling-----------------------
#define OVERSAMPLING_P_1x  0b00000100//0x04
#define OVERSAMPLING_P_2x  0b00001000//0x08
#define OVERSAMPLING_P_4x  0b00001100//0x09
#define OVERSAMPLING_P_8x  0b00010000//0x10
#define OVERSAMPLING_P_16x 0b00010100//0x14

//temperature oversampling--------------------
#define OVERSAMPLING_T_1x  0b00100000//0x20
#define OVERSAMPLING_T_2x  0b01000000//0x40
#define OVERSAMPLING_T_4x  0b01100000//0x50
#define OVERSAMPLING_T_8x  0b10000000//0x80
#define OVERSAMPLING_T_16x 0b10100000//0x90

//power mode----------------------------------
#define SLEEP_MODE  0b00000000//0x00
#define FORCED_MODE 0b00000001//0x01
#define NORMAL_MODE 0b00000011//0x03

/*
 * BME280_Config_R Paramters
 *
 * */

//inactive duration(standby)
#define T_SB_0_5  0b00000000
#define T_SB_62_5 0b00100000
#define T_SB_125  0b01000000
#define T_SB_250  0b01100000
#define T_SB_500  0b10000000
#define T_SB_1000 0b10100000
#define T_SB_20   0b11000000
#define T_SB_10   0b11100000

//iir filter coefficient
#define FILTER_OFF  0b00000000//0x00
#define FILTER_2    0b00000100//0x04
#define FILTER_4    0b00001000//0x08
#define FILTER_8    0b00001100//0x0C
#define FILTER_16   0b00010000//0x10

typedef struct {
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
} BME280_Digs;

typedef struct {
	int16_t dig_H2;
	uint8_t dig_H3;
	int16_t dig_H4;
	int16_t dig_H5;
	int8_t dig_H6;
} BME280_Hum_Digs;

typedef struct {
	uint8_t powerMode;
	uint8_t TempOversampling;
	uint8_t PressOversampling;
	uint8_t HumidOverSampling;
	uint8_t tStandby;
	uint8_t FilterCoeff;
} BME280_Config;

uint8_t BME280_Init(BME280_Config *bme280Config);
uint8_t BME280_GetDigs(BME280_Digs *digs, BME280_Hum_Digs *HumDigs);

uint8_t BME280_ReadTempVal(BME280_Digs *digs, float *tmp, uint8_t *recTemp);
uint8_t BME280_ReadPressVal(BME280_Digs *digs, float *press, uint8_t *recPress);
uint8_t BME280_ReadHumidVal(BME280_Digs *digs, BME280_Hum_Digs *HumDigs,
		float *humid);

HAL_StatusTypeDef IsBME280ReadyToRead();

void PressuretoAltitude(float *t0, float *p0, float *altit, float *pressure);
uint8_t BME280_Sensor_Init(void);

#endif /* INC_BME280_H_ */
