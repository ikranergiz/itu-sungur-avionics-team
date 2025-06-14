/*
 * NEO6M.c
 *
 *  Created on: Jun 12, 2025
 *      Author: AYŞENUR
 */
#include "NEO_6M.h"

extern UART_HandleTypeDef huart4;
char* tokens[15];
/*
 * @brief gets line from gps sensor
 *
 * @param buf pointer to char array that stores the line
 *
 * @retval none
 *
 * */
void GPS_GetRawLine(char* buf)
{
	HAL_UART_Receive(&huart4, buf, SIZE, 100);
}

/*
 * @brief parses the line
 *
 * @brief buf pointer to char array that stores the line
 *
 * @retval none
 *
 * */
void ParseData(char *buf)
{

    char* tok;
    int i = 0;
    tok = strtok((char*)buf,",");
    while ( i < 15) {
        tokens[i] = tok;
        //printf("%d %s\n",i,tokens[i]);
        i++;
        tok = strtok(NULL, ",");
    }
}


/*
 * @brief Initialization of GPS
 *
 * @param data pointer to GPS datas
 *
 * @param buf pointer to char array that stores the line
 *
 * */
void GPSInit(GPS_TypeDef* data,char *buf)
{
    float tp;

    //declaration of latitude
    sscanf(tokens[2],"%f",&tp);
    data->latitude = tp;
    data->lat_N_S = tokens[3][1];

    //decleration of longtitude
    sscanf(tokens[4],"%f",&tp);
    data->longtitude = tp;
    data->long_E_W = tokens[5][1];

    //declaration of altitude
    sscanf(tokens[9],"%f",&tp);
    data->altitude = tp;
}
