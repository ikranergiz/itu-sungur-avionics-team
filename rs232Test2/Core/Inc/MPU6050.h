/*
 * MPU6050.h
 *
 *  Created on: Aug 3, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "main.h"


#define MPU6050_ADDR          (0x68 << 1)
#define WHO_AM_I              (0X75)
#define PWR_MGMT_1            (0x6B)
#define CFG_REG               (0x1A)
#define SMPLRT_DIV            (0x19)
#define ACCEL_CONFIG          (0x1C)
#define ACCEL_XOUT            (0x3B)
#define GYRO_CONFIG           (0x1B)
#define GYRO_XOUT             (0x43)

#define Accel_LSB 2048.0f
#define Gyro_LSB 65.5f

#define G 9.80665

typedef struct{
	float accelx;
	float accely;
	float accelz;
}Accel_t;

typedef struct{
	float x;
	float y;
	float z;
}Gyro_t;


void MPU6050_Init();
void Read_Gyro(Gyro_t *gyro);
void Read_Accel(Accel_t *accel);
void GetIMU(Accel_t *accel,Gyro_t *gyro,int16_t *rawAcc,int16_t *rawGyr);


#endif /* INC_MPU6050_H_ */
