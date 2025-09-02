/*
 * BME280_defs.h
 *
 *  Created on: Sep 2, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_BME280_DEFS_H_
#define INC_BME280_DEFS_H_

//SDO is connected to GND pin
#define BME280ADDR (0x76 << 1)

/*
 * BMP280 Registers
 *
 * */
#define BME280_ID_R        0xD0
//you should read 0x60 from this register for BME280
#define BME280_Reset_R     0xE0
//write only register "0xB6" should be written to reset
#define BME280_CTRL_Hum    0xF2
//sets the humidity data acquisition options
//note:changes in this register only becomes effective
//after a write operation to  "ctr meas"
#define BME280_Status_R    0xF3
//is device ready to data reading
#define BME280_CTRL_Meas_R 0xF4
//oversampling time of pressure and temperature data and power mode
#define BME280_Config_R    0xF5
//inactive duration, constant of iir filter, interface delection
//note: writes in normal mode can be ignored
#define BME280_Press_R     0xF7//8 9
#define BME280_Temp_R      0xFA
#define BME280_Humid_R     0xFD

#define P_0 101400.0f
#define T_0 25.0f

/*
 * BME280_CTRL_Meas_R parameters
 *
 * */
//temperature oversampling
#define BME280_OSRST_SKIP     0x00
#define BME280_OSRST_x1       0x20
#define BME280_OSRST_x2       0x40
#define BME280_OSRST_x4       0x50
#define BME280_OSRST_x8       0x80
#define BME280_OSRST_x16      0x90

//pressure oversampling
#define BME280_OSRSP_SKIP     0x00
#define BME280_OSRSP_x1       0x04
#define BME280_OSRSP_x2       0x08
#define BME280_OSRSP_x4       0x09
#define BME280_OSRSP_x8       0x10
#define BME280_OSRSP_x16      0x14

//power mode
#define BME280_POW_SLEEP      0x00
#define BME280_POW_NORMAL     0x03
#define BME280_POW_FORCED     0x01

/*
 * BME280_Config_R parameters
 *
 * */
//standby time 14 abcde
#define BME280_TSB_0_5 0x00
#define BME280_TSB_62_5 0x20//1110 0000
#define BME280_TSB_125 0x40
#define BME280_TSB_250 0x50
#define BME280_TSB_500 0x80
#define BME280_TSB_1000 0x90
#define BME280_TSB_10 0xC0
#define BME280_TSB_20 0xE0


#endif /* INC_BME280_DEFS_H_ */
