/*
 * mpu6050.c
 *
 *  Created on: Apr 3, 2025
 *      Author: ikranergiz
 */

#include "mpu6050.h"
#include "main.h"
#include <stdio.h>
#include <math.h>

// extern - defined in another file.

extern I2C_HandleTypeDef hi2c1;
AccelData AccelOffset;
GyroData GyroOffset;

static void CheckStatus(HAL_StatusTypeDef status, const char *msg) {
	if (status == HAL_OK) {
		printf("%s: HAL_OK\n", msg);
	} else {
		printf("%s: HAL_ERROR\n", msg);

	}
}

uint8_t ReadDeviceId() {
	HAL_StatusTypeDef status;
	uint8_t id = 0;

	status = HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, WHO_AM_I, 1, &id, 1,
			1000);
	CheckStatus(status, "ReadDeviceId");
	return id;
}

void MPU6050Init(void) {
	HAL_StatusTypeDef status;
	uint8_t buffer = 0;
	uint8_t id = 0;

	status = HAL_I2C_IsDeviceReady(&hi2c1, MPU6050_DEV_ADDR, 1, 1000);
	CheckStatus(status, "IsDeviceReady");

	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, PWR_MNGMT_1, 1,
			&buffer, 1, 1000);
	CheckStatus(status, "PWR_MNGMT_1");

	id = ReadDeviceId();

	if (id == MPU6050_WHO_AM_I_EXPECTED) {
		printf("WHO_AM_I = 0x%02X\n", id);
	} else {
		printf("WHO_AM_I failed \n");
	}

	buffer = (0x1); 			// activate DLPF 	1 kHz 	band width 184-188 Hz
	//buffer = 0x0; 			// deactivate DLPF 	8 kHz 	band width 260-266 Hz

	HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, CONFIG, 1, &buffer, 1, 1000);
	CheckStatus(status, "CONFIG");

	// Sample Rate = Gyroscope Output Rate / (1 + SMPLRT_DIV)
	/* Gyroscope Output Rate = 8kHz when the DLPF is disabled (DLPF_CFG = 0) */
	buffer = 0x0;
	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, SMPRT_DIV, 1, &buffer,
			1, 1000);
	//CheckStatus(status, "SMPRT_DIV");
	/* (DLPF_CFG = 0) Gyroscope Output Rate = 8kHz accel 260 Hz, gyro 266 Hz
	 * (DLPF_CFG = 1) Gyroscope Output Rate = 1kHz accel 184 Hz, gyro 188 Hz */

	// Set the sensitivity ±16g and ± 2000 °/s
	buffer = (0x1 << 3) | (0x1 << 4);

	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, ACCEL_CONFIG, 1,
			&buffer, 1, 1000);
	CheckStatus(status, "ACCEL_CONFIG");

	status = HAL_I2C_Mem_Write(&hi2c1, MPU6050_DEV_ADDR, GYRO_CONFIG, 1,
			&buffer, 1, 1000);
	CheckStatus(status, "GYRO_CONFIG");

	printf("MPU6050 Initialized Successfully\n");

}

void CalibrateGyro(void) {
	int samples = 2000;

	GyroData GyroData;

	GyroOffset.Gx = 0.0f;
	GyroOffset.Gy = 0.0f;
	GyroOffset.Gz = 0.0f;

	for (int i = 0; i < samples; i++) {

		ReadGyroData(&GyroData);

		GyroOffset.Gx += GyroData.Gx;
		GyroOffset.Gy += GyroData.Gy;
		GyroOffset.Gz += GyroData.Gz;

		HAL_Delay(1);
	}

	GyroOffset.Gx /= samples;
	GyroOffset.Gy /= samples;
	GyroOffset.Gz /= samples;

	printf("Gyro Offsets - Gx: %.2f, Gy: %.2f, Gz: %.2f\n", GyroOffset.Gx,
			GyroOffset.Gy, GyroOffset.Gz);
}

void CalibrateAccel(void) {
	int samples = 2000;

	AccelData AccelData;

	AccelOffset.Ax = 0.0f;
	AccelOffset.Ay = 0.0f;
	AccelOffset.Az = 0.0f;

	for (int i = 0; i < samples; i++) {

		ReadAccelData(&AccelData);

		AccelOffset.Ax += AccelData.Ax;
		AccelOffset.Ay += AccelData.Ay;
		AccelOffset.Az += (AccelData.Az - 1.0f);

		HAL_Delay(1);
	}

	AccelOffset.Ax /= samples;
	AccelOffset.Ay /= samples;
	AccelOffset.Az /= samples;

	printf("Accel Offsets - Ax: %.2f, Ay: %.2f, Az: %.2f\n", AccelOffset.Ax,
			AccelOffset.Ay, AccelOffset.Az);
}

void MPU6050SelfTest(void) {

	CalibrateGyro();
	CalibrateAccel();

	uint8_t selfTestData[6];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, ACCEL_XOUT_H, 1, selfTestData, 6,
	HAL_MAX_DELAY);

	int16_t Accel_X_RAW = (int16_t) (selfTestData[0] << 8 | selfTestData[1]);
	int16_t Accel_Y_RAW = (int16_t) (selfTestData[2] << 8 | selfTestData[3]);
	int16_t Accel_Z_RAW = (int16_t) (selfTestData[4] << 8 | selfTestData[5]);

	float Ax = (float) Accel_X_RAW / LSB_ACCEL;
	float Ay = (float) Accel_Y_RAW / LSB_ACCEL;
	float Az = (float) Accel_Z_RAW / LSB_ACCEL; //g

	Ax -= Ax_offset;
	Ay -= Ay_offset;
	Az -= Az_offset;

	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, GYRO_XOUT_H, 1, selfTestData, 6,
			1000);

	int16_t Gyro_X_RAW = (int16_t) (selfTestData[0] << 8 | selfTestData[1]);
	int16_t Gyro_Y_RAW = (int16_t) (selfTestData[2] << 8 | selfTestData[3]);
	int16_t Gyro_Z_RAW = (int16_t) (selfTestData[4] << 8 | selfTestData[5]);

	float Gx = (float) Gyro_X_RAW / LSB_GYRO;
	float Gy = (float) Gyro_Y_RAW / LSB_GYRO;
	float Gz = (float) Gyro_Z_RAW / LSB_GYRO;

	Gx -= Gx_offset;
	Gy -= Gy_offset;
	Gz -= Gz_offset;

	printf("Accelerometer\n");
	printf("X: %d, Y: %d, Z: %d\n", Accel_X_RAW, Accel_Y_RAW, Accel_Z_RAW);
	printf("X: %.3f g, Y: %.3f g, Z: %.3f g\n", Ax, Ay, Az);

	printf("Gyroscope\n");
	printf("X: %d, Y: %d, Z: %d\n", Gyro_X_RAW, Gyro_Y_RAW, Gyro_Z_RAW);
	printf("X: %.3f d/s, Y: %.3f d/s, Z: %.3f d/s\n", Gx, Gy, Gz);

	/*float phiHat_acc_rad = atanf(Ay / Az);
	 float thetaHat_acc_rad = asinf(Ax / G_MPS2); //atan2f(-1 * Ax_mps2, sqrtf(Ay_mps2 * Ay_mps2 + Az_mps2 * Az_mps2));

	 float phiHat_acc_deg = phiHat_acc_rad * RAD_TO_DEG;
	 float thetaHat_acc_deg = thetaHat_acc_rad * RAD_TO_DEG;

	 printf("Phi: %.2f\ttheta: %.2f\n", phiHat_acc_deg, thetaHat_acc_deg);

	 float phiHat_rad = 0.0f;
	 float thetaHat_rad = 0.0f;

	 float phiDot_gyro_rad = Gx
	 + Gy * sinf(phiHat_rad) * tanf(thetaHat_rad)
	 + Gz * cosf(phiHat_rad) * tanf(thetaHat_rad);

	 float thetaDot_gyro_rad = Gy * cosf(phiHat_rad)
	 + Gz* -1.0f * sinf(phiHat_rad);

	 float phiHat_gyro_rad = phiHat_rad + phiDot_gyro_rad * DELTA_T;
	 float thetaHat_gyro_rad = thetaHat_rad + thetaDot_gyro_rad * DELTA_T;

	 float phiHat_deg = phiHat_rad * RAD_TO_DEG;
	 float thetaHat_deg = thetaHat_rad * RAD_TO_DEG;

	 printf("Phi: %.2f\ttheta: %.2f\n", phiHat_deg, thetaHat_deg);*/

}

void ReadAccelData(AccelData *AccelData) {

	uint8_t buffer[6];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, ACCEL_XOUT_H, 1, buffer, 6,
			1000);

	int16_t Accel_X_RAW = (int16_t) (buffer[0] << 8 | buffer[1]);
	int16_t Accel_Y_RAW = (int16_t) (buffer[2] << 8 | buffer[3]);
	int16_t Accel_Z_RAW = (int16_t) (buffer[4] << 8 | buffer[5]);

	AccelData->Ax = (float) Accel_X_RAW / LSB_ACCEL;
	AccelData->Ay = (float) Accel_Y_RAW / LSB_ACCEL;
	AccelData->Az = (float) Accel_Z_RAW / LSB_ACCEL;
}

void ReadGyroData(GyroData *GyroData) {

	uint8_t buffer[6];

	HAL_I2C_Mem_Read(&hi2c1, MPU6050_DEV_ADDR, GYRO_XOUT_H, 1, buffer, 6, 1000);

	int16_t Gyro_X_RAW = (int16_t) (buffer[0] << 8 | buffer[1]);
	int16_t Gyro_Y_RAW = (int16_t) (buffer[2] << 8 | buffer[3]);
	int16_t Gyro_Z_RAW = (int16_t) (buffer[4] << 8 | buffer[5]);

	GyroData->Gx = (float) Gyro_X_RAW / LSB_GYRO;
	GyroData->Gy = (float) Gyro_Y_RAW / LSB_GYRO;
	GyroData->Gz = (float) Gyro_Z_RAW / LSB_GYRO;

}

void GetIMUData(AccelData *AccelData, GyroData *GyroData) {
	AccelData->Ax -= AccelOffset.Ax;
	AccelData->Ay -= AccelOffset.Ay;
	AccelData->Az -= AccelOffset.Az;

	GyroData->Gx -= GyroOffset.Gx;
	GyroData->Gy -= GyroOffset.Gy;
	GyroData->Gz -= GyroOffset.Gz;
}

void GetAccelAngles(AccelData *AccelData, float *PhiHatAccRad,
		float *ThetaHatAccRad) {
	*PhiHatAccRad = atan2f(AccelData->Ay, AccelData->Az); // ROLL (ϕ)
	*ThetaHatAccRad = atan2f(-AccelData->Ax,
			sqrtf(
					AccelData->Ay * AccelData->Ay
							+ AccelData->Az * AccelData->Az)); // PITCH (θ)
}

void RadToDeg(float *RadAngle, float *DegAngle) {
	*DegAngle = *RadAngle * RAD_TO_DEG;
}

void GetGyroAngles(GyroData *GyroData, float *PhiHatRad, float *ThetaHatRad,
		float *PhiDotRad, float *ThetaDotRad) {
	*PhiDotRad = GyroData->Gx
			+ tanf(*ThetaHatRad)
					* (GyroData->Gy * sinf(*PhiHatRad)
							+ GyroData->Gz * cosf(*PhiHatRad));

	*ThetaDotRad = GyroData->Gy * cosf(*PhiHatRad)
			- GyroData->Gz * sinf(*PhiHatRad);
}

void ComplementaryFilter(float *PhiHatRad, float *ThetaHatRad,
		float *PhiHatAccRad, float *ThetaHatAccRad, float *PhiDotRad,
		float *ThetaDotRad) {

	*PhiHatRad =
	ALPHA * (*PhiHatAccRad)
			+ (1.0f - ALPHA) * (*PhiHatRad + *PhiDotRad * (SAMPLE_TIME_MS_USB / 1000.0f));

	*ThetaHatRad = ALPHA * (*ThetaHatAccRad)
			+ (1.0f - ALPHA)
					* (*ThetaHatRad + *ThetaDotRad * (SAMPLE_TIME_MS_USB / 1000.0f));

}

