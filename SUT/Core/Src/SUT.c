/*
 * SUT.c
 *
 *  Created on: Aug 8, 2025
 *      Author: AYŞENUR
 */
#include "SUT.h"

extern Accel_t accel_m2ps;
extern Gyro_t gyro_rad;
extern UART_HandleTypeDef huart4;

//works properly, tested
/*@brief DoesTestStarted checks if any SIT or SUT has started
 *
 * @param test pointer to test flag
 *
 * @param cmd pointer to command
 *
 * */
void DoesTestStarted(TestFlag_t *test,uint8_t *cmd){
	if(cmd[0] == HEADER && cmd[3] == FOOTER1 && cmd[4] == FOOTER2){
		if(cmd[1] == SIT_COMMAND && cmd[2] == SIT_CHECKSUM){
			*test = SIT_START;
		}
		else if(cmd[1] == SUT_COMMAND && cmd[2] == SUT_CHECKSUM){
			*test = SUT_START;
		}
	}
}

//works properly, tested
/* @brief IsStop checks if any test should be stopped
 *
 * @param flag pointer to flag that keeps test situation
 *
 * */
void IsStop(TestFlag_t *flag){
	uint8_t arr[5];
	HAL_UART_Receive(&huart4, arr, 5, 100);
	if(HEADER ==  arr[0] && FOOTER1 == arr[3] && FOOTER2 == arr[4]
			&& STOP_COMMAND == arr[1] && STOP_CEHCKSUM == arr[2]){
		*flag = STOP;
	}

}

unsigned char check_sum_hesapla(uint8_t *veriPaketi){
    int check_sum = 0;

    for(int i = 1; i < 32; i++){
        check_sum += veriPaketi[i];
    }

    return (unsigned char) (check_sum % 256);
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

	//convert->header = arr[0];

	temp.array[3] = arr[0];
	temp.array[2] = arr[1];
	temp.array[1] = arr[2];
	temp.array[0] = arr[3];
	convert->altitude = temp.sayi_f32;

	temp.array[3] = arr[4];
	temp.array[2] = arr[5];
	temp.array[1] = arr[6];
	temp.array[0] = arr[7];
	convert->pressure = temp.sayi_f32;

	temp.array[3] = arr[8];
	temp.array[2] = arr[9];
	temp.array[1] = arr[10];
	temp.array[0] = arr[11];
	accel_m2ps.accelx = temp.sayi_f32;

	temp.array[3] = arr[12];
	temp.array[2] = arr[13];
	temp.array[1] = arr[14];
	temp.array[0] = arr[15];
	accel_m2ps.accely = temp.sayi_f32;

	temp.array[3] = arr[16];
	temp.array[2] = arr[17];
	temp.array[1] = arr[18];
	temp.array[0] = arr[19];
	accel_m2ps.accelz = temp.sayi_f32;

	temp.array[3] = arr[20];
	temp.array[2] = arr[21];
	temp.array[1] = arr[22];
	temp.array[0] = arr[23];
	gyro_rad.x = temp.sayi_f32;

	temp.array[3] = arr[24];
	temp.array[2] = arr[25];
	temp.array[1] = arr[26];
	temp.array[0] = arr[27];
	gyro_rad.y = temp.sayi_f32;

	temp.array[3] = arr[28];
	temp.array[2] = arr[29];
	temp.array[1] = arr[30];
	temp.array[0] = arr[31];
	gyro_rad.z = temp.sayi_f32;

	convert->checksum = arr[32];
	convert->footer1 = arr[33];
	convert->footer2 = arr[34];
}

