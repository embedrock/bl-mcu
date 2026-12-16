#include "stm32f4xx.h"

extern UART_HandleTypeDef huart1;

int _write(int file, char *ptr, int len) {
    (void)file;
    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    if (status == HAL_OK) {
		return len;
	}

    return -1;
}
