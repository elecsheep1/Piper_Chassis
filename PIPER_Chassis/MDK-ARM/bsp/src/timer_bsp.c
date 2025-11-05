#include "timer_bsp.h"
#include "tim.h"

// 定时器宏定义
#define _TIMER_HANDLE_1US		  htim8
#define _TIMER_BASEADDR_1US	  TIM8



/*****阻塞式延时*****/

/*
us级延时
*/
void Timer_Delay_us(uint16_t us)
{
	_TIMER_BASEADDR_1US->CNT = 0;
	HAL_TIM_Base_Start(&_TIMER_HANDLE_1US); 	
	while(_TIMER_BASEADDR_1US->CNT < us);
	HAL_TIM_Base_Stop(&_TIMER_HANDLE_1US); 
}

/*
ms级延时
*/
void Timer_Delay_ms(uint16_t ms)
{
	while(ms--)
		Timer_Delay_us(1000);
}



/*****非阻塞式延时*****/