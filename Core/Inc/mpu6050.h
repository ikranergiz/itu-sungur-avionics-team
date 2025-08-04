/*
 * mpu6050.h
 *
 *  Created on: Apr 3, 2025
 *      Author: ikranergiz
 */

#ifndef	MPU6050_H
#define MPU6050_H
#include <stdint.h>

extern float gx_offset;
extern float gy_offset;
extern float gz_offset;

extern float ax_offset;
extern float ay_offset;
extern float az_offset;

typedef struct {
	float ax;
	float ay;
	float az;
} AccelData;

typedef struct {
	float gx;
	float gy;
	float gz;
} GyroData;

int mpu6050_init(void);
int readDeviceId(uint8_t *id);
uint8_t read_accel_data(AccelData *accel_data);
uint8_t read_gyro_data(GyroData *gyro_data);
void mpu6050_test(void);
void calibrate_gyro(int samples);
void calibrate_accel(int samples);
void get_accel_angles(AccelData *accel_data, float *roll_rad, float *pitch_rad);
void rad_to_deg(float *angle_rad, float *angle_deg);
void get_gyro_angles(GyroData *gyro_data, float *roll_rad, float *pitch_rad, float *roll_dot_rad, float *pitch_dot_rad);
void get_imu_data(AccelData *accel_data, GyroData *gyro_data);
void complementary_filter(float *roll_rad, float *pitch_rad, float *roll_acc_rad, float *pitch_acc_rad,
						float *roll_dot_rad, float *pitch_dot_rad);


#define MPU6050_DEV_ADDR 		(0x68 << 1)
#define GYRO_CONFIG_ADRR 		(0x1B) //27
#define WHO_AM_I 				(0x75)
#define PWR_MNGMT_1 			(0x6B) //107
#define CONFIG 					(0x1A) //26
#define SMPRT_DIV 				(0x19) //25
#define GYRO_CONFIG 			(0x1B)
#define ACCEL_CONFIG 			(0x1C)
#define ACCEL_XOUT_H 			(0x3B)
#define GYRO_XOUT_H 			(0x43)
#define LSB_ACCEL 				2048.0f
#define LSB_GYRO 				16.4f

#define MPU6050_WHO_AM_I_EXPECTED  		0x68
#define G_MPS2 							9.81000000000f
#define RAD_TO_DEG 						57.2957795131f
#define M_PI 							3.14159265358979323846
#define ALPHA 							0.05f // should be checked again
#define DELTA_T							1000
#define SAMPLE_TIME_MS_USB 				20

#endif /* MPU6050_H*/
