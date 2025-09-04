/*
 * IMUfilter.c
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */
#include "imu_filters.h"

extern Accel_t a;
extern Gyro_t g;
extern Kalman_t kalman;

int cnt;
float max[5], may[5], maz[5];
float mgx[5], mgy[5], mgz[5];

int comp(const void *a, const void *b) {
	return (*(int*) b - *(int*) a);
}

float MedianOfArray(float *array) {
	float tempAr[5];
	for (int k = 0; k < 5; k++) {
		tempAr[k] = array[k];
	}
	qsort(tempAr, 5, sizeof(float), comp);
	return tempAr[2];
}

void MedianFilter() {
	max[cnt % 5] = a.x;
	may[cnt % 5] = a.y;
	maz[cnt % 5] = a.z;

	mgx[cnt % 5] = g.x;
	mgy[cnt % 5] = g.y;
	mgz[cnt % 5] = g.z;
	cnt++;

	a.x = MedianOfArray(max);
	a.y = MedianOfArray(may);
	a.z = MedianOfArray(maz);

	g.x = MedianOfArray(mgx);
	g.y = MedianOfArray(mgy);
	g.z = MedianOfArray(mgz);
}

/*
 * @brief KalmanInit initialization
 *
 * */
void KalmanInit() {
	//gyro error
	kalman.Q[0][0] = 0.01f;
	kalman.Q[0][1] = 0;
	kalman.Q[1][0] = 0;
	kalman.Q[1][1] = 0.001f;

	//accel error
	kalman.R[0][0] = 0.5f;
	kalman.R[0][1] = 0;
	kalman.R[1][0] = 0;
	kalman.R[1][1] = 0.5f;

	kalman.ErrorCov[0][0] = 1;
	kalman.ErrorCov[0][1] = 0;
	kalman.ErrorCov[1][0] = 0;
	kalman.ErrorCov[1][1] = 1;

	kalman.H_jacob[0][0] = 1;
	kalman.H_jacob[0][1] = 0;
	kalman.H_jacob[1][0] = 0;
	kalman.H_jacob[1][1] = 1;

	kalman.theta_rad = 0;
	kalman.phi_rad = 0;
}

/*
 * @brief JacobianCalcF calculation of jacobian of the f(x,u) according to previous time
 *
 * @param dt delta time
 *
 * */
void JacobianCalcF(float *dt) {
	kalman.F_jacob[0][0] = (*dt)
			* (g.y * cosf(kalman.phi_rad)
					* tanf(kalman.theta_rad)
					- g.z * sinf(kalman.phi_rad)
							* tanf(kalman.theta_rad)) + 1;

	kalman.F_jacob[0][1] = (*dt)
			* (g.y
					* (1
							/ (cosf(kalman.theta_rad)
									* cosf(kalman.theta_rad)))
					* sinf(kalman.phi_rad)
					+ g.z
							* (1
									/ (cosf(kalman.theta_rad)
											* cosf(kalman.theta_rad)))
							* cosf(kalman.phi_rad));

	kalman.F_jacob[1][0] = (*dt) * -1
			* (g.y * sinf(kalman.phi_rad)
					+ g.z * cosf(kalman.phi_rad));

	kalman.F_jacob[1][1] = 1;

}
/*
 * @brief BodyToWorldFrame_Gyro converting gyro data to world frame from body frame
 *
 * */
void BodyToWorldFrame_Gyro() {
	kalman.phi_dot = g.x
			+ sinf(kalman.phi_rad) * tanf(kalman.theta_rad)
					* g.y
			+ cosf(kalman.phi_rad) * tanf(kalman.theta_rad)
					* g.z;

	kalman.theta_dot = cosf(kalman.phi_rad) * g.y
			- sinf(kalman.phi_rad) * g.z;
}

/*
 * @brief StateEstimation current state estimation according to angular velocity
 *
 * @param delta time
 * */
void StateEstimation(float *dt) {
	kalman.phi_rad += kalman.phi_dot * (*dt);
	kalman.theta_rad += kalman.theta_dot * (*dt);
}

/*
 * @brief matrix_multiply matrix multiplying function
 *
 * @param A first element
 *
 * @param B second element
 *
 * @param C result of multiplication
 *
 * @param m line number of first element
 *
 * @param n common dimension
 *
 * @param p column number of second element
 * */
void matrix_multiply(float *A, float *B, float *C, int m, int n, int p) {

	for (int i = 0; i < m; i++) {
		for (int j = 0; j < p; j++) {
			C[i * p + j] = 0;
			for (int k = 0; k < n; k++) {
				C[i * p + j] += A[i * n + k] * B[k * p + j];
			}
		}
	}
}

/*
 * @brief ErrorCovPredict prediction  of error covariance matrix
 * */
void ErrorCovPredict() {

	float temp[2][2], f_t[2][2];
	f_t[0][0] = kalman.F_jacob[0][0];
	f_t[0][1] = kalman.F_jacob[1][0];
	f_t[1][0] = kalman.F_jacob[0][1];
	f_t[1][1] = kalman.F_jacob[1][1];

	matrix_multiply(&kalman.F_jacob[0][0], &kalman.ErrorCov[0][0],
			&temp[0][0], 2, 2, 2);

	matrix_multiply(&temp[0][0], &f_t[0][0], &kalman.ErrorCov[0][0], 2, 2,
			2);

	kalman.ErrorCov[0][0] += kalman.Q[0][0];
	kalman.ErrorCov[0][1] += kalman.Q[0][1];
	kalman.ErrorCov[1][0] += kalman.Q[1][0];
	kalman.ErrorCov[1][1] += kalman.Q[1][1];
}

/*
 * @brief KalmanGainCalc calculation of kalman gain
 *
 * */
void KalmanGainCalc() {
	float temp[2][2], temp2[2][2];

	matrix_multiply(kalman.H_jacob, kalman.ErrorCov, temp, 2, 2, 2);
	float H_t[2][2];
	H_t[0][0] = kalman.H_jacob[0][0];
	H_t[0][1] = kalman.H_jacob[1][0];
	H_t[1][0] = kalman.H_jacob[0][1];
	H_t[1][1] = kalman.H_jacob[1][1];

	matrix_multiply(temp, H_t, temp2, 2, 2, 2);

	temp2[0][0] += kalman.R[0][0];
	temp2[0][1] += kalman.R[0][1];
	temp2[1][0] += kalman.R[1][0];
	temp2[1][1] += kalman.R[1][1];

	float inverseFactor = 1
			/ (temp2[0][0] * temp2[1][1] - temp2[0][1] * temp2[1][0]);

	if ((temp2[0][0] * temp2[1][1] - temp2[0][1] * temp2[1][0]) == 0) {
		inverseFactor = 0;
	}
	temp[0][0] = temp2[1][1] * inverseFactor;
	temp[0][1] = temp2[0][1] * inverseFactor * (-1);
	temp[1][0] = temp2[1][0] * inverseFactor * (-1);
	temp[1][1] = temp2[0][0] * inverseFactor;

	matrix_multiply(kalman.ErrorCov, H_t, temp2, 2, 2, 2);
	matrix_multiply(temp2, temp, kalman.KalmanGain, 2, 2, 2);
}

/*
 * @brief StateUpdate updates state estimation according to acceleration
 * */
void StateUpdate() {
	float temp[2], temp2[2];

	temp[0] = atan2f(a.z, a.y);
	temp[1] = atan2f(a.x,
			sqrtf(
					a.y * a.y
							+ a.z * a.z));

	temp[0] -= kalman.phi_rad;
	temp[1] -= kalman.theta_rad;

	matrix_multiply(kalman.KalmanGain, temp, temp2, 2, 2, 1);

	kalman.phi_rad += temp2[0];
	kalman.theta_rad += temp2[1];

}

/*
 * @brief ErrorCovUpdate updates error covariance according to acceleration
 * */
void ErrorCovUpdate() {
	float temp[2][2], temp2[2][2];

	matrix_multiply(kalman.KalmanGain, kalman.H_jacob, temp, 2, 2, 2);
	temp[0][0] = 1 - temp[0][0];
	temp[0][1] = -temp[0][1];
	temp[1][0] = -temp[1][0];
	temp[1][1] = 1 - temp[1][1];

	matrix_multiply(temp, kalman.ErrorCov, temp2, 2, 2, 2);

	kalman.ErrorCov[0][0] = temp2[0][0];
	kalman.ErrorCov[0][1] = temp2[0][1];
	kalman.ErrorCov[1][0] = temp2[1][0];
	kalman.ErrorCov[1][1] = temp2[1][1];

}
/*
 * @brief prediction step of kalman filter
 *
 * @param dt delta time
 * */
void PredictionStep(float *dt) {
	//calculation of jacobian of the f(x,u) according to previous time
	JacobianCalcF(dt);
	//converting angular velocity from body frame to world frame
	BodyToWorldFrame_Gyro();
	//current state estimation according to angular velocity
	StateEstimation(dt);
	//prediction of current error covariance
	ErrorCovPredict();
}

/*
 * @brief UpdateStep updates variables according to acceleration values
 *
 * */
void UpdateStep() {
	//kalman gain calculation
	KalmanGainCalc();
	//updating state estimate according to acceleration data
	StateUpdate();
	//updating error covariance according to acceleration data
	ErrorCovUpdate();
}

