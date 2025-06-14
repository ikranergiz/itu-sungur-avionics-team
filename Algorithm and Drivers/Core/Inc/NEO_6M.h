/*
 * NEO_6M.h
 *
 *  Created on: Jun 12, 2025
 *      Author: AYŞENUR
 */

#ifndef INC_NEO_6M_H_
#define INC_NEO_6M_H_
#include "main.h"

#define SIZE 100
/*
 * Latitude (DDmm.mm)
 *
 * Longitude (DDDmm.mm)
 *
 *
 * */
typedef struct{
	float latitude;
	char lat_N_S;
	float longtitude;
 	char long_E_W;
	float altitude;
}GPS_TypeDef;

void GPS_GetRawLine(char* buf);
void ParseData(char *buf);
void GPSInit(GPS_TypeDef* data,char* buf);

#endif /* INC_NEO_6M_H_ */
