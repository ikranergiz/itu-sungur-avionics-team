/*
 * xxxx.h
 *
 *  Created on: Mar 9, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "main.h"
#include "math.h"

#define MPU6050_ADDR          (0x68 << 1)
#define WHO_AM_I              (0X75)
#define PWR_MGMT_1            (0x6B)
#define SMPLRT_DIV            (0x19)
#define ACCEL_CONFIG          (0x1C)
#define ACCEL_XOUT            (0x3B)
#define GYRO_CONFIG           (0x1B)
#define GYRO_XOUT             (0x43)

#define g ((float)9.81)
#define KALMAN_PREDICT_PERIOD_MS 5
#define KALMAN_UPDATE_PERIOD_MS 100

#define KALMAN_P_INIT 0.1f
#define KALMAN_Q 0.001f
#define KALMAN_R 0.011f
#define MPU6050_ACC_RAW_TO_MPS2 0.00059875482f;
#define MPU6050_GYR_RAW_TO_RPS  0.00013323124f;


typedef struct {

	float phi_r;
	float theta_r;

	float P[2][2];

	float Q[2];
	float R[3];

} EKF;



void MPU6050_Init(I2C_HandleTypeDef* I2C_Handle);
void MPU6050_Read_Accel(I2C_HandleTypeDef* I2C_Handle,int16_t *accel);
void MPU6050_Read_Gyro(I2C_HandleTypeDef* I2C_Handle,int16_t *gyro);
void MPU6050_Kalman_1D(float *KalmanState, float *KalmanUncertainty, float KalmanInput,float KalmanMeasurement,double dt);


void EKF_Init(EKF *ekf, float Pin, float Q[2], float R[3]);
void EKF_Predict(EKF *ekf, double p_rps, double q_rps, double r_rps, float sampleTime_s);
void EKF_Update(EKF *ekf, float ax_mps2, float ay_mps2, float az_mps2);

#endif /* INC_MPU6050_H_ */
