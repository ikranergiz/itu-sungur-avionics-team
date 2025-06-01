/*
 * xxxx.c
 *
 *  Created on: Mar 9, 2025
 *      Author: AYŞENUR
 */
#include <MPU6050.h>  // dosya isimleri ingilizce ve anlamlı ifadeler olmalıdır Kural 1:s
#include "main.h"
#include "MPU6050.h"

HAL_StatusTypeDef sts;
extern I2C_HandleTypeDef hi2c1;

void MPU6050_Init()
{
	uint8_t check = 0, data = 0;

	// MPU6050'yi kontrol et
	sts = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, WHO_AM_I, 1, &check, 1, 100);
	if (check == 0x68) {
		data = 0;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, PWR_MGMT_1, 1, &data, 1, 100);  // Sleep mode kapat

		//enable low-pass filter
		//data = 0x02;
		//sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, CFG_REG, 1, &data, 1, 100);

		//gyroscope configuration
		data = 0x08;
		sts = HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, GYRO_CONFIG, 1, &data, 1, 100);

		//accelerometer configuration
		data = 0x10;
		//sts = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, ACCEL_CONFIG, 1, &data, 1, 100);

	}
}

void MPU6050_Read_Accel(int16_t *accel)
{
    uint8_t Rec_Data[6] = { };
    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, ACCEL_XOUT, 1, &Rec_Data, 6, 1000);

    *accel = ((Rec_Data[0] << 8) | Rec_Data[1]);
    accel++;
    *accel = ((Rec_Data[2] << 8) | Rec_Data[3]);
    accel++;
    *accel = ((Rec_Data[4] << 8) | Rec_Data[5]);
}

void MPU6050_Read_Gyro(int16_t *gyro)
{
	uint8_t RecData[6] = { };
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, GYRO_XOUT, 1, &RecData, 6, 100);

	*(gyro++) = (RecData[0] << 8) | RecData[1];
	*(gyro++) = (RecData[2] << 8) | RecData[3];
	*gyro = (RecData[4] << 8) | RecData[5];
}

void MPU6050_Kalman_1D(float *KalmanState, float *KalmanUncertainty, float KalmanInput,float KalmanMeasurement,double T)
{
	//prediction
	*KalmanState += T* KalmanInput;
	*KalmanUncertainty += 0.01;//hiperparametrelerin optimizasyonu
	//github ile stack

	//kalman gain
	float KalmanGain = *KalmanUncertainty /(1**KalmanUncertainty + 0.03*0.03);

	// Update
    *KalmanState = *KalmanState + KalmanGain * (KalmanMeasurement - *KalmanState);
    *KalmanUncertainty = (1 - KalmanGain) * *KalmanUncertainty;
}




void EKF_Init(EKF *ekf, double Pin, double Q[2], double R[3]) {

	/* Reset state estimates */
	ekf->phi_r 		= 0.0f;
	ekf->theta_r 	= 0.0f;

	/* Initialise state covariance matrix */
	ekf->P[0][0] = Pin; ekf->P[0][1] = 0.0f;
	ekf->P[1][0] = 0.0f; ekf->P[1][1] = Pin;

	/* Set process and measurement noise */
	ekf->Q[0] = Q[0];
	ekf->Q[1] = Q[1];

	ekf->R[0] = R[0];
	ekf->R[1] = R[1];
	ekf->R[2] = R[2];

}

void EKF_Predict(EKF *ekf, double p_rps, double q_rps, double r_rps, float sampleTime_s) {

	/* Pre-compute trigonometric quantities */
		double sp = sinf(ekf->phi_r);
		double cp = cosf(ekf->phi_r);
		double tt = tanf(ekf->theta_r);

		/* Compute state transition function dx/dt = f(x,u) */
		double dphidt	= p_rps + tt * (q_rps * sp + r_rps * cp);
		double dthetadt	= 				q_rps * cp - r_rps * sp;

		/* Update state estimates (x(n+1) = x(n) + T * dx/dt) */
		ekf->phi_r 		+= sampleTime_s * dphidt;
		ekf->theta_r	+= sampleTime_s * dthetadt;

		/* Re-compute trigonometric quantities */
		sp 			= sinf(ekf->phi_r);
		cp 			= cosf(ekf->phi_r);
		tt 			= tanf(ekf->theta_r);
		double ctInv = 1.0f / cosf(ekf->theta_r);

		/* Compute Jacobian of state transition function A(x,u) = df(x,u)/dx */
		double A[2][2] =
		{ 	{ tt * (q_rps * cp - r_rps * sp), (q_rps * sp + r_rps * cp) * ctInv * ctInv },
			{ -(q_rps * sp + r_rps * cp), 	  0.0f } };

		/* Update state covariance matrix P(n+1) = P(n) + T * (A * P(n) + P(n) * A' + Q) (note that A[1][1] = 0!) */
		double Pnew[2][2] =//                                                                                                ay                    + bt                      +    xb
		{	{A[0][0] * ekf->P[0][0] + A[0][1] * ekf->P[1][0] + ekf->P[0][0] * A[0][0] + ekf->P[0][1] * A[1][0] + ekf->Q[0] ,       A[0][0] * ekf->P[0][1] + A[0][1] * ekf->P[1][1] + ekf->P[0][0] * A[0][1]},
			{A[1][0] * ekf->P[0][0] + 						   ekf->P[1][0] * A[0][0] + ekf->P[1][1] * A[1][0], 			A[1][0] * ekf->P[0][1] + ekf->P[1][0] * A[0][1] + ekf->Q[1]} };
//           cx                                                     za                     tc
		ekf->P[0][0] += sampleTime_s * Pnew[0][0]; ekf->P[0][1] += sampleTime_s * Pnew[0][1];
		ekf->P[1][0] += sampleTime_s * Pnew[1][0]; ekf->P[1][1] += sampleTime_s * Pnew[1][1];

}

void EKF_Update(EKF *ekf, double ax_mps2, double ay_mps2, double az_mps2) {

	/* Normalise accelerometer readings */
		double accNormFactor = 1.0f / sqrtf(ax_mps2 * ax_mps2 + ay_mps2 * ay_mps2 + az_mps2 * az_mps2);

		double ax_norm 		= ax_mps2 * accNormFactor;
		double ay_norm 		= ay_mps2 * accNormFactor;
		double az_norm 		= az_mps2 * accNormFactor;

		/* Compute Jacobian of output function C(x,u) = dh(x,u)/dx */
		double sp = sinf(ekf->phi_r);
		double cp = cosf(ekf->phi_r);
		double st = sinf(ekf->theta_r);
		double ct = cosf(ekf->theta_r);


		double C[3][2] = {	{0.0f, 		ct},
							{-cp * ct, 	sp * st},
							{sp * ct, 	cp * st} };

		/* Compute Kalman gain K = P * C' * (R + C * P * C ')^-1 in steps (note that C[0][0] = 0!) */

		/* P * C'*/
		double PCt[2][3] = { {ekf->P[0][1] * C[0][1], ekf->P[0][0] * C[1][0] + ekf->P[0][1] * C[1][1], ekf->P[0][0] * C[2][0] + ekf->P[0][1] * C[2][1]},
							{ekf->P[1][1] * C[0][1], ekf->P[1][0] * C[1][0] + ekf->P[1][1] * C[1][1], ekf->P[1][0] * C[2][0] + ekf->P[1][1] * C[2][1]} };

		/* R + C * P * C' */
		double RCPCt[3][3] = { 	{C[0][1] * PCt[1][0] + ekf->R[0],			C[0][1] * PCt[1][1], 									C[0][1] * PCt[1][2]},
								{C[1][0] * PCt[0][0] + C[1][1] * PCt[1][0],	C[1][0] * PCt[0][1] + C[1][1] * PCt[1][1] + ekf->R[1],	C[1][0] * PCt[0][2] + C[1][1] * PCt[1][2]},
								{C[2][0] * PCt[0][0] + C[2][1] * PCt[1][0],	C[2][0] * PCt[0][1] + C[2][1] * PCt[1][1],				C[2][0] * PCt[0][2] + C[2][1] * PCt[1][2] + ekf->R[2]} };

		/* inv(R + C * P * C') */
		double detMatInv = 1.0f / (RCPCt[0][0] * (RCPCt[2][2] * RCPCt[1][1] - RCPCt[2][1] * RCPCt[1][2])
						- RCPCt[1][0] * (RCPCt[2][2] * RCPCt[0][1] - RCPCt[2][1] * RCPCt[0][2])
						+ RCPCt[2][0] * (RCPCt[1][2] * RCPCt[0][1] - RCPCt[1][1] * RCPCt[0][2]));

		double matInv[3][3] = { 	{	RCPCt[2][2] * RCPCt[1][1] - RCPCt[2][1] * RCPCt[1][2], -(	RCPCt[2][2] * RCPCt[0][1] - RCPCt[2][1] * RCPCt[0][2]), 	RCPCt[1][2] * RCPCt[0][1] - RCPCt[1][1] * RCPCt[0][2] },
								{-(	RCPCt[2][2] * RCPCt[1][0] - RCPCt[2][0] * RCPCt[1][2]), 	RCPCt[2][2] * RCPCt[0][0] - RCPCt[2][0] * RCPCt[0][2], -(	RCPCt[1][2] * RCPCt[0][0] - RCPCt[1][0] * RCPCt[0][2]) },
								{	RCPCt[2][1] * RCPCt[1][0] - RCPCt[2][0] * RCPCt[1][1], -(	RCPCt[2][1] * RCPCt[0][0] - RCPCt[2][0] * RCPCt[0][1]), 	RCPCt[1][1] * RCPCt[0][0] - RCPCt[1][0] * RCPCt[0][1]} };

		for (unsigned int i = 0; i < 3; i++) {

			for (unsigned int j = 0; j < 3; j++) {

				matInv[i][j] *= detMatInv;

			}

		}

		/* C' * inv(R + C * P * C') */
		double CtmatInv[2][3] = { 	{						  C[1][0] * matInv[1][0] + C[2][0] * matInv[2][0], 							C[1][0] * matInv[1][1] + C[2][0] * matInv[2][1], 						  C[1][0] * matInv[1][2] + C[2][0] * matInv[2][2]},
									{C[0][1] * matInv[0][0] + C[1][1] * matInv[1][0] + C[2][1] * matInv[2][0], C[0][1] * matInv[0][1] + C[1][1] * matInv[1][1] + C[2][1] * matInv[2][1], C[0][1] * matInv[0][2] + C[1][1] * matInv[1][2] + C[2][1] * matInv[2][2]} };

		/* K = P * C' * inv(R + C * P * C') */
		double K[2][3] = { 	{ekf->P[0][0] * CtmatInv[0][0] + ekf->P[0][1] * CtmatInv[1][0], ekf->P[0][0] * CtmatInv[0][1] + ekf->P[0][1] * CtmatInv[1][1], ekf->P[0][0] * CtmatInv[0][2] + ekf->P[0][1] * CtmatInv[1][2]},
							{ekf->P[1][0] * CtmatInv[0][0] + ekf->P[1][1] * CtmatInv[1][0], ekf->P[1][0] * CtmatInv[0][1] + ekf->P[1][1] * CtmatInv[1][1], ekf->P[1][0] * CtmatInv[0][2] + ekf->P[1][1] * CtmatInv[1][2]} };

		/* Update state covariance matrix P(n+1) = (I - K * C) * P(n) */
		double IminKC[2][2] = { 	{1.0f - (K[0][1] * C[1][0] + K[1][0] * C[2][0]), -(K[0][1] * C[1][1] + K[1][0] * C[2][1])},
								{-(K[1][1] * C[1][0] + K[1][2] * C[2][0]), 1.0f - (K[1][1] * C[1][1] + K[1][2] * C[2][1])} };

		double Pnew[2][2] = { 	{IminKC[0][0] * ekf->P[0][0] + IminKC[0][1] * ekf->P[1][0], IminKC[0][0] * ekf->P[0][1] + IminKC[0][1] * ekf->P[1][1]},
								{IminKC[1][0] * ekf->P[0][0] + IminKC[1][1] * ekf->P[1][0], IminKC[1][0] * ekf->P[0][1] + IminKC[1][1] * ekf->P[1][1]} };

		ekf->P[0][0] = Pnew[0][0]; ekf->P[0][1] = Pnew[0][1];
		ekf->P[1][0] = Pnew[1][0]; ekf->P[1][1] = Pnew[1][1];

		/* Compute output function h(x,u) */
		double h[3] = {	 sinf(ekf->theta_r),
						-cosf(ekf->theta_r) * sinf(ekf->phi_r),
						-cosf(ekf->theta_r) * cosf(ekf->phi_r) };

		/* Update state estimate x(n+1) = x(n) + K * (y - h) */
		ekf->phi_r 		= K[0][0] * (ax_norm - h[0]) + K[0][1] * (ay_norm - h[1]) + K[0][2] * (az_norm - h[2]);
		ekf->theta_r 	= K[1][0] * (ax_norm - h[0]) + K[1][1] * (ay_norm - h[1]) + K[1][2] * (az_norm - h[2]);



	}

void GPT_EKF_Init(EKF_t* ekf, float dt, float q_phi, float q_theta, float r)
{
	ekf->x[0] = 0.0f;  // phi
	ekf->x[1] = 0.0f;  // theta
	ekf->P[0][0] = 1.0f; ekf->P[0][1] = 0.0f;
	ekf->P[1][0] = 0.0f; ekf->P[1][1] = 1.0f;
	ekf->Q[0][0] = q_phi; ekf->Q[0][1] = 0.0f;
	ekf->Q[1][0] = 0.0f; ekf->Q[1][1] = q_theta;
	ekf->R = r;
	ekf->dt = dt;
}

void GPT_EKF_Predict(EKF_t* ekf, float gx, float gy)
{
	// Durum tahmini
	ekf->x[0] += gx * ekf->dt;
	ekf->x[1] += gy * ekf->dt;

	// P = F * P * Fᵗ + Q
	// Burada F = I, çünkü model basit: x = x + gyro * dt
	ekf->P[0][0] += ekf->Q[0][0];
	ekf->P[1][1] += ekf->Q[1][1];
}

void GPT_EKF_Update(EKF_t* ekf, float az)
{
	float phi = ekf->x[0];
	float theta = ekf->x[1];

	// Ölçüm fonksiyonu h(x) = -cos(theta) * cos(phi)
	float h = -cosf(theta) * cosf(phi);

	// Jacobian: H = [∂h/∂phi, ∂h/∂theta]
	float H[2] = { cosf(theta) * sinf(phi), sinf(theta) * cosf(phi) }; // 1x2

	// Ölçüm hatası
	float y = az - h;

	// S = H * P * Hᵗ + R (skalar)
	float S = 0.0f;
	for (int i = 0; i < 2; i++)
		for (int j = 0; j < 2; j++)
			S += H[i] * ekf->P[i][j] * H[j];
	S += ekf->R;

	// Kalman kazancı: K = P * Hᵗ / S
	float K[2];
	for (int i = 0; i < 2; i++) {
		K[i] = 0.0f;
		for (int j = 0; j < 2; j++) {
			K[i] += ekf->P[i][j] * H[j];
		}
		K[i] /= S;
	}

	// Durum düzeltme
	for (int i = 0; i < 2; i++)
		ekf->x[i] += K[i] * y;

	// P = (I - K*H) * P
	float KH[2][2];
	for (int i = 0; i < 2; i++)
		for (int j = 0; j < 2; j++)
			KH[i][j] = K[i] * H[j];

	float I_KH[2][2] = {
		{1.0f - KH[0][0],    -KH[0][1]},
		{   -KH[1][0],   1.0f - KH[1][1]}
	};

	float newP[2][2];
	for (int i = 0; i < 2; i++)
		for (int j = 0; j < 2; j++) {
			newP[i][j] = 0.0f;
			for (int k = 0; k < 2; k++)
				newP[i][j] += I_KH[i][k] * ekf->P[k][j];
		}

	memcpy(ekf->P, newP, sizeof(newP));
}










