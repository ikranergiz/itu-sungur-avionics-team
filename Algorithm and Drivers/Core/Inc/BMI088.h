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


//accelerometer config register low-pass filter bandwidth
#define ACC_CFG_BWP_OSR4           0x80/*4-fold Oversampling*/
#define ACC_CFG_BWP_OSR2           0x90/*2-fold Oversampling*/
#define ACC_CFG_BWP_NORMAL         0xA0/*Normal*/

//accelerometer config register output data rate
#define ACC_CFG_ODR_12_5           0x05/*12.5 Hz output data read*/
#define ACC_CFG_ODR_25             0x06/*25   Hz output data read*/
#define ACC_CFG_ODR_50             0x07/*50   Hz output data read*/
#define ACC_CFG_ODR_100            0x08/*100  Hz output data read*/
#define ACC_CFG_ODR_200 		   0x09/*200  Hz output data read*/
#define ACC_CFG_ODR_400            0x0A/*400  Hz output data read*/
#define ACC_CFG_ODR_800            0x0B/*800  Hz output data read*/
#define ACC_CFG_ODR_1600           0x0C/*1600 Hz output data read*/

#define GYRO_BWODR_2000_532        0x00
#define GYRO_BWODR_2000_230        0x01
#define GYRO_BWODR_1000_116        0x02
#define GYRO_BWODR_400_47          0x03
#define GYRO_BWODR_200_23          0x04
#define GYRO_BWODR_100_12          0x05
#define GYRO_BWODR_200_64          0x06
#define GYRO_BWODR_100_32          0x07



void BMI088_Init();
void BMI088_Accel_ReadRawData(uint16_t* rawAccelData);
void BMI088_Gyro_ReadRawData(uint16_t* rawGyroData);
void GetData(uint16_t* Accel,uint16_t* Gyro);

#endif /* INC_BMI088_H_ */
