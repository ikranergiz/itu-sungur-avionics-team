/*
 * xxxx.c
 *
 *  Created on: Mar 9, 2025
 *      Author: AYŞENUR
 */
#include "xxxx.h"

HAL_StatusTypeDef sts;



/*int32_t dn(I2C_HandleTypeDef* I2C_Handle)
{
	uint8_t tempValue,buffer;
	HAL_StatusTypeDef status2;

	status2 = HAL_I2C_Mem_Read(I2C_Handle, (0x68 << 1), 0x75, 1, &tempValue, 1, 100);
	if(0x68 == tempValue){
		tempValue = 0;
		status2 = HAL_I2C_Mem_Write(I2C_Handle, (0x68 << 1), 0x6B, 1, &tempValue, 1, 100);
		return 1;
	}
	return 0;

}*/

/*
void MPU6050_Init(I2C_HandleTypeDef* I2C_Handle)
{
	uint8_t check = 0;
	uint8_t data = 0;
	//alttaki fonksiyonu daha sonra karıştır
	HAL_I2C_Mem_Read (I2C_Handle, MPU6050_ADDR << 1U, WHO_AM_I, 1, &check, 1, 100);
	if(check == 0x68)
	{
		data |= MPU_RESETR;
		HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR << 1U, PWR_MGMT_1, 1, &data, 1, 100);
		data =  CYCLE;
		HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR << 1U, PWR_MGMT_1, 1, &data, 1, 100);
		data = 0x07;//1khz sample rate
		HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR << 1U, SMPLRT_DIV , 1, &data, 1, 100);
		//+- 4g range
		data = 0x00;  // XA_ST=0,YA_ST=0,ZA_ST=0, FS_SEL=0 -> ± 4g
		HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR << 1U, ACCEL_CONFIG_REG, 1, &data, 1, 100);


	}


}*/

/*
void MPU6050_Read_Accel (I2C_HandleTypeDef* I2C_Handle,float* rawAccx,float* rawAccy, float* rawAccz)
{
	uint8_t Rec_Data[6];
	int16_t Accel_X_RAW = 0;
	int16_t Accel_Y_RAW = 0;
	int16_t Accel_Z_RAW = 0;

	// Read 6 BYTES of data starting from ACCEL_XOUT_H (0x3B) register
	HAL_I2C_Mem_Read (I2C_Handle, MPU6050_ADDR << 1U, ACCEL_XOUT_H, 1, Rec_Data, 6, 100);

	HAL_StatusTypeDef status;
	status = HAL_I2C_Mem_Read (I2C_Handle, MPU6050_ADDR << 1U, ACCEL_XOUT_H, 1, Rec_Data, 6, 100);



	Accel_X_RAW = (int16_t)(Rec_Data[0] << 8 | Rec_Data [1]);
	Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data [3]);
	Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data [5]);

	*rawAccx = (float)Accel_X_RAW/16384.0;
	*rawAccy = (float)Accel_Y_RAW/16384.0;
	*rawAccz = (float)Accel_Z_RAW/16384.0;

}
*/

/*void MPU6050_Init(I2C_HandleTypeDef* I2C_Handle)
{
	uint8_t tempValue = 0x00;
	HAL_StatusTypeDef status = 0;

	status = HAL_I2C_Mem_Read(I2C_Handle, MPU6050_ADDR, WHO_AM_I, 1, &tempValue, 1, 1000);
	if(HAL_OK == status || 0x68 == tempValue){
		/*******reset device ******
	tempValue = 0x80;
		status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, PWR_MGMT_1, 1, &tempValue, 1, 6000);

		/********** wake up *******
		tempValue = 0;
		status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, PWR_MGMT_1, 1, &tempValue, 1, 1000);

		/**********sample rate cfg ******
		tempValue = 0x07;
		status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, 0x19, 1, &tempValue, 1, 1000);

		tempValue = 0x06;  // 5Hz düşük geçiren filtre, 1kHz iç örnekleme
		status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, 0x1A, 1, &tempValue, 1, 1000);

		/*******range config *******
		tempValue = 0x00;
		status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, ACCEL_CONFIG, 1, &tempValue, 1, 1);

	}

}*/

/*#define MPU6050_ADDR        (0x68 << 1)  // I2C adresi (8-bit format)
#define WHO_AM_I            0x75         // Sensörün kimlik doğrulama register'ı
#define PWR_MGMT_1          0x6B         // Güç yönetimi register'ı
#define SMPLRT_DIV          0x19         // Örnekleme oranı register'ı
#define ACCEL_CONFIG        0x1C         // İvmeölçer yapılandırma register'ı
#define GYRO_CONFIG         0x1B         // Jiroskop yapılandırma register'ı
#define CONFIG              0x1A         // Düşük geçiren filtre ayarı

HAL_StatusTypeDef MPU6050_Init(I2C_HandleTypeDef* I2C_Handle)
{
    HAL_StatusTypeDef status;
    uint8_t check;
    uint8_t data;

    // 1. WHO_AM_I register'ını okuyarak cihazın doğru çalıştığını doğrula
    status = HAL_I2C_Mem_Read(I2C_Handle, MPU6050_ADDR, WHO_AM_I, 1, &check, 1, 1000);
    if (status != HAL_OK || check != 0x68) {
        return HAL_ERROR; // MPU6050 bağlı değil veya yanlış çalışıyor
    }

    // 2. Cihazı resetle
    data = 0x80;
    status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, PWR_MGMT_1, 1, &data, 1, 1000);
    HAL_Delay(100); // Reset işlemi için bekle
    if (status != HAL_OK) return HAL_ERROR;

    // 3. Cihazı uyandır (Sleep modunu kapat)
    data = 0x00;
    status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, PWR_MGMT_1, 1, &data, 1, 1000);
    if (status != HAL_OK) return HAL_ERROR;

    // 4. Örnekleme oranını belirle (Sample Rate = Gyro Output Rate / (1 + SMPLRT_DIV))
    data = 0x07;  // (1000Hz / (1 + 7) = 125Hz örnekleme oranı)
    status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, SMPLRT_DIV, 1, &data, 1, 1000);
    if (status != HAL_OK) return HAL_ERROR;

    // 5. Düşük geçiren filtreyi (DLPF) etkinleştir
    data = 0x06;  // 5Hz düşük geçiren filtre, 1kHz iç örnekleme
    status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, CONFIG, 1, &data, 1, 1000);
    if (status != HAL_OK) return HAL_ERROR;

    // 6. Jiroskopu yapılandır (±250°/s aralığında ölçüm)
    data = 0x00;  // FS_SEL = 0 → ±250°/s (131 LSB/°/s)
    status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, GYRO_CONFIG, 1, &data, 1, 1000);
    if (status != HAL_OK) return HAL_ERROR;

    // 7. İvmeölçeri yapılandır (±2g aralığında ölçüm)
    data = 0x00;  // AFS_SEL = 0 → ±2g (16384 LSB/g)
    status = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, ACCEL_CONFIG, 1, &data, 1, 1000);
    if (status != HAL_OK) return HAL_ERROR;

    return HAL_OK; // Başarılı tamamlandı
}*/

/*void MPU6050_Read_Accel (I2C_HandleTypeDef* I2C_Handle,float* rawAccx,float* rawAccy, float* rawAccz)
{
	uint8_t Rec_Data[6];
	int16_t Accel_X_RAW = 0;
	int16_t Accel_Y_RAW = 0;
	int16_t Accel_Z_RAW = 0;

	HAL_StatusTypeDef status;
	// Read 6 BYTES of data starting from ACCEL_XOUT_H (0x3B) register


	status = HAL_I2C_Mem_Read (I2C_Handle, MPU6050_ADDR, ACCEL_XOUT, 1, Rec_Data, 6, 100);


	Accel_X_RAW = (int16_t)(Rec_Data[0] << 8 | Rec_Data [1]);
	Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data [3]);
	Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data [5]);

	*rawAccx = (float)Accel_X_RAW/16384.0;
	*rawAccy = (float)Accel_Y_RAW/16384.0;
	*rawAccz = (float)Accel_Z_RAW/16384.0;

}*/

/*int32_t MPU6050_Init_GPT(I2C_HandleTypeDef* I2C_Handle)
{
	uint8_t tempValue,buffer;

	HAL_StatusTypeDef status2;
	status2 = HAL_I2C_Mem_Read(I2C_Handle, (0x68 << 1), 0x75, 1, &tempValue, 1, 100);

	status2 = HAL_I2C_Mem_Read(I2C_Handle, (0x69 << 1), 0x75, 1, &tempValue, 1, 100);
	if(0x68 == tempValue){
		tempValue = 0x00;
		status2 = HAL_I2C_Mem_Write(I2C_Handle, MPU6050_ADDR, PWR_MGMT_1, 1, &tempValue, 1, 100);
		return 1;
	}
	return 0;

}*/




