/*
 * hyi.h
 *
 *  Created on: Sep 3, 2025
 *      Author: ikranergiz
 */

#ifndef INC_HYI_H_
#define INC_HYI_H_

typedef union {
	float sayi;
	unsigned char array[4];
} FLOAT32_UINT8_DONUSTURUCU;

extern unsigned char olusturalacak_paket[78];

// global olarak alinan olusturalacak_paket array'inin check_sum'ini hesaplar.
unsigned char check_sum_hesapla();
void paket_olustur(float rocAltitude, float rocGpsAltitude, float roc_lan,
		float roc_lon, float payloadAltitude, float payload_lan,
		float payload_lon, float ax, float ay, float az, float gx, float gy,
		float gz, int status, float pitch);

#endif /* INC_HYI_H_ */
