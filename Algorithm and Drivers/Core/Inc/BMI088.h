/*
 * BMI088.h
 *
 *  Created on: Jun 1, 2025
 *      Author: AYŞENUR
 */
#include "main.h"

#ifndef INC_BMI088_H_
#define INC_BMI088_H_

#define BMI088_ACC_ADDR  0x18
#define BMI088_GYRO_ADDR 0x68
#define BMI088_GYRO_LSB 262144

/********accelerometer registers*********/
#define BMI088_ACC_CHIPID_R        0x00 /*Chip ID*/
#define BMI088_ACC_STATUS_R        0x03 /*Is data ready for reading*/
//should be reset after reading
#define BMI088_ACC_DATA_R          0x12 /*First register of raw data reading register*/
//(there are 6 register totally)
#define BMI088_ACC_CFG_R           0x40/*Configuration register*/
#define BMI088_ACC_RANGE_R         0x41/*Range setting register*/
#define BMI088_ACC_PWR_CFG_R       0X7C/*Power mode switching register*/
#define BMI088_ACC_PWR_CTRL_R      0X7D/*ON/OFF register*/
#define BMI088_ACC_SOFTRESET_R     0X7E/*Software reset register*/
//required to do after every reset

/********gyroscope registers*********/
#define BMI088_GYRO_CHIPID 		   0x00/*Gyroscope Chip ID*/
#define BMI088_GYRO_DATA_R		   0x02/*First register of raw data reading register*/
#define BMI088_GYRO_RANGE_R    	   0x0F/*Range setting register*/
#define BMI088_GYRO_BANDWIDTH_R    0x10/*Bandwidth and Output data rate register*/
#define BMI088_GYRO_LPM1 		   0x11/*Power Mode Register*/
#define BMI088_GYRO_SOFTRESET 	   0x14/*Software reset register*/


//@defgroup Accel_Bandwidth_P accelerometer config register low-pass filter bandwidth
#define ACC_CFG_BWP_OSR4           0x80/*4-fold Oversampling*/
#define ACC_CFG_BWP_OSR2           0x90/*2-fold Oversampling*/
#define ACC_CFG_BWP_NORMAL         0xA0/*Normal*/

//@defgroup Accel_ODR accelerometer_P config register output data rate
#define ACC_CFG_ODR_12_5           0x05/*12.5 Hz output data read*/
#define ACC_CFG_ODR_25             0x06/*25   Hz output data read*/
#define ACC_CFG_ODR_50             0x07/*50   Hz output data read*/
#define ACC_CFG_ODR_100            0x08/*100  Hz output data read*/
#define ACC_CFG_ODR_200 		   0x09/*200  Hz output data read*/
#define ACC_CFG_ODR_400            0x0A/*400  Hz output data read*/
#define ACC_CFG_ODR_800            0x0B/*800  Hz output data read*/
#define ACC_CFG_ODR_1600           0x0C/*1600 Hz output data read*/

//@defgroup Gyro_Bandwidth_ODR_P bandwidth of low pass filter and output data rate
#define GYRO_BWODR_2000_532        0x00
#define GYRO_BWODR_2000_230        0x01
#define GYRO_BWODR_1000_116        0x02
#define GYRO_BWODR_400_47          0x03
#define GYRO_BWODR_200_23          0x04
#define GYRO_BWODR_100_12          0x05
#define GYRO_BWODR_200_64          0x06
#define GYRO_BWODR_100_32          0x07

//@defgroup Accel_ON_OFF_P accelerometer on off
#define ACC_ON           0x00/*Accelerometer on       */
#define ACC_OFF          0x04/*Accelerometer off      */

//@defgroup Accel_Power_Mode_P power mode of accelerometer register
#define ACC_POWERM_SLEEP_MODE        0x03/*Accelerometer power mode is sleep mode */
#define ACC_POWERM_ACTIVE_MODE       0x00/*Accelerometer power mode is active mode*/

//@defgroup Accel_Range_P measurement range of accelerometer
#define ACC_RANGE_3           0x00/*Accelerometer measurement range 3g */
#define ACC_RANGE_6           0x01/*Accelerometer measurement range 6g */
#define ACC_RANGE_12          0x02/*Accelerometer measurement range 12g*/
#define ACC_RANGE_24          0x03/*Accelerometer measurement range 24g*/

//@def group Gyro_Range_P
#define GYRO_RANGE_2000       0x00/*Gyroscope measurement range is 2000 dps 16.384LSB*/
#define GYRO_RANGE_1000       0x01/*Gyroscope measurement range is 1000 dps 32.768LSB*/
#define GYRO_RANGE_500        0x02/*Gyroscope measurement range is 500  dps 65.536LSB*/
#define GYRO_RANGE_250        0x03/*Gyroscope measurement range is 250  dps 131.072LSB*/
#define GYRO_RANGE_125        0x04/*Gyroscope measurement range is 125  dps 262.144LSB*/

//@defgroup Gyro_Power_Mode_P power mode of gyroscope
#define GYRO_POWERM_NORMAL_MODE 0x00
#define GYRO_POWERM_SUSPEND_MODE 0x80
#define GYRO_POWERM_DEEP_SUSPEND_MODE 0x20

#define G_accel 9.8f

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
	float accx;
	float accy;
	float accz;
}Accel_t;

typedef struct{
	float roll;
	float pitch;
	float yaw;
}Gyro_t;


void BMI088_Init(BMI088_TypeDef *BMI);
HAL_StatusTypeDef BMI088_Accel_ProcessRecData(int16_t* rawAccelData,uint8_t* recAccel);
HAL_StatusTypeDef BMI088_Gyro_ProcessRecData(int16_t* rawGyroData,uint8_t* recGyro);
void GetData(int16_t* Accel,int16_t* Gyro,Accel_t *finAccel,Gyro_t * finGyro);

#endif /* INC_BMI088_H_ */
