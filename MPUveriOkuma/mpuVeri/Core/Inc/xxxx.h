/*
 * xxxx.h
 *
 *  Created on: Mar 9, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_XXXX_H_
#define INC_XXXX_H_

#include "main.h"

#define MPU6050_ADDR          (0x69 << 1)
#define WHO_AM_I              (0X75)
#define PWR_MGMT_1            (uint16_t)(0x6B)
#define ACCEL_CONFIG          (uint32_t)(0x1C)
#define ACCEL_XOUT            (uint32_t)(0x3B)




//int32_t dn(I2C_HandleTypeDef* I2C_Handle);
//void MPU6050_Read_Accel (I2C_HandleTypeDef* I2C_Handle,float* rawAccx,float* rawAccy, float* rawAccz);

#endif /* INC_XXXX_H_ */
