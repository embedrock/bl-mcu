#include "boot_hal.h"
#include "bootutil/bootutil.h"
#include "bootutil/image.h"
#include "stm32f4xx_hal.h"
#include "tim.h"
#include <stdint.h>

void boot_platform_reset(void){
    NVIC_SystemReset();
}

void boot_platform_quit(struct boot_arm_vector_table *vt)
{
    __disable_irq();

    // HAL_DeInit();
    
    NVIC->ICER[0] = 0xFFFFFFFF;
    NVIC->ICER[1] = 0xFFFFFFFF;
    NVIC->ICER[2] = 0xFFFFFFFF;

    NVIC->ICPR[0] = 0xFFFFFFFF;
    NVIC->ICPR[1] = 0xFFFFFFFF;
    NVIC->ICPR[2] = 0xFFFFFFFF;

    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    uint32_t app_start_addr = vt->reset - 4;

    SCB->VTOR = app_start_addr;
    
    __DSB();
    __ISB();

    __set_MSP(vt->msp);

    void (*app_entry)(void) = (void (*)(void))vt->reset;
    
    app_entry();

    while (1) {
        __NOP();
    }
}

int32_t boot_platform_init(void){
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    return 0;
}

__NO_RETURN void boot_platform_noimage(void){
    __HAL_TIM_SET_AUTORELOAD(&htim3, 5000 - 1);
    while(1);
}
