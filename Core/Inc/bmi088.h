/*
 * BMI088.h
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_BMI088_H_
#define INC_BMI088_H_

#include "BMI088_defs.h"
#include "main.h"

//note: defgroups are in BMI088_defs.h file
typedef struct{
	uint8_t AccPowerControl;/*@defgroup Accel_ON_OFF_P      */
	uint8_t AccPowerConfig; /*@defgroup Accel_Power_Mode_P  */
	uint8_t AccRange;       /*@defgroup Accel_Range_P       */
	uint8_t AccBandwidth;   /*@defgroup Accel_Bandwidth_P   */
	uint8_t AccODR;         /*@defgroup Accel_ODR_P         */

	uint8_t GyroRange;      /*@defgroup Gyro_Range_P         */
	uint8_t GyroBandwithODR;/*@defgroup Gyro_Bandwidth_ODR_P */
	uint8_t GyroPowerMode;  /*@defgroup Gyro_Power_Mode_P   */

}BMI088_TypeDef;

typedef struct{
	float x;
	float y;
	float z;
}Accel_t;

typedef struct{
	float x;
	float y;
	float z;
}Gyro_t;


uint8_t BMI088_Init(BMI088_TypeDef *BMI);
HAL_StatusTypeDef BMI088_Accel_ProcessRecData(Accel_t *finAccel);
HAL_StatusTypeDef BMI088_Gyro_ProcessRecData(Gyro_t *finGyro);
uint8_t BMI088_Sensor_Init(void);


#endif /* INC_BMI088_H_ */
