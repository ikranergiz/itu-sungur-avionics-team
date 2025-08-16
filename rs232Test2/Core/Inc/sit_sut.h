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

typedef union{
	float sayi_f32;
	uint8_t   array[4];
} float_uint8_converter;

/*typedef struct{
	float accx;
	float accy;
	float accz;
}Accel_t;

typedef struct{
	float roll;
	float pitch;
	float yaw;
}Gyro_t;*/

typedef enum{
	SIT_START,
	SUT_START,
	STOP
}TestFlag_t;


typedef struct{
	uint8_t header;
	float altitude;
	float pressure;
	uint8_t checksum;
	uint8_t footer1;
	uint8_t footer2;

}TestData_t;


void DoesTestStarted(TestFlag_t *test,uint8_t *cmd);
void IsStop(TestFlag_t *flag);
unsigned char check_sum_hesapla(uint8_t *veriPaketi);
void SITdataConverter(TestData_t *convert, uint8_t* arr);
void SUTdataConverter(TestData_t *convert, uint8_t* arr);


#endif /* INC_SIT_SUT_H_ */
