#include "Master_JoyConfig.h"
/*BSP*/
#include "uart_bsp.h"
/*MASTER*/
#include "Master_rtos.h"

joystick_t joystick_data;


void Joy_Data_Init()
{
	joystick_data.axes_lx = 127;
	joystick_data.axes_ly = 127;
	joystick_data.axes_rx = 127;
	joystick_data.axes_ry = 127;
			
	joystick_data.button_a = 0;
	joystick_data.button_b = 0;
	joystick_data.button_x = 0;
	joystick_data.button_y = 0;
	joystick_data.button_l1 = 0;
	joystick_data.button_r1 = 0;
	joystick_data.button_l2 = 0;
	joystick_data.button_r2 = 0;
			
	joystick_data.button_up = 0;
	joystick_data.button_down = 0;
	joystick_data.button_left = 0;
	joystick_data.button_right = 0;
}

void Joy_Rec_orangepi(uint8_t* databuffer)
{
  for(int i = 0;i<DMA_FRAME_MAX_LEN - 7;i++) // 防止数组越界
	{
		if((databuffer[i] == 'j')&&(databuffer[i+1] == 't'))
		{
			joystick_data.axes_lx = (float)databuffer[i+2];
			joystick_data.axes_ly = (float)databuffer[i+3];
			joystick_data.axes_rx = (float)databuffer[i+4];
			joystick_data.axes_ry = (float)databuffer[i+5];
			
			joystick_data.button_a = (databuffer[i+6] >> 0) & 0x01;
			joystick_data.button_b = (databuffer[i+6] >> 1) & 0x01;
			joystick_data.button_x = (databuffer[i+6] >> 2) & 0x01;
			joystick_data.button_y = (databuffer[i+6] >> 3) & 0x01;
			joystick_data.button_l1 = (databuffer[i+6] >> 4) & 0x01;
			joystick_data.button_r1 = (databuffer[i+6] >> 5) & 0x01;
			joystick_data.button_l2 = (databuffer[i+6] >> 6) & 0x01;
			joystick_data.button_r2 = (databuffer[i+6] >> 7) & 0x01;
			
			joystick_data.button_up = (databuffer[i+7] >> 0) & 0x01;
			joystick_data.button_down = (databuffer[i+7] >> 1) & 0x01;
			joystick_data.button_left = (databuffer[i+7] >> 2) & 0x01;
			joystick_data.button_right = (databuffer[i+7] >> 3) & 0x01;
			
			break;
		}
	}
}

void Joy_Data_Handle()
{
	if(joystick_data.button_a == 1)
	{
		MasterState.Basic_State = MASTER_REMOTE;
	}
	if(joystick_data.button_b == 1)
	{
		MasterState.Basic_State = MASTER_IDLE;
	}
}