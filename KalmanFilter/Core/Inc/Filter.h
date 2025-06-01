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
	float phi;
	float theta;
} euler_angles;

typedef struct{
	float x;
	float y;
	float z;
}data;

void Calibrate_Gyro(void);
void Calibrate_Accel(void);
void GetIMU(int16_t *cGyro,int16_t *cAccel );

void ImprovedAccel(void);

void BodyF_to_WorldF(euler_angles *input,data *pqr);

#endif /* INC_FILTER_H_ */
