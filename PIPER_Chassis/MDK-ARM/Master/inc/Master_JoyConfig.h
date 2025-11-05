#ifndef __MASTER_JOYCONFIG_H
#define __MASTER_JOYCONFIG_H
#include "stm32f1xx_hal.h"

typedef struct
{
	float axes_lx;  // 0-254
	float axes_ly;  // 0-254
	float axes_rx;  // 0-254
	float axes_ry;  // 0-254
	
	uint8_t button_a;
	uint8_t button_b;
	uint8_t button_x;
	uint8_t button_y;
	uint8_t button_l1;
	uint8_t button_r1;
	uint8_t button_l2;
	uint8_t button_r2;
	
	uint8_t button_up;
	uint8_t button_down;
	uint8_t button_left;
	uint8_t button_right;
}joystick_t;

extern joystick_t joystick_data;

void Joy_Data_Init();
void Joy_Rec_orangepi(uint8_t* databuffer);
void Joy_Data_Handle();
#endif // __MASTER_JOYCONFIG_H