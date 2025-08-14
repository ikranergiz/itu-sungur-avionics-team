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

extern I2C_HandleTypeDef hi2c2;
AccelData accelOffset;
GyroData gyroOffset;

static int error_status(HAL_StatusTypeDef status, const char *msg) {

	if (status == HAL_BUSY) {
		printf("%s: HAL_BUSY\n", msg);
		return -1;
	}
	if (status == HAL_ERROR) {
		printf("%s: HAL_ERROR\n", msg);
		return -1;
	}
	if (status == HAL_TIMEOUT) {
		printf("%s: HAL_TIMEOUT\n", msg);
		return -1;
	}

	printf("%s: Unknown HAL status code: %d\n", msg, status);
	return -1;
}

int readDeviceId(uint8_t *id) {
	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Read(&hi2c2, MPU6050_DEV_ADDR, WHO_AM_I, 1, id, 1,
			1000);
	if (error_status(status, "ReadDeviceId") != 0) {
		return -1;
	}

	return 0;
}

int mpu6050_init(void) {
	HAL_StatusTypeDef status;
	uint8_t buffer = 0;
	uint8_t id = 0;

	status = HAL_I2C_IsDeviceReady(&hi2c2, MPU6050_DEV_ADDR, 1, 1000);
	if (status != HAL_OK) {
		return error_status(status, "IsDeviceReady");
	}

	status = HAL_I2C_Mem_Write(&hi2c2, MPU6050_DEV_ADDR, PWR_MNGMT_1, 1,
			&buffer, 1, 1000);
	if (status != HAL_OK) {
		return error_status(status, "PWR_MNGMT_1");
	}

	if (readDeviceId(&id) == 0) {
		printf("MPU6050 ID: 0x%02X\n", id);
	}

	buffer = (0x1); 		// activate DLPF 	1 kHz 	band width 184-188 Hz
	//buffer = 0x0; 			// deactivate DLPF 	8 kHz 	band width 260-266 Hz

	status = HAL_I2C_Mem_Write(&hi2c2, MPU6050_DEV_ADDR, CONFIG, 1, &buffer, 1,
			1000);
	if (status != HAL_OK) {
		return error_status(status, "activate DLPF CONFIG");
	}

	// Sample Rate = Gyroscope Output Rate / (1 + SMPLRT_DIV)
	/* Gyroscope Output Rate = 8kHz when the DLPF is disabled (DLPF_CFG = 0) */
	buffer = 0x0;
	status = HAL_I2C_Mem_Write(&hi2c2, MPU6050_DEV_ADDR, SMPRT_DIV, 1, &buffer,
			1, 1000);

	if (status != HAL_OK) {
		return error_status(status, "SMPRT_DIV");
	}

	/* (DLPF_CFG = 0) Gyroscope Output Rate = 8kHz accel 260 Hz, gyro 266 Hz
	 * (DLPF_CFG = 1) Gyroscope Output Rate = 1kHz accel 184 Hz, gyro 188 Hz */

	// Set the sensitivity ±16g and ± 2000 °/s
	buffer = (0x1 << 3) | (0x1 << 4);

	status = HAL_I2C_Mem_Write(&hi2c2, MPU6050_DEV_ADDR, ACCEL_CONFIG, 1,
			&buffer, 1, 1000);
	if (status != HAL_OK) {
		return error_status(status, "ACCEL_CONFIG");
	}

	status = HAL_I2C_Mem_Write(&hi2c2, MPU6050_DEV_ADDR, GYRO_CONFIG, 1,
			&buffer, 1, 1000);
	if (status != HAL_OK) {
		return error_status(status, "GYRO_CONFIG");
	}

	printf("MPU6050 Initialized Successfully\n");
	return 0;
}

void calibrate_gyro(int samples) {
	GyroData gyroData;

	gyroOffset.gx = 0.0f;
	gyroOffset.gy = 0.0f;
	gyroOffset.gz = 0.0f;

	for (int i = 0; i < samples; i++) {

		read_gyro_data(&gyroData);

		gyroOffset.gx += gyroData.gx;
		gyroOffset.gy += gyroData.gy;
		gyroOffset.gz += gyroData.gz;

		HAL_Delay(1);
	}

	gyroOffset.gx /= samples;
	gyroOffset.gy /= samples;
	gyroOffset.gz /= samples;

	printf("Gyro Offsets - Gx: %.2f, Gy: %.2f, Gz: %.2f\n", gyroOffset.gx,
			gyroOffset.gy, gyroOffset.gz);
}

void calibrate_accel(int samples) {

	AccelData accelData;

	accelOffset.ax = 0.0f;
	accelOffset.ay = 0.0f;
	accelOffset.az = 0.0f;

	for (int i = 0; i < samples; i++) {

		read_accel_data(&accelData);

		accelOffset.ax += accelData.ax;
		accelOffset.ay += accelData.ay;
		accelOffset.az += (accelData.az - 1.0f);

		HAL_Delay(1);
	}

	accelOffset.ax /= samples;
	accelOffset.ay /= samples;
	accelOffset.az /= samples;

	printf("Accel Offsets - Ax: %.2f, Ay: %.2f, Az: %.2f\n", accelOffset.ax,
			accelOffset.ay, accelOffset.az);
}

void mpu6050_test(void) {

	calibrate_gyro(2000);
	calibrate_accel(2000);

	uint8_t selfTestData[6];
	HAL_I2C_Mem_Read(&hi2c2, MPU6050_DEV_ADDR, ACCEL_XOUT_H, 1, selfTestData, 6,
	HAL_MAX_DELAY);

	int16_t Accel_X_RAW = (int16_t) (selfTestData[0] << 8 | selfTestData[1]);
	int16_t Accel_Y_RAW = (int16_t) (selfTestData[2] << 8 | selfTestData[3]);
	int16_t Accel_Z_RAW = (int16_t) (selfTestData[4] << 8 | selfTestData[5]);

	float ax = (float) Accel_X_RAW / LSB_ACCEL;
	float ay = (float) Accel_Y_RAW / LSB_ACCEL;
	float az = (float) Accel_Z_RAW / LSB_ACCEL; //g

	ax -= ax_offset;
	ay -= ay_offset;
	az -= az_offset;

	HAL_I2C_Mem_Read(&hi2c2, MPU6050_DEV_ADDR, GYRO_XOUT_H, 1, selfTestData, 6,
			1000);

	int16_t Gyro_X_RAW = (int16_t) (selfTestData[0] << 8 | selfTestData[1]);
	int16_t Gyro_Y_RAW = (int16_t) (selfTestData[2] << 8 | selfTestData[3]);
	int16_t Gyro_Z_RAW = (int16_t) (selfTestData[4] << 8 | selfTestData[5]);

	float gx = (float) Gyro_X_RAW / LSB_GYRO;
	float gy = (float) Gyro_Y_RAW / LSB_GYRO;
	float gz = (float) Gyro_Z_RAW / LSB_GYRO;

	gx -= gx_offset;
	gy -= gy_offset;
	gz -= gz_offset;

	printf("Accelerometer\n");
	printf("X: %d, Y: %d, Z: %d\n", Accel_X_RAW, Accel_Y_RAW, Accel_Z_RAW);
	printf("X: %.3f g, Y: %.3f g, Z: %.3f g\n", ax, ay, az);

	printf("Gyroscope\n");
	printf("X: %d, Y: %d, Z: %d\n", Gyro_X_RAW, Gyro_Y_RAW, Gyro_Z_RAW);
	printf("X: %.3f d/s, Y: %.3f d/s, Z: %.3f d/s\n", gx, gy, gz);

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

uint8_t read_accel_data(AccelData *accelData) {

	uint8_t buffer[6];
	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Read(&hi2c2, MPU6050_DEV_ADDR, ACCEL_XOUT_H, 1, buffer,
			6, 1000);

	if (status != HAL_OK) {
		return -1;
	} else {
		int16_t Accel_X_RAW = (int16_t) (buffer[0] << 8 | buffer[1]);
		int16_t Accel_Y_RAW = (int16_t) (buffer[2] << 8 | buffer[3]);
		int16_t Accel_Z_RAW = (int16_t) (buffer[4] << 8 | buffer[5]);

		accelData->ax = (float) Accel_X_RAW / LSB_ACCEL;
		accelData->ay = (float) Accel_Y_RAW / LSB_ACCEL;
		accelData->az = (float) Accel_Z_RAW / LSB_ACCEL;
		return 0;
	}
}

uint8_t read_gyro_data(GyroData *gyroData) {

	uint8_t buffer[6];
	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Read(&hi2c2, MPU6050_DEV_ADDR, GYRO_XOUT_H, 1, buffer,
			6, 1000);

	if (status != HAL_OK) {
		return -1;
	} else {
		int16_t Gyro_X_RAW = (int16_t) (buffer[0] << 8 | buffer[1]);
		int16_t Gyro_Y_RAW = (int16_t) (buffer[2] << 8 | buffer[3]);
		int16_t Gyro_Z_RAW = (int16_t) (buffer[4] << 8 | buffer[5]);

		gyroData->gx = (float) Gyro_X_RAW / LSB_GYRO;
		gyroData->gy = (float) Gyro_Y_RAW / LSB_GYRO;
		gyroData->gz = (float) Gyro_Z_RAW / LSB_GYRO;
		return 0;
	}

}

void get_imu_data(AccelData *accelData, GyroData *gyroData) {
	accelData->ax -= accelOffset.ax;
	accelData->ay -= accelOffset.ay;
	accelData->az -= accelOffset.az;

	gyroData->gx -= gyroOffset.gx;
	gyroData->gy -= gyroOffset.gy;
	gyroData->gz -= gyroOffset.gz;
}

void get_accel_angles(AccelData *accelData, float *PhiHatAccRad,
		float *ThetaHatAccRad) {
	*PhiHatAccRad = atan2f(accelData->ay, accelData->az); // ROLL (ϕ)
	*ThetaHatAccRad = atan2f(-accelData->ax,
			sqrtf(
					accelData->ay * accelData->ay
							+ accelData->az * accelData->az)); // PITCH (θ)
}

void rad_to_deg(float *RadAngle, float *DegAngle) {
	*DegAngle = *RadAngle * RAD_TO_DEG;
}

void get_gyro_angles(GyroData *gyroData, float *PhiHatRad, float *ThetaHatRad,
		float *PhiDotRad, float *ThetaDotRad) {
	*PhiDotRad = gyroData->gx
			+ tanf(*ThetaHatRad)
					* (gyroData->gy * sinf(*PhiHatRad)
							+ gyroData->gz * cosf(*PhiHatRad));

	*ThetaDotRad = gyroData->gy * cosf(*PhiHatRad)
			- gyroData->gz * sinf(*PhiHatRad);
}

void complementary_filter(float *PhiHatRad, float *ThetaHatRad,
		float *PhiHatAccRad, float *ThetaHatAccRad, float *PhiDotRad,
		float *ThetaDotRad) {

	*PhiHatRad =
			ALPHA * (*PhiHatAccRad)
					+ (1.0f - ALPHA)
							* (*PhiHatRad
									+ *PhiDotRad
											* (SAMPLE_TIME_MS_USB / 1000.0f));

	*ThetaHatRad =
	ALPHA * (*ThetaHatAccRad)
			+ (1.0f - ALPHA)
					* (*ThetaHatRad
							+ *ThetaDotRad * (SAMPLE_TIME_MS_USB / 1000.0f));

}

