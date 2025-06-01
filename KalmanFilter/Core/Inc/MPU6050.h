/*
 * MPU6050.h
 *
 *  Created on: May 9, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "main.h"
#include "math.h"

#define MPU6050_ADDR          (0x68 << 1)
#define WHO_AM_I              (0X75)
#define PWR_MGMT_1            (0x6B)
#define CFG_REG               (0x1A)
#define SMPLRT_DIV            (0x19)
#define ACCEL_CONFIG          (0x1C)
#define ACCEL_XOUT            (0x3B)
#define GYRO_CONFIG           (0x1B)
#define GYRO_XOUT             (0x43)

#define Accel_LSB 16384.0
#define Gyro_LSB 131.0

#define G 9.80665





void MPU6050_Init();
void Read_Gyro(int16_t *rawGyro);
void Read_Accel(int16_t *rawAccel);


#endif /* INC_MPU6050_H_ */
