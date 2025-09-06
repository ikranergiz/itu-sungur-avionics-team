/*
 * hyi.c
 *
 *  Created on: Sep 3, 2025
 *      Author: ikranergiz
 */

#include "hyi.h"
#include <stdio.h>

extern unsigned char olusturalacak_paket[78];

unsigned char check_sum_hesapla() {
	int check_sum = 0;

	for (int i = 4; i < 75; i++) {
		check_sum += olusturalacak_paket[i];
	}

	return (unsigned char) (check_sum % 256);
}

// olusturalacak_paket array'inin icini gunceller ve check_sum hesaplamasi yapar.

void paket_olustur(float rocAltitude, float rocGpsAltitude, float roc_lan,
		float roc_lon, float payloadAltitude, float payload_lan,
		float payload_lon, float ax, float ay, float az, float gx, float gy,
		float gz, int status, float pitch) {
	olusturalacak_paket[0] = 0xFF; // Sabit
	olusturalacak_paket[1] = 0xFF; // Sabit
	olusturalacak_paket[2] = 0x54; // Sabit
	olusturalacak_paket[3] = 0x52; // Sabit

	olusturalacak_paket[4] = 0;   // Takim ID = 0
	olusturalacak_paket[5] = 0; // Sayac degeri = 0

	FLOAT32_UINT8_DONUSTURUCU irtifa_float32_uint8_donusturucu;
	irtifa_float32_uint8_donusturucu.sayi = rocAltitude; // Irtifa degerinin atamasini yapiyoruz.
	olusturalacak_paket[6] = irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[7] = irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[8] = irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[9] = irtifa_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU roket_gps_irtifa_float32_uint8_donusturucu;
	roket_gps_irtifa_float32_uint8_donusturucu.sayi = rocGpsAltitude; // Roket GPS Irtifa degerinin atamasini yapiyoruz.
	olusturalacak_paket[10] =
			roket_gps_irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[11] =
			roket_gps_irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[12] =
			roket_gps_irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[13] =
			roket_gps_irtifa_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU roket_enlem_float32_uint8_donusturucu;
	roket_enlem_float32_uint8_donusturucu.sayi = roc_lan; // Roket enlem degerinin atamasini yapiyoruz.
	olusturalacak_paket[14] = roket_enlem_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[15] = roket_enlem_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[16] = roket_enlem_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[17] = roket_enlem_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU roket_boylam_irtifa_float32_uint8_donusturucu;
	roket_boylam_irtifa_float32_uint8_donusturucu.sayi = roc_lon; // Roket boylam degerinin atamasini yapiyoruz.
	olusturalacak_paket[18] =
			roket_boylam_irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[19] =
			roket_boylam_irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[20] =
			roket_boylam_irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[21] =
			roket_boylam_irtifa_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU gorev_yuku_gps_irtifa_float32_uint8_donusturucu;
	gorev_yuku_gps_irtifa_float32_uint8_donusturucu.sayi = payloadAltitude; // Gorev yuku GPS irtifa degerinin atamasini yapiyoruz.
	olusturalacak_paket[22] =
			gorev_yuku_gps_irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[23] =
			gorev_yuku_gps_irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[24] =
			gorev_yuku_gps_irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[25] =
			gorev_yuku_gps_irtifa_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU gorev_yuku_enlem_float32_uint8_donusturucu;
	gorev_yuku_enlem_float32_uint8_donusturucu.sayi = payload_lan; // Gorev yuku enlem degerinin atamasini yapiyoruz.
	olusturalacak_paket[26] =
			gorev_yuku_enlem_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[27] =
			gorev_yuku_enlem_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[28] =
			gorev_yuku_enlem_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[29] =
			gorev_yuku_enlem_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU gorev_yuku_boylam_irtifa_float32_uint8_donusturucu;
	gorev_yuku_boylam_irtifa_float32_uint8_donusturucu.sayi = payload_lon; // Gorev yuku boylam degerinin atamasini yapiyoruz.
	olusturalacak_paket[30] =
			gorev_yuku_boylam_irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[31] =
			gorev_yuku_boylam_irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[32] =
			gorev_yuku_boylam_irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[33] =
			gorev_yuku_boylam_irtifa_float32_uint8_donusturucu.array[3];
	FLOAT32_UINT8_DONUSTURUCU kademe_gps_irtifa_float32_uint8_donusturucu;
	kademe_gps_irtifa_float32_uint8_donusturucu.sayi = 0; // Kademe GPS Irtifa degerinin atamasini yapiyoruz.
	olusturalacak_paket[34] =
			kademe_gps_irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[35] =
			kademe_gps_irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[36] =
			kademe_gps_irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[37] =
			kademe_gps_irtifa_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU kademe_enlem_float32_uint8_donusturucu;
	kademe_enlem_float32_uint8_donusturucu.sayi = 0; // Kademe enlem degerinin atamasini yapiyoruz.
	olusturalacak_paket[38] = kademe_enlem_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[39] = kademe_enlem_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[40] = kademe_enlem_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[41] = kademe_enlem_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU kademe_boylam_irtifa_float32_uint8_donusturucu;
	kademe_boylam_irtifa_float32_uint8_donusturucu.sayi = 0; // Kademe boylam degerinin atamasini yapiyoruz.
	olusturalacak_paket[42] =
			kademe_boylam_irtifa_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[43] =
			kademe_boylam_irtifa_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[44] =
			kademe_boylam_irtifa_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[45] =
			kademe_boylam_irtifa_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU jiroskop_x_float32_uint8_donusturucu;
	jiroskop_x_float32_uint8_donusturucu.sayi = gx; // Jiroskop X degerinin atamasini yapiyoruz.
	olusturalacak_paket[46] = jiroskop_x_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[47] = jiroskop_x_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[48] = jiroskop_x_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[49] = jiroskop_x_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU jiroskop_y_float32_uint8_donusturucu;
	jiroskop_y_float32_uint8_donusturucu.sayi = gy; // Jiroskop Y degerinin atamasini yapiyoruz.
	olusturalacak_paket[50] = jiroskop_y_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[51] = jiroskop_y_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[52] = jiroskop_y_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[53] = jiroskop_y_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU jiroskop_z_float32_uint8_donusturucu;
	jiroskop_z_float32_uint8_donusturucu.sayi = gz; // Jiroskop Z degerinin atamasini yapiyoruz.
	olusturalacak_paket[54] = jiroskop_z_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[55] = jiroskop_z_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[56] = jiroskop_z_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[57] = jiroskop_z_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU ivme_x_float32_uint8_donusturucu;
	ivme_x_float32_uint8_donusturucu.sayi = ax; // Ivme X degerinin atamasini yapiyoruz.
	olusturalacak_paket[58] = ivme_x_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[59] = ivme_x_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[60] = ivme_x_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[61] = ivme_x_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU ivme_y_float32_uint8_donusturucu;
	ivme_y_float32_uint8_donusturucu.sayi = ay; // Ivme Y degerinin atamasini yapiyoruz.
	olusturalacak_paket[62] = ivme_y_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[63] = ivme_y_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[64] = ivme_y_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[65] = ivme_y_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU ivme_z_float32_uint8_donusturucu;
	ivme_z_float32_uint8_donusturucu.sayi = az; // Ivme Z degerinin atamasini yapiyoruz.
	olusturalacak_paket[66] = ivme_z_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[67] = ivme_z_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[68] = ivme_z_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[69] = ivme_z_float32_uint8_donusturucu.array[3];

	FLOAT32_UINT8_DONUSTURUCU aci_float32_uint8_donusturucu;
	aci_float32_uint8_donusturucu.sayi = pitch; // Aci degerinin atamasini yapiyoruz.
	olusturalacak_paket[70] = aci_float32_uint8_donusturucu.array[0];
	olusturalacak_paket[71] = aci_float32_uint8_donusturucu.array[1];
	olusturalacak_paket[72] = aci_float32_uint8_donusturucu.array[2];
	olusturalacak_paket[73] = aci_float32_uint8_donusturucu.array[3];

	olusturalacak_paket[74] = status; // Durum bilgisi = Iki parasut de tetiklenmedi

	olusturalacak_paket[75] = check_sum_hesapla(); // Check_sum = check_sum_hesapla();
	olusturalacak_paket[76] = 0x0D; // Sabit
	olusturalacak_paket[77] = 0x0A; // Sabit
}

