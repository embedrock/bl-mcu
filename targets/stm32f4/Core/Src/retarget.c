#include "stm32f4xx.h"
#include "SEGGER_RTT.h"
#include <string.h>

extern UART_HandleTypeDef huart1;

int _write(int file, char *ptr, int len) {
    (void)file;
#ifdef PRINTF_RTT
    static uint8_t rtt_initialized = 0;
    if (!rtt_initialized) {
       SEGGER_RTT_ConfigUpBuffer(0, NULL, NULL, 0, SEGGER_RTT_MODE_NO_BLOCK_TRIM);
       rtt_initialized = 1;
    }

    int written = SEGGER_RTT_Write(0, ptr, len);
    return written;
#else
    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    if (status == HAL_OK) {
		return len;
	}

    return -1;
#endif
}
