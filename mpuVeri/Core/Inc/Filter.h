/*
 * Filter.h
 *
 *  Created on: Apr 20, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_FILTER_H_
#define INC_FILTER_H_

#include "main.h"
#include "math.h"
#include "stdint.h"

#define g_t 9.81f

#define Pinit 0.1f
#define Rinit 0.011f
#define Qinit 0.001f

typedef struct{
	float phiRate;
	float thetaRate;

	float phi;
	float theta;

	//error covariance matrix
	float P[2][2];
	//covariance of dynamic modal(modal noise)
	float Q[2];
	float R[3][3];

}Kalman;

typedef struct{
	float gyroX;
	float gyroY;
	float gyroZ;
}Gyro_Data;

typedef struct{
	float Accx;
	float Accy;
	float Accz;
}Accel_Data;



void Calibrate_Gyro();
void Calibrate_Accel();
void get_IMU(int16_t *gyro, int16_t *accel);
void KalmanFilter_Predict(float p,float q,float r,Kalman *ekf,float dt);
void KalmanFilter_Update(float ax, float ay, float az,Kalman *ekf,float dt);

#endif /* INC_FILTER_H_ */
