/*
 * Filter.c
 *
 *  Created on: May 11, 2025
 *      Author: AYŞENUR
 */
#include "Filter.h"

int16_t GyroOffset[3];
int16_t AccelOffset[3];

/*
 * @brief calculating offset of gyroscope
 *
 * @retval none
 * */
void Calibrate_Gyro(void) {
	int samples = 2000;

	int16_t gyro_data[3];

	GyroOffset[0] = 0.0f;
	GyroOffset[1] = 0.0f;
	GyroOffset[2] = 0.0f;

	for (int i = 0; i < samples; i++) {

		Read_Gyro(gyro_data);

		GyroOffset[0] += gyro_data[0];
		GyroOffset[1] += gyro_data[1];
		GyroOffset[2] += gyro_data[2];

		HAL_Delay(1);
	}

	GyroOffset[0] /= samples;
	GyroOffset[1] /= samples;
	GyroOffset[2] /= samples;

	//printf("Gyro Offsets - Gx: %.2f, Gy: %.2f, Gz: %.2f\n", GyroOffset.Gx,
	//		GyroOffset.Gy, GyroOffset.Gz);
}

/*
 * @brief calculating offset of accelerometer
 *
 * @retval none
 * */
void Calibrate_Accel(void) {
	int samples = 2000;

	int16_t accel_data[3];

	AccelOffset[0] = 0.0f;
	AccelOffset[1] = 0.0f;
	AccelOffset[2] = 0.0f;

	for (int i = 0; i < samples; i++) {

		Read_Accel(accel_data);

		AccelOffset[0] += (accel_data[0] - Accel_LSB);
		AccelOffset[1] += accel_data[1];
		AccelOffset[2] += accel_data[2];

		HAL_Delay(1);
	}

	AccelOffset[0] /= samples;
	AccelOffset[1] /= samples;
	AccelOffset[2] /= samples;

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
void GetIMU(int16_t *cGyro, int16_t *cAccel) {
	*cGyro -= GyroOffset[0];
	cGyro++;
	*cGyro -= GyroOffset[1];
	cGyro++;
	*cGyro -= GyroOffset[2];
	cGyro++;

	*cAccel -= AccelOffset[0];
	cAccel++;
	*cAccel -= AccelOffset[1];
	cAccel++;
	*cAccel -= AccelOffset[2];
	cAccel++;
}


void GetData(int16_t *rawAccel,int16_t *rawGyro, data* Acc_mps2,data* Gyro_rps)
{
	Acc_mps2->x = *rawAccel  / Accel_LSB;
	rawAccel++;
	Acc_mps2->y = *rawAccel  / Accel_LSB;
	rawAccel++;
	Acc_mps2->z = *rawAccel  / Accel_LSB;

	Gyro_rps->x = (*rawGyro / Gyro_LSB) * M_PI / 180;
	rawGyro++;
	Gyro_rps->y = (*rawGyro / Gyro_LSB) * M_PI / 180;
	rawGyro++;
	Gyro_rps->z = (*rawGyro / Gyro_LSB) * M_PI / 180;

}

/*
 * @brief changes body frame to world frame
 *
 * @param input angles in body frame
 *
 * @param pqr gyro rates
 *
 * @retval none
 * */
void BodyF_to_WorldF(euler_angles *input, data *pqr) {
	euler_angles temp;
	temp.phi = pqr->x + pqr->y * sinf(input->phi) * tanf(input->theta)
			+ pqr->z * cosf(input->theta) * tanf(input->theta);
	temp.theta = pqr->y * cosf(input->phi) - pqr->z * sin(input->phi);

	input->phi += temp.phi * 0.7;
	input->theta += temp.theta * 0.7;
}

void EulerAngles(euler_angles *acc_e,euler_angles *gyro_e,euler_angles *gyr_rad_d,data *accel_d,float *dt){
	acc_e->phi   = atan2f(-accel_d->y,sqrtf(accel_d->x * accel_d->x + accel_d->z * accel_d->z));
	acc_e->theta = atan2f(-accel_d->x,sqrtf(accel_d->y * accel_d->y+ accel_d->z * accel_d->z));

	gyro_e->phi += gyr_rad_d->phi * *dt;
	gyro_e->theta += gyr_rad_d->theta * *dt;
}

void StaticStateFilter(euler_angles *xn_1n_1,euler_angles *measurements,float ftor)
{
	float xnn;
	xnn = xn_1n_1->phi + (measurements->phi - xn_1n_1->phi) / ftor;
	xn_1n_1->phi = xnn;
	xnn = xn_1n_1->theta + (measurements->theta - xn_1n_1->theta) / ftor;
	xn_1n_1->theta = xnn;
}

