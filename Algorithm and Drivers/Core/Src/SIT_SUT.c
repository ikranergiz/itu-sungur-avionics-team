/*
 * SIT_SUT.c
 *
 *  Created on: Jun 22, 2025
 *      Author: AYŞENUR
 */
#include "SIT_SUT.h"

extern UART_HandleTypeDef huart5;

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
	HAL_UART_Receive(&huart5, arr, 5, 100);
	if(HEADER ==  arr[0] && FOOTER1 == arr[3] && FOOTER2 == arr[4]
			&& STOP_COMMAND == arr[1] && STOP_CEHCKSUM == arr[2]){
		*flag = STOP;
	}

}

uint8_t CheckSumCalc()
{


}

//works properly tested
/* @brief SITdataConverter converts SITdata struct to array
 * which will be send to rs232 port
 *
 * @param convert pointer to struct which will be send
 *
 * @param arr pointer to array which will be send
 * */
void SITdataConverter(TestData_t *convert, uint8_t* arr)
{
	float_uint8_converter temp;

	arr[0] = convert->header;
	temp.sayi_f32 = convert->altitude;
	arr[1] = temp.array[0];
	arr[2] = temp.array[1];
	arr[3] = temp.array[2];
	arr[4] = temp.array[3];

	temp.sayi_f32 = convert->pressure;
	arr[5] = temp.array[0];
	arr[6] = temp.array[1];
	arr[7] = temp.array[2];
	arr[8] = temp.array[3];

	temp.sayi_f32 = convert->accel.accx;
	arr[9]  = temp.array[0];
	arr[10] = temp.array[1];
	arr[11] = temp.array[2];
	arr[12] = temp.array[3];

	temp.sayi_f32 = convert->accel.accy;
	arr[13] = temp.array[0];
	arr[14] = temp.array[1];
	arr[15] = temp.array[2];
	arr[16] = temp.array[3];

	temp.sayi_f32 = convert->accel.accz;
	arr[17] = temp.array[0];
	arr[18] = temp.array[1];
	arr[19] = temp.array[2];
	arr[20] = temp.array[3];

	temp.sayi_f32 = convert->gyro.roll;
	arr[21] = temp.array[0];
	arr[22] = temp.array[1];
	arr[23] = temp.array[2];
	arr[24] = temp.array[3];

	temp.sayi_f32 = convert->gyro.pitch;
	arr[25] = temp.array[0];
	arr[26] = temp.array[1];
	arr[27] = temp.array[2];
	arr[28] = temp.array[3];

	temp.sayi_f32 = convert->gyro.yaw;
	arr[29] = temp.array[0];
	arr[30] = temp.array[1];
	arr[31] = temp.array[2];
	arr[32] = temp.array[3];

	arr[33] = convert->header;
	arr[34] = convert->footer1;
	arr[35] = convert->footer2;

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

	convert->header = arr[0];

	temp.array[0] = arr[1];
	temp.array[1] = arr[2];
	temp.array[2] = arr[3];
	temp.array[3] = arr[4];
	convert->altitude = temp.sayi_f32;

	temp.array[0] = arr[5];
	temp.array[1] = arr[6];
	temp.array[2] = arr[7];
	temp.array[3] = arr[8];
	convert->pressure = temp.sayi_f32;

	temp.array[0] = arr[9];
	temp.array[1] = arr[10];
	temp.array[2] = arr[11];
	temp.array[3] = arr[12];
	convert->accel.accx = temp.sayi_f32;

	temp.array[0] = arr[13];
	temp.array[1] = arr[14];
	temp.array[2] = arr[15];
	temp.array[3] = arr[16];
	convert->accel.accy = temp.sayi_f32;

	temp.array[0] = arr[17];
	temp.array[1] = arr[18];
	temp.array[2] = arr[19];
	temp.array[3] = arr[20];
	convert->accel.accz = temp.sayi_f32;

	temp.array[0] = arr[21];
	temp.array[1] = arr[22];
	temp.array[2] = arr[23];
	temp.array[3] = arr[24];
	convert->gyro.roll = temp.sayi_f32;

	temp.array[0] = arr[25];
	temp.array[1] = arr[26];
	temp.array[2] = arr[27];
	temp.array[3] = arr[28];
	convert->gyro.pitch = temp.sayi_f32;

	temp.array[0] = arr[29];
	temp.array[1] = arr[30];
	temp.array[2] = arr[31];
	temp.array[3] = arr[32];
	convert->gyro.yaw = temp.sayi_f32;

	convert->checksum = arr[33];
	convert->footer1 = arr[34];
	convert->footer2 = arr[35];
}

/* @brief SITMode sit mode algorithm
 *
 * @param test pointer to flag that keeps test situation
 *
 * @param InitSITdata pointer to struct that keeps data
 * */
void SITMode(TestFlag_t *test,TestData_t *InitSITdata){
	uint16_t accel[3],gyro[3];
	uint8_t datatosend[36];

	while(*test == SIT_START){
		BMI088_Accel_ReadRawData(accel);
		BMI088_Gyro_ReadRawData(gyro);
		GetData(accel, gyro,&(InitSITdata->accel),&(InitSITdata->gyro));

		//getting euler angles by gyro here

		//getting altimeter by pressure here

		InitSITdata->header = 0xAB;
		InitSITdata->footer1 = 0x0D;
		InitSITdata->footer2 = 0x0A;
		InitSITdata->checksum = CheckSumCalc();

		SITdataConverter(InitSITdata, datatosend);
		HAL_UART_Transmit(&huart5, datatosend, 34, 500);
		IsStop(test);
	}
}

/* @brief SUTMode sut mode algorithm
 *
 * @param test pointer to flag that keeps test situation
 *
 * @param InitSITdata pointer to struct that keeps data
 * */
void SUTMode(TestFlag_t *test){
	uint8_t arr[34];
	TestData_t str;
	while(*test == SUT_START){
		HAL_UART_Receive(&huart5, arr, 36, 500);
		SUTdataConverter(&str,arr);

		//rocket algorithm
	}


}
