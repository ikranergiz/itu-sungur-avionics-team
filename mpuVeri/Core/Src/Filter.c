/*
 * Filter.c
 *
 *  Created on: Apr 20, 2025
 *      Author: AYŞENUR
 */
#include "Filter.h"

Gyro_Data gyroOffset;
Accel_Data AccelOffset;

/*
 * @brief calculating offset of gyroscope
 *
 * @retval none
 * */
void Calibrate_Gyro() {
	int samples = 2000;

	uint16_t gyro_data[3];

	for (int i = 0; i < samples; i++) {

		MPU6050_Read_Gyro(gyro_data);

		gyroOffset.gyroX += gyro_data[0];
		gyroOffset.gyroY += gyro_data[1];
		gyroOffset.gyroZ += gyro_data[2];

		HAL_Delay(1);
	}

	gyroOffset.gyroX /= samples;
	gyroOffset.gyroY /= samples;
	gyroOffset.gyroZ /= samples;

	//printf("Gyro Offsets - Gx: %.2f, Gy: %.2f, Gz: %.2f\n", GyroOffset.Gx,
	//		GyroOffset.Gy, GyroOffset.Gz);

}

/*
 * @brief calculating offset of accelerometer
 *
 * @retval none
 * */
void Calibrate_Accel() {
	int samples = 2000;

	float accel_data[3];

	AccelOffset.Accx = 0.0f;
	AccelOffset.Accy = 0.0f;
	AccelOffset.Accz = 0.0f;

	for (int i = 0; i < samples; i++) {

		MPU6050_Read_Accel(accel_data);

		AccelOffset.Accx += accel_data[0];
		AccelOffset.Accy += accel_data[1];
		AccelOffset.Accz += (accel_data[2] - 1.0f);

		HAL_Delay(1);
	}

	AccelOffset.Accx /= samples;
	AccelOffset.Accy /= samples;
	AccelOffset.Accz /= samples;

	//printf("Accel Offsets - Ax: %.2f, Ay: %.2f, Az: %.2f\n", AccelOffset.Ax,
	//		AccelOffset.Ay, AccelOffset.Az);

}

/*
 * @brief substracts offset value from raw data
 *
 * @param cGyro raw gyro data
 *
 * @param cAccel raw Accelero Data
 *
 * @retval none
 * */
void get_IMU(int16_t *gyro, int16_t *accel) {
	*(gyro++) -= gyroOffset.gyroX;
	*(gyro++) -= gyroOffset.gyroY;
	*(gyro++) -= gyroOffset.gyroZ;

}

/*
 * @brief predicts current state
 *
 * @param p gyro rate through x axis
 *
 * @param q gyro rate through y axis
 *
 * @param r gyro rate through z axis
 *
 * @param ekf contains values and matrices for kalman formulas
 *
 * @param dt delta time
 *
 * @retval none
 * */
void KalmanFilter_Predict(float p, float q, float r, Kalman *ekf, float dt) {
	//converting body frame to world frame
	//gyroscope model f(x,u)
	ekf->phiRate = p * 1 + q * sin(ekf->phi) * tan(ekf->theta)
			+ r * cos(ekf->theta) * tan(ekf->theta);
	ekf->thetaRate = p * 0 + q * cos(ekf->phi) - r * sin(ekf->phi);

	//state estimation
	ekf->phi += dt * ekf->phiRate;
	ekf->theta += dt * ekf->thetaRate;

	//updating error covariance
	//jacobian matrix of f(x,u)
	float A[2][2] = { { q * cos(ekf->phi) * tan(ekf->theta), q
			* (tan(ekf->theta) * tan(ekf->theta) + 1) * sin(ekf->phi)
			- r * sin(ekf->theta) }, { -q * sin(ekf->phi)
			- r * cos(ekf->phi) * tan(ekf->theta), -r
			* (tan(ekf->theta) * tan(ekf->theta) + 1) * sin(ekf->phi) } };
	//A * P + P * A'
	float Pnew[2][2] = { { 2 * A[0][0] * ekf->P[0][0] + A[0][1] * ekf->P[1][0]
			+ A[0][1] * ekf->P[0][1], A[0][0] * ekf->P[0][1]
			+ A[0][1] * ekf->P[1][1] + A[1][0] * ekf->P[0][0]
			+ A[1][1] * ekf->P[0][1] }, { A[1][0] * ekf->P[0][0]
			+ A[0][0] * ekf->P[1][0] + A[1][1] * ekf->P[1][0]
			+ A[0][1] * ekf->P[1][1], A[1][0] * ekf->P[0][1]
			+ A[1][1] * ekf->P[1][1] + A[1][0] * ekf->P[1][0]
			+ A[1][1] * ekf->P[1][1] } };
	//P + T * (A * P + P * A')
	ekf->P[0][0] += dt * (ekf->Q[0] + Pnew[0][0]);
	ekf->P[0][1] += dt * Pnew[0][1];
	ekf->P[1][0] += dt * Pnew[1][0];
	ekf->P[1][1] += dt * (ekf->Q[1] + Pnew[1][1]);

}
;

/*
 * @brief updates state according to measurements
 *
 * @param ax acceleration through x axis
 *
 * @param ay acceleration through y axis
 *
 * @param az acceleration through z axis
 *
 * @param ekf contains values and matrices for kalman formulas
 *
 * @param dt delta time
 *
 * @retval none
 * */
void KalmanFilter_Update(float ax, float ay, float az, Kalman *ekf, float dt) {
	//accelerometer model h(x,u)
	float h[3] = { g_t * sin(ekf->theta), -1 * g_t * cos(ekf->theta)
			* sin(ekf->phi), -1 * g_t * cos(ekf->theta) * cos(ekf->phi) };

	float C[3][2] = { { 0.0f, g_t * cos(ekf->theta) }, { -g_t * cos(ekf->phi)
			* cos(ekf->theta), g_t * sin(ekf->phi) * sin(ekf->theta) }, { g_t
			* sin(ekf->phi) * cos(ekf->theta), g_t * sin(ekf->theta)
			* cos(ekf->phi) } };
	//C * P
	float step1[3][2] = { { C[0][0] * ekf->P[0][0] + C[0][1] * ekf->P[1][0],
			C[0][0] * ekf->P[0][1] + C[0][1] * ekf->P[1][1] }, { C[1][0]
			* ekf->P[0][0] + C[1][1] * ekf->P[1][0], C[1][0] * ekf->P[0][1]
			+ C[1][1] * ekf->P[1][1] }, { C[2][0] * ekf->P[0][0]
			+ C[2][1] * ekf->P[2][1], C[2][0] * ekf->P[0][1]
			+ C[2][1] * ekf->P[1][1] } };

	//C * P * C' + R
	float step2[3][3] = { { step1[0][0] * C[0][0] + step1[0][1] * C[0][1]
			+ ekf->R[0][0], step1[0][0] * C[1][0] + step1[0][1] * C[1][1]
			+ ekf->R[0][1], step1[0][0] * C[2][0] + step1[0][1] * C[2][1]
			+ ekf->R[0][2] }, { step1[1][0] * C[0][0] + step1[1][1] * C[0][1]
			+ ekf->R[1][0], step1[1][0] * C[1][0] + step1[1][1] * C[1][1]
			+ ekf->R[1][1], step1[1][0] * C[2][0] + step1[1][1] * C[2][1]
			+ ekf->R[1][2] }, { step1[2][0] * C[0][0] + step1[2][1] * C[0][1]
			+ ekf->R[2][0], step1[2][0] * C[1][0] + step1[2][1] * C[1][1]
			+ ekf->R[2][1], step1[2][0] * C[2][0] + step1[2][1] * C[2][1]
			+ ekf->R[2][2] } };

	//P * C'
	float step3[2][3] = { { ekf->P[0][0] * C[0][0] + ekf->P[0][1] * C[0][1],
			ekf->P[0][0] * C[1][0] + ekf->P[0][1] * C[1][1], ekf->P[0][0]
					* C[2][0] + ekf->P[0][1] * C[2][1] }, { ekf->P[1][0]
			* C[0][0] + ekf->P[1][1] * C[0][1], ekf->P[1][0] * C[1][0]
			+ ekf->P[1][1] * C[1][1], ekf->P[1][0] * C[2][0]
			+ ekf->P[1][1] * C[2][1] } };

	//P * C' * (C * P * C' + R)
	float KalmanGain[2][3] = { { step3[0][0] * step2[0][0]
			+ step3[0][1] * step2[0][1] + step3[0][2] * step2[0][2], step3[0][0]
			* step2[1][0] + step3[0][1] * step2[1][1]
			+ step3[0][2] * step2[1][2], step3[0][0] * step2[2][0]
			+ step3[0][1] * step2[2][1] + step3[0][2] * step2[2][2] }, {
			step3[1][0] * step2[0][0] + step3[1][1] * step2[0][1]
					+ step3[1][2] * step2[0][2], step3[1][0] * step2[1][0]
					+ step3[1][1] * step2[1][1] + step3[1][2] * step2[1][2],
			step3[1][0] * step2[2][0] + step3[1][1] * step2[2][1]
					+ step3[1][2] * step2[2][2] } };

	ekf->phi += KalmanGain[0][0] * (ax - h[0]) + KalmanGain[0][1] * (ay - h[1])
			+ KalmanGain[0][2] * (az - h[2]);
	ekf->theta += KalmanGain[1][0] * (ax - h[0])
			+ KalmanGain[1][1] * (ay - h[1]) + KalmanGain[1][2] * (az - h[2]);

	//updating P = (I - K* C) * P
	ekf->P[0][0] *= ekf->P[0][0]
			- (KalmanGain[0][0] * C[0][0] + KalmanGain[0][1] * C[1][0]
					+ KalmanGain[0][2] * C[2][0]);
	ekf->P[0][1] *= ekf->P[0][1]
			- (KalmanGain[0][0] * C[0][1] + KalmanGain[0][1] * C[1][1]
					+ KalmanGain[0][2] * C[2][1]);
	ekf->P[1][0] *= ekf->P[1][0]
			- (KalmanGain[1][0] * C[0][0] + KalmanGain[1][1] * C[1][0]
					+ KalmanGain[1][2] * C[2][0]);
	ekf->P[1][1] *= ekf->P[1][1]
			- (KalmanGain[1][0] * C[0][1] + KalmanGain[1][1] * C[1][1]
					+ KalmanGain[1][2] * C[2][1]);

}

