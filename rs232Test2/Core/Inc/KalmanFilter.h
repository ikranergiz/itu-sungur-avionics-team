/*
 * KalmanFilter.h
 *
 *  Created on: Aug 6, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_KALMANFILTER_H_
#define INC_KALMANFILTER_H_
#include "main.h"

typedef struct{
	float ErrorCov[2][2];
	float KalmanGain[2][2];
	float F_jacob[2][2];
	float H_jacob[2][2];
	float Q[2][2];
	float R[2][2];

	float phi_rad;
	float theta_rad;

	float phi_dot;
	float theta_dot;
}Kalman_t;

void FilterInit();
void JacobianCalcF(float *dt);
void BodyToWorldFrame_Gyro();
void StateEstimation(float *dt);
void matrix_multiply(float *A, float *B, float *C, int m, int n, int p);
void ErrorCovPredict();
void KalmanGainCalc();
void StateUpdate();
void ErrorCovUpdate();

void PredictionStep(float *dt);
void UpdateStep();


#endif /* INC_KALMANFILTER_H_ */
