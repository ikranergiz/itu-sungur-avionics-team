/*
 * mpu6050.h
 *
 *  Created on: Apr 3, 2025
 *      Author: ikranergiz
 */
#include <stdint.h>

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_
typedef struct {
	float Ax;
	float Ay;
	float Az;
} Accel_Data;

typedef struct {
	float Gx;
	float Gy;
	float Gz;
} Gyro_Data;

void MPU6050_Init(void);
Accel_Data ReadAccelData(void);
Gyro_Data ReadGyroData(void);

#define MPU6050_DEV_ADDR 		(0x68 << 1)
#define GYRO_CONFIG_ADRR 		(0x1B) //27
#define WHO_AM_I 				(0x75)
#define PWR_MNGMT_1 			(0x6B) //107
#define CONFIG 					(0x1A) //26
#define SMPRT_DIV 				(0x19) //25
#define GYRO_CONFIG 			(0x1B)
#define ACCEL_CONFIG 			(0x1C)
#define GYRO_CONFIG 			(0x1B)
#define ACCEL_CONFIG 			(0x1C)
#define ACCEL_XOUT_H 			(0x3B)
#define GYRO_XOUT_H 			(0x43)
#define LSB_ACCEL 				16384
#define LSB_GYRO 				131

#define MPU6050_WHO_AM_I_EXPECTED  0x68

#endif /* INC_MPU6050_H_ */
