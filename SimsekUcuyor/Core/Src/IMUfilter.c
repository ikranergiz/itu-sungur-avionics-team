/*
 * IMUfilter.c
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */
#include "IMUfilter.h"

extern Accel_t accel_mps2;
extern Gyro_t gyro_dps;
extern Kalman_t kalman_vars;

int counter;
float max[5],may[5],maz[5];
float mgx[5],mgy[5],mgz[5];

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

void MedianFilter(){
	max[counter % 5] = accel_mps2.accx;
	may[counter % 5] = accel_mps2.accy;
	maz[counter % 5] = accel_mps2.accz;

	mgx[counter % 5] = gyro_dps.gyrox;
	mgy[counter % 5] = gyro_dps.gyroy;
	mgz[counter % 5] = gyro_dps.gyroz;
	counter++;

	accel_mps2.accx = MedianOfArray(max);
	accel_mps2.accy = MedianOfArray(may);
	accel_mps2.accz = MedianOfArray(maz);

	gyro_dps.gyrox = MedianOfArray(mgx);
	gyro_dps.gyroy = MedianOfArray(mgy);
	gyro_dps.gyroz = MedianOfArray(mgz);
}


/*
 * @brief FilterInit initialization
 *
 * */
void FilterInit() {
	//gyro error
	kalman_vars.Q[0][0] = 0.01f;
	kalman_vars.Q[0][1] = 0;
	kalman_vars.Q[1][0] = 0;
	kalman_vars.Q[1][1] = 0.001f;

	//accel error
	kalman_vars.R[0][0] = 0.5f;
	kalman_vars.R[0][1] = 0;
	kalman_vars.R[1][0] = 0;
	kalman_vars.R[1][1] = 0.5f;

	kalman_vars.ErrorCov[0][0] = 1;
	kalman_vars.ErrorCov[0][1] = 0;
	kalman_vars.ErrorCov[1][0] = 0;
	kalman_vars.ErrorCov[1][1] = 1;

	kalman_vars.H_jacob[0][0] = 1;
	kalman_vars.H_jacob[0][1] = 0;
	kalman_vars.H_jacob[1][0] = 0;
	kalman_vars.H_jacob[1][1] = 1;

	kalman_vars.theta_rad = 0;
	kalman_vars.phi_rad = 0;
}

/*
 * @brief JacobianCalcF calculation of jacobian of the f(x,u) according to previous time
 *
 * @param dt delta time
 *
 * */
void JacobianCalcF(float *dt) {
	kalman_vars.F_jacob[0][0] = (*dt)
			* (gyro_dps.gyroy * cosf(kalman_vars.phi_rad)
					* tanf(kalman_vars.theta_rad)
					- gyro_dps.gyroz * sinf(kalman_vars.phi_rad)
							* tanf(kalman_vars.theta_rad)) + 1;

	kalman_vars.F_jacob[0][1] = (*dt)
			* (gyro_dps.gyroy * (1 / (cosf(kalman_vars.theta_rad)
									* cosf(kalman_vars.theta_rad)))
					* sinf(kalman_vars.phi_rad)
					+ gyro_dps.gyroz
							* (1
									/ (cosf(kalman_vars.theta_rad)
											* cosf(kalman_vars.theta_rad)))
							* cosf(kalman_vars.phi_rad));

	kalman_vars.F_jacob[1][0] = (*dt) * -1
			* (gyro_dps.gyroy * sinf(kalman_vars.phi_rad)
					+ gyro_dps.gyroz * cosf(kalman_vars.phi_rad));

	kalman_vars.F_jacob[1][1] = 1;

}
/*
 * @brief BodyToWorldFrame_Gyro converting gyro data to world frame from body frame
 *
 * */
void BodyToWorldFrame_Gyro() {
	kalman_vars.phi_dot = gyro_dps.gyrox
			+ sinf(kalman_vars.phi_rad) * tanf(kalman_vars.theta_rad)
					* gyro_dps.gyroy
			+ cosf(kalman_vars.phi_rad) * tanf(kalman_vars.theta_rad)
					* gyro_dps.gyroz;

	kalman_vars.theta_dot = cosf(kalman_vars.phi_rad) * gyro_dps.gyroy
			- sinf(kalman_vars.phi_rad) * gyro_dps.gyroz;
}

/*
 * @brief StateEstimation current state estimation according to angular velocity
 *
 * @param delta time
 * */
void StateEstimation(float *dt) {
	kalman_vars.phi_rad += kalman_vars.phi_dot * (*dt);
	kalman_vars.theta_rad += kalman_vars.theta_dot * (*dt);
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
	f_t[0][0] = kalman_vars.F_jacob[0][0];
	f_t[0][1] = kalman_vars.F_jacob[1][0];
	f_t[1][0] = kalman_vars.F_jacob[0][1];
	f_t[1][1] = kalman_vars.F_jacob[1][1];

	matrix_multiply((kalman_vars.F_jacob), kalman_vars.ErrorCov, temp, 2, 2, 2);
	matrix_multiply(temp, f_t, kalman_vars.ErrorCov, 2, 2, 2);

	kalman_vars.ErrorCov[0][0] += kalman_vars.Q[0][0];
	kalman_vars.ErrorCov[0][1] += kalman_vars.Q[0][1];
	kalman_vars.ErrorCov[1][0] += kalman_vars.Q[1][0];
	kalman_vars.ErrorCov[1][1] += kalman_vars.Q[1][1];
}

/*
 * @brief KalmanGainCalc calculation of kalman gain
 *
 * */
void KalmanGainCalc() {
	float temp[2][2], temp2[2][2];

	matrix_multiply(kalman_vars.H_jacob, kalman_vars.ErrorCov, temp, 2, 2, 2);
	float H_t[2][2];
	H_t[0][0] = kalman_vars.H_jacob[0][0];
	H_t[0][1] = kalman_vars.H_jacob[1][0];
	H_t[1][0] = kalman_vars.H_jacob[0][1];
	H_t[1][1] = kalman_vars.H_jacob[1][1];

	matrix_multiply(temp, H_t, temp2, 2, 2, 2);

	temp2[0][0] += kalman_vars.R[0][0];
	temp2[0][1] += kalman_vars.R[0][1];
	temp2[1][0] += kalman_vars.R[1][0];
	temp2[1][1] += kalman_vars.R[1][1];

	float inverseFactor = 1
			/ (temp2[0][0] * temp2[1][1] - temp2[0][1] * temp2[1][0]);

	if ((temp2[0][0] * temp2[1][1] - temp2[0][1] * temp2[1][0]) == 0) {
		inverseFactor = 0;
	}
	temp[0][0] = temp2[1][1] * inverseFactor;
	temp[0][1] = temp2[0][1] * inverseFactor * (-1);
	temp[1][0] = temp2[1][0] * inverseFactor * (-1);
	temp[1][1] = temp2[0][0] * inverseFactor;

	matrix_multiply(kalman_vars.ErrorCov, H_t, temp2, 2, 2, 2);
	matrix_multiply(temp2, temp, kalman_vars.KalmanGain, 2, 2, 2);
}

/*
 * @brief StateUpdate updates state estimation according to acceleration
 * */
void StateUpdate() {
	float temp[2], temp2[2];

	temp[0] = atan2f(accel_mps2.accz, accel_mps2.accy);
	temp[1] = atan2f(accel_mps2.accx,
			sqrtf(
					accel_mps2.accy * accel_mps2.accy
							+ accel_mps2.accz * accel_mps2.accz));

	temp[0] -= kalman_vars.phi_rad;
	temp[1] -= kalman_vars.theta_rad;

	matrix_multiply(kalman_vars.KalmanGain, temp, temp2, 2, 2, 1);

	kalman_vars.phi_rad += temp2[0];
	kalman_vars.theta_rad += temp2[1];

}

/*
 * @brief ErrorCovUpdate updates error covariance according to acceleration
 * */
void ErrorCovUpdate() {
	float temp[2][2], temp2[2][2];

	matrix_multiply(kalman_vars.KalmanGain, kalman_vars.H_jacob, temp, 2, 2, 2);
	temp[0][0] = 1 - temp[0][0];
	temp[0][1] = -temp[0][1];
	temp[1][0] = -temp[1][0];
	temp[1][1] = 1 - temp[1][1];

	matrix_multiply(temp, kalman_vars.ErrorCov, temp2, 2, 2, 2);

	kalman_vars.ErrorCov[0][0] = temp2[0][0];
	kalman_vars.ErrorCov[0][1] = temp2[0][1];
	kalman_vars.ErrorCov[1][0] = temp2[1][0];
	kalman_vars.ErrorCov[1][1] = temp2[1][1];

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


