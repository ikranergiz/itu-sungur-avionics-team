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
#define CFG_REG               (0x1A)
#define SMPLRT_DIV            (0x19)
#define ACCEL_CONFIG          (0x1C)
#define ACCEL_XOUT            (0x3B)
#define GYRO_CONFIG           (0x1B)
#define GYRO_XOUT             (0x43)

#define Accel_LSB 16384.0
#define Gyro_LSB 131.0


#define g ((float)9.81)
#define KALMAN_PREDICT_PERIOD_MS 10
#define KALMAN_UPDATE_PERIOD_MS 100

#define KALMAN_P_INIT 0.01f
#define KALMAN_Q 0.001f
#define KALMAN_R 0.011f
#define MPU6050_ACC_RAW_TO_MPS2 0.00059875482f;
#define MPU6050_GYR_RAW_TO_RPS  0.00013316369f;


typedef struct {

	double phi_r;
	double theta_r;

	double P[2][2];

	double Q[2];
	double R[3];

} EKF;

typedef struct {
    float x[2];      // [phi, theta]
    float P[2][2];   // Covariance matrix
    float Q[2][2];   // Process noise
    float R;         // Measurement noise (scalar)
    float dt;
} EKF_t;



void MPU6050_Init();
void MPU6050_Read_Accel(int16_t *accel);
void MPU6050_Read_Gyro(int16_t *gyro);
void MPU6050_Kalman_1D(float *KalmanState, float *KalmanUncertainty, float KalmanInput,float KalmanMeasurement,double dt);


void EKF_Init(EKF *ekf, double Pin, double Q[2], double R[3]);
void EKF_Predict(EKF *ekf, double p_rps, double q_rps, double r_rps, float sampleTime_s);
void EKF_Update(EKF *ekf, double ax_mps2, double ay_mps2, double az_mps2);

void GPT_EKF_Init(EKF_t* ekf, float dt, float q_phi, float q_theta, float r);
void GPT_EKF_Predict(EKF_t* ekf, float gx, float gy);
void GPT_EKF_Update(EKF_t* ekf, float az);

#endif /* INC_MPU6050_H_ */
