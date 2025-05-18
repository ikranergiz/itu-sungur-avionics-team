/*
 * mpu6050.h
 *
 *  Created on: Apr 3, 2025
 *      Author: ikranergiz
 */
#include <stdint.h>

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

extern float Gx_offset;
extern float Gy_offset;
extern float Gz_offset;

extern float Ax_offset;
extern float Ay_offset;
extern float Az_offset;


typedef struct {
	float Ax;
	float Ay;
	float Az;
} AccelData;

typedef struct {
	float Gx;
	float Gy;
	float Gz;
} GyroData;

void MPU6050Init(void);
void ReadAccelData(AccelData *AccelData);
void ReadGyroData(GyroData *GyroData);
void MPU6050SelfTest(void);
void CalibrateGyro(void);
void CalibrateAccel(void);
void GetAccelAngles(AccelData *AccelData, float *PhiHatAccRad, float *ThetaHatAccRad);
void RadToDeg(float *RadAngle, float *DegAngle);
void GetGyroAngles(GyroData *GyroData, float *PhiHatRad, float *ThetaHatRad, float *PhiDotRad, float *ThetaDotRad);
void GetIMUData(AccelData *AccelData, GyroData *GyroData);
void ComplementaryFilter(float *PhiHatRad, float *ThetaHatRad, float *PhiHatAccRad, float *ThetaHatAccRad,
						float *PhiDotRad, float *ThetaDotRad);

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
#define LSB_ACCEL 				2048.0f
#define LSB_GYRO 				16.4f

#define MPU6050_WHO_AM_I_EXPECTED  		0x68
#define G_MPS2 							 9.81000000000f
#define RAD_TO_DEG 						57.2957795131f
#define M_PI 							3.14159265358979323846
#define ALPHA 							0.05f // should be checked again
#define DELTA_T							1000
#define SAMPLE_TIME_MS_USB 				20

#endif /* INC_MPU6050_H_ */
