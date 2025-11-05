#ifndef __TIMER_BSP_H
#define __TIMER_BSP_H

#include "stm32f1xx_hal.h"


void Timer_Delay_us(uint16_t us);
void Timer_Delay_ms(uint16_t ms);

#endif /* __TIMER_BSP_H */