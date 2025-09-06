/*
 * IMUfilter.h
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_IMUFILTER_H_
#define INC_IMUFILTER_H_

#include "BMI088.h"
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

int comp(const void *a, const void *b);
float MedianOfArray(float *array);

void MedianFilter(void);

void KalmanInit(void);
void JacobianCalcF(float *dt);
void BodyToWorldFrame_Gyro(void);
void StateEstimation(float *dt);
void matrix_multiply(float *A, float *B, float *C, int m, int n, int p);
void ErrorCovPredict(void);
void KalmanGainCalc(void);
void StateUpdate(void);
void ErrorCovUpdate(void);

void PredictionStep(float *dt);
void UpdateStep(void);

#endif /* INC_IMUFILTER_H_ */
