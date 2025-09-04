/*
 * l86.h
 *
 *  Created on: Sep 3, 2025
 *      Author: ikranergiz
 */

#ifndef INC_L86_H_
#define INC_L86_H_
#define GPS_BUFFER_SIZE 100
char gpsBuffer[GPS_BUFFER_SIZE];

uint8_t gpsCount = 0;
uint8_t gpsTemp;

float lat, lon, GPS_altit;
char lat_NS, lon_EW;

typedef struct {
	float lat_d;
	float lat_m;
	float lon_d;
	float lon_m;
	float altit;
	char lat_NS;
	char lon_EW;
} GPS_t;

GPS_t gps;


#endif /* INC_L86_H_ */
