/*
 * filter.c
 *
 *  Created on: Jul 16, 2025
 *      Author: AYŞENUR
 */
#include "filter.h"

extern Accel_t accel_m2ps;
extern Gyro_t gyro_rad;
extern Kalman_t kalman_vars;
/*
 * @brief FilterInit initialization
 *
 * */
void FilterInit(){
	kalman_vars.Q[0][0] = 0.001f;
	kalman_vars.Q[0][1] = 0;
	kalman_vars.Q[1][0] = 0;
	kalman_vars.Q[1][1] = 0.001f;

	kalman_vars.R[0][0] = 0.4f;
	kalman_vars.R[0][1] = 0;
	kalman_vars.R[1][0] = 0;
	kalman_vars.R[1][1] = 0.4f;

	kalman_vars.ErrorCov[0][0] = 1;
	kalman_vars.ErrorCov[0][1] = 0;
	kalman_vars.ErrorCov[1][0] = 0;
	kalman_vars.ErrorCov[1][1] = 1;

	kalman_vars.H_jacob[0][0] = 1;
	kalman_vars.H_jacob[0][1] = 0;
	kalman_vars.H_jacob[1][0] = 0;
	kalman_vars.H_jacob[1][1] = 1;

	kalman_vars.theta_rad = 0;
	kalman_vars.phi_rad = M_PI_2;
}

/*
 * @brief JacobianCalcF calculation of jacobian of the f(x,u) according to previous time
 *
 * @param dt delta time
 *
 * */
void JacobianCalcF(float *dt){
	kalman_vars.F_jacob[0][0] = (*dt) * ( gyro_rad.y * cosf(kalman_vars.phi_rad) * tanf(kalman_vars.theta_rad)
			- gyro_rad.z * sinf(kalman_vars.phi_rad) * tanf(kalman_vars.theta_rad)) + 1;

	kalman_vars.F_jacob[0][1] = (*dt) * (gyro_rad.y * (1 / (cosf(kalman_vars.theta_rad) * cosf(kalman_vars.theta_rad))) * sinf(kalman_vars.phi_rad)
			 + gyro_rad.z * (1 / (cosf(kalman_vars.theta_rad) * cosf(kalman_vars.theta_rad))) * cosf(kalman_vars.phi_rad));

	kalman_vars.F_jacob[1][0] = (*dt) * -1 * (gyro_rad.y * sinf(kalman_vars.phi_rad) + gyro_rad.z * cosf(kalman_vars.phi_rad));

	kalman_vars.F_jacob[1][1] = 1;

}
/*
 * @brief BodyToWorldFrame_Gyro converting gyro data to world frame from body frame
 *
 * */
void BodyToWorldFrame_Gyro(){
	kalman_vars.phi_dot = gyro_rad.x +
			sinf(kalman_vars.phi_rad) * tanf(kalman_vars.theta_rad) * gyro_rad.y +
			cosf(kalman_vars.phi_rad) * tanf(kalman_vars.theta_rad) * gyro_rad.z;

	kalman_vars.theta_dot = cosf(kalman_vars.phi_rad) * gyro_rad.y
			- sinf(kalman_vars.phi_rad) * gyro_rad.z;
}

/*
 * @brief StateEstimation current state estimation according to angular velocity
 *
 * @param delta time
 * */
void StateEstimation(float *dt){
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

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < p; j++) {
            C[i*p + j] = 0;
            for(int k = 0; k < n; k++) {
                C[i*p + j] += A[i*n + k] * B[k*p + j];
            }
        }
    }
}


/*
 * @brief ErrorCovPredict prediction  of error covariance matrix
 * */
void ErrorCovPredict(){

	float temp[2][2],f_t[2][2];
	f_t[0][0] = kalman_vars.F_jacob[0][0];
	f_t[0][1] = kalman_vars.F_jacob[1][0];
	f_t[1][0] = kalman_vars.F_jacob[0][1];
	f_t[1][1] = kalman_vars.F_jacob[1][1];

	matrix_multiply((kalman_vars.F_jacob), kalman_vars.ErrorCov, temp, 2, 2, 2);
	matrix_multiply(temp,f_t , kalman_vars.ErrorCov, 2, 2, 2);

	kalman_vars.ErrorCov[0][0] += kalman_vars.Q[0][0];
	kalman_vars.ErrorCov[0][1] += kalman_vars.Q[0][1];
	kalman_vars.ErrorCov[1][0] += kalman_vars.Q[1][0];
	kalman_vars.ErrorCov[1][1] += kalman_vars.Q[1][1];
}

/*
 * @brief KalmanGainCalc calculation of kalman gain
 *
 * */
void KalmanGainCalc(){
	float temp[2][2],temp2[2][2];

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

	float inverseFactor = 1 / (temp2[0][0] * temp2[1][1] - temp2[0][1] * temp2[1][0]);

	if((temp2[0][0] * temp2[1][1] - temp2[0][1] * temp2[1][0]) == 0){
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
void StateUpdate(){
	float temp[2],temp2[2];

	temp[0] = atan2f(accel_m2ps.accelz,accel_m2ps.accely);
	temp[1] = atan2f(accel_m2ps.accelx,sqrtf(accel_m2ps.accely * accel_m2ps.accely + accel_m2ps.accelz * accel_m2ps.accelz));

	temp[0] -= kalman_vars.phi_rad;
	temp[1] -= kalman_vars.theta_rad;


	matrix_multiply(kalman_vars.KalmanGain, temp, temp2, 2, 2, 1);

	kalman_vars.phi_rad += temp2[0];
	kalman_vars.theta_rad += temp2[1];

}

/*
 * @brief ErrorCovUpdate updates error covariance according to acceleration
 * */
void ErrorCovUpdate(){
	float temp[2][2],temp2[2][2];
	kalman_vars.KalmanGain[0][0] = 1;
	kalman_vars.KalmanGain[0][1] = 2;
	kalman_vars.KalmanGain[1][0] = 3;
	kalman_vars.KalmanGain[1][1] = 4;

	kalman_vars.H_jacob[0][0] = 5;
	kalman_vars.H_jacob[0][1] = 6;
	kalman_vars.H_jacob[1][0] = 7;
	kalman_vars.H_jacob[1][1] = 8;

	kalman_vars.ErrorCov[0][0] = 1;
	kalman_vars.ErrorCov[0][1] = 2;
	kalman_vars.ErrorCov[1][0] = 3;
	kalman_vars.ErrorCov[1][1] = 4;

	matrix_multiply(kalman_vars.KalmanGain, kalman_vars.H_jacob, temp, 2, 2, 2);
	temp[0][0] = 1- temp[0][0];
	temp[0][1] = -temp[0][1];
	temp[1][0] = 1- temp[1][0];
	temp[1][1] = -temp[1][1];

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
void PredictionStep(float *dt){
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
void UpdateStep(){
	//kalman gain calculation
	KalmanGainCalc();
	//updating state estimate according to acceleration data
	StateUpdate();
	//updating error covariance according to acceleration data
	ErrorCovUpdate();
}



