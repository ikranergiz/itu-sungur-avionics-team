/*
 * Filter.h
 *
 *  Created on: May 11, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_FILTER_H_
#define INC_FILTER_H_

#include "main.h"

typedef struct{
	float x;
	float y;
	float z;
}data;

typedef struct{
	float phi;
	float theta;
}euler_angles;

void Calibrate_Gyro(void);
void Calibrate_Accel(void);
void GetIMU(int16_t *cGyro,int16_t *cAccel);
void GetData(int16_t *rawAccel,int16_t *rawGyro, data *Acc_mps2,data *Gyro_rps);
void BodyF_to_WorldF(euler_angles *input,data *pqr);
void EulerAngles(euler_angles *acc_e,euler_angles *gyro_e,euler_angles *gyr_rad_d,data *accel_d,float *dt);

void StaticStateFilter(euler_angles *xn_1n_1,euler_angles *measurements,float ftor);

#endif /* INC_FILTER_H_ */
