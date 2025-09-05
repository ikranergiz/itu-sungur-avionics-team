/*
 * sit_sut.h
 *
 *  Created on: Aug 4, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_SIT_SUT_H_
#define INC_SIT_SUT_H_

#include "main.h"

//common commands of stop and starts
#define HEADER 0xAA
#define FOOTER1 0x0D
#define FOOTER2 0x0A

//*************start command macros***********
#define SIT_COMMAND 0x20
#define SIT_CHECKSUM 0xCA

#define SUT_COMMAND 0x22
#define SUT_CHECKSUM 0xCC

//*************stop command macros************
#define STOP_COMMAND 0x24
#define STOP_CEHCKSUM 0xCE

#define COMBUSTION_PREVENTION_TIME 5.0f
#define THRESHOLD_ALTITUDE 85

typedef union {
	float sayi_f32;
	uint8_t array[4];
} float_uint8_converter;

typedef enum {
	SIT_START, SUT_START, STOP
} TestFlag_t;

typedef struct {

	float altitude;
	float pressure;
	Accel_t a;
	Gyro_t g;

} TestData_t;

void HandleTestCommand(TestFlag_t *test, uint8_t *cmd);
void IsStop(TestFlag_t *flag);
unsigned char getCheckSum(uint8_t *data);
void getSitData(TestData_t *testData, float altitude, float pressure,
		Accel_t a, Gyro_t g);
void SUTdataConverter(TestData_t *testData, uint8_t *arr);
void SITdataConverter(TestData_t *testData, uint8_t *arr);
#endif /* INC_SIT_SUT_H_ */
