/*
 * utils.c
 *
 *  Created on: Sep 2, 2025
 *      Author: ikranergiz
 */

#include <stdio.h>
#include "stm32f4xx_hal.h"

uint8_t error_status(HAL_StatusTypeDef status, const char *msg) {

	if (status == HAL_BUSY) {
		printf("%s: HAL_BUSY\n", msg);
		return -1;
	}
	if (status == HAL_ERROR) {
		printf("%s: HAL_ERROR\n", msg);
		return -1;
	}
	if (status == HAL_TIMEOUT) {
		printf("%s: HAL_TIMEOUT\n", msg);
		return -1;
	}

	printf("%s: Unknown HAL status code: %d\n", msg, status);
	return -1;
}
