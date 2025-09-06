/*
 * sit_sut.c
 *
 *  Created on: Aug 4, 2025
 *      Author: AYŞENUR
 */
#include "sit_sut.h"
#include <string.h>

/*
 extern I2C_HandleTypeDef hi2c1;
 extern I2C_HandleTypeDef hi2c2;
 extern BME280_Digs digs;*/

extern Accel_t a;
extern Gyro_t g;
extern UART_HandleTypeDef huart3;
extern TestData_t SIT_data;

//works properly, tested
/*@brief DoesTestStarted checks if any SIT or SUT has started
 *
 * @param test pointer to test flag
 *
 * @param cmd pointer to command
 *
 * */
void HandleTestCommand(TestFlag_t *test, uint8_t *cmd) {
	if (cmd[0] == HEADER && cmd[3] == FOOTER1 && cmd[4] == FOOTER2) {
		if (cmd[1] == SIT_COMMAND && cmd[2] == SIT_CHECKSUM) {
			*test = SIT_START;
		} else if (cmd[1] == SUT_COMMAND && cmd[2] == SUT_CHECKSUM) {
			*test = SUT_START;
		} else {
			*test = STOP;  // Geçersiz komut → testi durdur
		}
	}
}

void getSitData(TestData_t *testData, float altitude, float pressure, Accel_t a, Gyro_t g) {

    testData->altitude = altitude;
    testData->pressure = pressure / 100;
    testData->a.x = a.x * 9.81;
    testData->a.y = a.y * 9.81;
    testData->a.z = a.z * 9.81;
    testData->g.x = g.x;
    testData->g.y = g.y;
    testData->g.z = g.z;

}

//works properly, tested
/* @brief IsStop checks if any test should be stopped
 *
 * @param flag pointer to flag that keeps test situation
 *
 * */
void IsStop(TestFlag_t *flag) {
	uint8_t arr[5];
	HAL_UART_Receive(&huart3, arr, 5, 100);
	if (HEADER == arr[0] && FOOTER1 == arr[3] && FOOTER2 == arr[4]
			&& STOP_COMMAND == arr[1] && STOP_CEHCKSUM == arr[2]) {
		*flag = STOP;
	}

}

unsigned char check_sum_hesapla(uint8_t *veriPaketi,int start,int stop){
    int check_sum = 0;

    for(int i = start; i < stop + 1; i++){
        check_sum += veriPaketi[i];
    }

    return (unsigned char) (check_sum % 256);
}


//works properly tested
/* @brief SITdataConverter converts SITdata struct to array
 * which will be send to rs232 port
 *
 * @param convert pointer to struct which will be send
 *
 * @param arr pointer to array which will be send
 * */
void SITdataConverter(TestData_t *testData, uint8_t *arr) {
	float_uint8_converter temp;

	arr[0] = 0xAB;

	temp.sayi_f32 = testData->altitude;
	arr[1] = temp.array[3];
	arr[2] = temp.array[2];
	arr[3] = temp.array[1];
	arr[4] = temp.array[0];

	temp.sayi_f32 = testData->pressure;
	arr[5] = temp.array[3];
	arr[6] = temp.array[2];
	arr[7] = temp.array[1];
	arr[8] = temp.array[0];

	temp.sayi_f32 = testData->a.x;
	arr[9] = temp.array[3];
	arr[10] = temp.array[2];
	arr[11] = temp.array[1];
	arr[12] = temp.array[0];

	temp.sayi_f32 = testData->a.y;
	arr[13] = temp.array[3];
	arr[14] = temp.array[2];
	arr[15] = temp.array[1];
	arr[16] = temp.array[0];

	temp.sayi_f32 =testData->a.z;
	arr[17] = temp.array[3];
	arr[18] = temp.array[2];
	arr[19] = temp.array[1];
	arr[20] = temp.array[0];

	temp.sayi_f32 = testData->g.x;
	arr[21] = temp.array[3];
	arr[22] = temp.array[2];
	arr[23] = temp.array[1];
	arr[24] = temp.array[0];

	temp.sayi_f32 = testData->g.y;
	arr[25] = temp.array[3];
	arr[26] = temp.array[2];
	arr[27] = temp.array[1];
	arr[28] = temp.array[0];

	temp.sayi_f32 = testData->g.z;
	arr[29] = temp.array[3];
	arr[30] = temp.array[2];
	arr[31] = temp.array[1];
	arr[32] = temp.array[0];

	arr[33] = check_sum_hesapla(arr, 1, 32);
	arr[34] = 0x0D;
	arr[35] = 0x0A;

}

//works properly tested
/* @brief SUTdataConverter converts array to TestData_t
 *
 * @param convert pointer to struct which will be send
 *
 * @param arr pointer to array which will be send
 * */
void SUTdataConverter(TestData_t *convert, uint8_t* arr){
	float_uint8_converter temp;

	temp.array[0] = arr[3];
	temp.array[1] = arr[2];
	temp.array[2] = arr[1];
	temp.array[3] = arr[0];
	convert->altitude = temp.sayi_f32;

	temp.array[0] = arr[7];
	temp.array[1] = arr[6];
	temp.array[2] = arr[5];
	temp.array[3] = arr[4];
	convert->pressure = temp.sayi_f32;

	temp.array[0] = arr[11];
	temp.array[1] = arr[10];
	temp.array[2] = arr[9];
	temp.array[3] = arr[8];
	a.x = temp.sayi_f32;

	temp.array[0] = arr[15];
	temp.array[1] = arr[14];
	temp.array[2] = arr[13];
	temp.array[3] = arr[12];
	a.y = temp.sayi_f32;

	temp.array[0] = arr[19];
	temp.array[1] = arr[18];
	temp.array[2] = arr[17];
	temp.array[3] = arr[16];
	a.z = temp.sayi_f32;

	temp.array[0] = arr[23];
	temp.array[1] = arr[22];
	temp.array[2] = arr[21];
	temp.array[3] = arr[20];
	g.x = temp.sayi_f32;

	temp.array[0] = arr[27];
	temp.array[1] = arr[26];
	temp.array[2] = arr[25];
	temp.array[3] = arr[24];
	g.y = temp.sayi_f32;

	temp.array[0] = arr[31];
	temp.array[1] = arr[30];
	temp.array[2] = arr[29];
	temp.array[3] = arr[28];
	g.z = temp.sayi_f32;


}

void SUTMode(){
	uint8_t temp,sendData[6],data;
	uint8_t dataPacket[35];
	SUT_situation detection = NOTHING;
	float prevAlt = 0,curAlt = 0;

	sendData[0] = 0xAA;
	sendData[4] = 0x0D;
	sendData[5] = 0x0A;

	while(1){
		sendData[1] = 0;
		HAL_UART_Receive(&huart3, &temp, 1, 30);
		if(temp == 0xAB){
			HAL_UART_Receive(&huart3, dataPacket, 35, 100);
			if(dataPacket[32] == ((check_sum_hesapla(dataPacket, 0, 31) + 171) % 256)){
				SUTdataConverter(&SIT_data, dataPacket);
				if(a.z > LAUNCH_THRESHOLD_ACCEL && SIT_data.altitude > LAUNCH_ALTITUDE){
					detection = LAUNCH_DETECTED;
				}
				if(detection == LAUNCH_DETECTED && a.z < 0){
					detection = BURNOUT;
				}
				if(detection != NOTHING){
					if(detection == BURNOUT && SIT_data.altitude > THRESHOLD_ALTITUDE){
						detection = ALTITUDE_THRESHOLD;
					}
					if(detection >= BURNOUT){
						if(g.y > THRESHOLD_ANGLE){
							detection = ANGLE;
							sendData[1] |= (1 << detection);
						}
					}
					curAlt = SIT_data.altitude;
					if(detection >= BURNOUT && (curAlt - prevAlt) < 5 ){
						detection = DESCEND;
					}
					prevAlt = curAlt;
				}

			}
			sendData[1] |= (1 << detection);
			HAL_UART_Transmit(&huart3, sendData, sizeof(sendData), 100);
		}
	}
}
