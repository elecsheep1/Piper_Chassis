/**
LED控制相关功能
**/
#include "user_led.h"




LED_TYPEDEF LED[3];
BUZ_TYPEDEF BUZ;
RGB_TYPEDEF RGB[_RGB_NUM] = {0}; 
RGB_SET_TYPEDEF RGB_SET; 
LASER_TYPEDEF LASER;

/**
BUZ功能IO口与USART1_TX信号复用，USART1为IMU模块，一般只需接收IMU数据，故TX接口不常用，可用于BUZ控制
在需要发送数据到IMU时应注意先关闭BUZ控制相关功能，再更改该IO为TX模式进行传输。
**/
void User_BuzOff(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	GPIO_InitStruct.Pin = U1_TX_BUZ_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(U1_TX_BUZ_GPIO_Port, &GPIO_InitStruct);	
	BUZ_OFF; 
}
void User_BuzOn(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	GPIO_InitStruct.Pin = U1_TX_BUZ_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(U1_TX_BUZ_GPIO_Port, &GPIO_InitStruct);	
	BUZ_ON; 	
}
/**
初始化
**/
void User_LedInit(void)
{
	LED_R_OFF;
	LED_G_OFF;
	LED_B_OFF;
	User_BuzOff();
	
	RGB_SET.r = 0;
	RGB_SET.g = 255;
	RGB_SET.b = 0;
}

/**
LED闪烁设置：
rgb：0-设置红灯；1-设置绿灯；2-设置蓝灯
freq：设置闪烁频率（Hz）
time：设置闪烁次数
en：设置闪烁使能
**/
void User_LedShowSet(uint8_t rgb,uint8_t freq,uint8_t time,uint8_t en)
{	
	LED[rgb].flash_freq = freq;
	LED[rgb].flash_time = time;
	LED[rgb].flash_en = en;  
}

void User_LedEn(uint8_t rgpb,uint8_t en)
{
	switch(rgpb)
	{
		case 0: en?LED_R_ON:LED_R_OFF;break;
		case 1: en?LED_G_ON:LED_G_OFF;break;
		case 2: en?LED_B_ON:LED_B_OFF;break;
		default:break;
	}
}
/**
LED闪烁控制
**/
void User_LedShow(void)//
{
	uint8_t i = 0;
// static uint16_t cnt = 0;
	
	for(i=0;i<=2;i++)
	{
		if(LED[i].flash_en == 0)
		{
			User_LedEn(i,0);
		}
		else if(LED[i].flash_freq == 0)
		{
			User_LedEn(i,1);
		}
		else
		{
			LED[i].on_cnt = 1000/_LED_TASK_TIME/LED[i].flash_freq/2;

			LED[i].task_cnt++;
			if(LED[i].remain_time) 
			{
				if(LED[i].task_cnt <= LED[i].on_cnt)
				{
					User_LedEn(i,1);
				}
				else if( LED[i].task_cnt <= 2*LED[i].on_cnt)
				{
					User_LedEn(i,0);			
				}
				if(LED[i].task_cnt == 2*LED[i].on_cnt)
				{
					LED[i].remain_time--;
					LED[i].task_cnt = 0;
				}		
			}
			else
			{
				User_LedEn(i,0);	

				LED[i].task_cnt++;					
				if(LED[i].task_cnt == 1000/_LED_TASK_TIME)
				{
					LED[i].task_cnt = 0;
					LED[i].remain_time = LED[i].flash_time;
				}			
			}
		}	
	}
}

/**
BUZ控制
**/
void User_BuzSound(void)
{
	BUZ.remain_ms -= _LED_TASK_TIME;
	if(BUZ.remain_ms > 0)
	{
		User_BuzOn();
	}		
	else 
	{
		BUZ.remain_ms = 0;
		User_BuzOff();
	}	
}

///**
//LASER控制
//**/
//void User_LaserShootCheck(void)
//{
//	if(LASER.shoot_ms-- <= 0)
//	{
//		LASER_OFF;
//		LASER.shoot_ms = 0;
//	}	
//}

//void User_LaserShootSet(uint16_t ms)
//{
//	if(ms > 0)
//	{
//		if(ms < 100)
//			ms = 100;
//		else if(ms > 1000)
//			ms = 1000;
//		else;
//		LASER_ON;	
//	}
//	else
//	{
//		ms = 0;
//		LASER_OFF;
//	}
//		
//	LASER.shoot_ms = ms;	
//}
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////WS2812B//////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////

///*写入数据时序*/
//void User_Ws2812_Send_bit(uint8_t val)
//{
//    if (val!=1)
//    {
//			LED_R_GPIO_Port->BSRR = LED_WS2812_Pin;
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
////			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
////			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			LED_R_GPIO_Port->BSRR = (uint32_t)LED_WS2812_Pin << 16u;
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//    }
//    else
//    {
//			LED_R_GPIO_Port->BSRR = LED_WS2812_Pin;
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//			LED_R_GPIO_Port->BSRR = (uint32_t)LED_WS2812_Pin << 16u;        
//			__NOP();__NOP();__NOP();
//    }
//}


//void User_Ws2812_Reset_LED()
//{
//	HAL_GPIO_WritePin(LED_R_GPIO_Port,LED_WS2812_Pin, GPIO_PIN_RESET);
//}

///*发送24位字符（包含RGB信息各8位）*/
//void User_Ws2812_Send_24bits(RGB_TYPEDEF rgb_set)
//{
//	unsigned char i;
//	for(i=0; i<8; i++)
//	{
//			User_Ws2812_Send_bit(rgb_set.g>>(7-i)&0x01);//注意是从高位先发
//	}
//	for(i=8; i<16; i++)
//	{
//			User_Ws2812_Send_bit(rgb_set.r>>(15-i)&0x01);
//	}
//	for(i=16; i<24; i++)
//	{
//			User_Ws2812_Send_bit(rgb_set.b>>(23-i)&0x01);
//	}
//}

//void User_Ws2812_Send(void)
//{	
//	for(uint8_t i=0;i<_RGB_NUM;i++)
//	{
//		User_Ws2812_Send_24bits(RGB[i]);
//	}
//}

//void User_Ws2812_SetRed(void)
//{
//	RGB_SET.r = 255;
//	RGB_SET.g = 0;
//	RGB_SET.b = 0;
//	for(uint8_t i=0;i<_RGB_NUM;i++)
//	{
//		RGB[i].r = RGB_SET.r;
//		RGB[i].g = RGB_SET.g;
//		RGB[i].b = RGB_SET.b;
//	}
//	RGB_SET.set_en = 1;	
//}

//void User_Ws2812_SetGreen(void)
//{
//	RGB_SET.r = 0;
//	RGB_SET.g = 255;
//	RGB_SET.b = 0;
//	for(uint8_t i=0;i<_RGB_NUM;i++)
//	{
//		RGB[i].r = RGB_SET.r;
//		RGB[i].g = RGB_SET.g;
//		RGB[i].b = RGB_SET.b;
//	}
//	RGB_SET.set_en = 1;	
//}

//void User_Ws2812_SetBlue(void)
//{
//	RGB_SET.r = 0;
//	RGB_SET.g = 0;
//	RGB_SET.b = 255;
//	for(uint8_t i=0;i<_RGB_NUM;i++)
//	{
//		RGB[i].r = RGB_SET.r;
//		RGB[i].g = RGB_SET.g;
//		RGB[i].b = RGB_SET.b;
//	}
//	RGB_SET.set_en = 1;	
//}

//void User_Ws2812_SetDuck(void)
//{
//	RGB_SET.r = 0;
//	RGB_SET.g = 0;
//	RGB_SET.b = 0;
//	for(uint8_t i=0;i<_RGB_NUM;i++)
//	{
//		RGB[i].r = RGB_SET.r;
//		RGB[i].g = RGB_SET.g;
//		RGB[i].b = RGB_SET.b;
//	}
//	RGB_SET.set_en = 1;	
//}



//void User_Ws2812_PowerUpShow(void)
//{
//	static uint8_t power_up_ok = 0;
//	static uint8_t rgb_num_cnt = 0;
//	static uint8_t state = 0;
//	static uint8_t time_cnt = 0;
//	static uint8_t turn_cnt = 0;
//	
//	if(power_up_ok == 0)
//	{
//		switch(state)
//		{
//			case 0:
//			{
//				RGB[rgb_num_cnt].r = 255;
//				RGB[rgb_num_cnt].g = 0;
//				RGB[rgb_num_cnt].b = 0;
//				
//				rgb_num_cnt++;
//				if(rgb_num_cnt > 1)
//					RGB[rgb_num_cnt-2].r = 0;
//				if(rgb_num_cnt == _RGB_NUM)
//				{
//					rgb_num_cnt = 0;
//					state++;		
//				}
//								
//			}break;
//			case 1:
//			{
//				RGB[rgb_num_cnt].r = 0;
//				RGB[rgb_num_cnt].g = 255;
//				RGB[rgb_num_cnt].b = 0;
//				
//				rgb_num_cnt++;
//				if(rgb_num_cnt > 1)
//					RGB[rgb_num_cnt-2].g = 0;
//				if(rgb_num_cnt == _RGB_NUM)
//				{
//					rgb_num_cnt = 0;
//					state++;		
//				}	
//			}break;
//			case 2:
//			{
//				RGB[rgb_num_cnt].r = 0;
//				RGB[rgb_num_cnt].g = 0;
//				RGB[rgb_num_cnt].b = 255;
//				
//				rgb_num_cnt++;
//				if(rgb_num_cnt > 1)
//					RGB[rgb_num_cnt-2].b = 0;
//				if(rgb_num_cnt == _RGB_NUM)
//				{
//					rgb_num_cnt = 0;					
//					
//					if(turn_cnt++ == 1)
//					{
//						for(uint8_t i=0;i<_RGB_NUM;i++)
//						{
//							RGB[i].r = 255;
//							RGB[i].g = 0;
//							RGB[i].b = 0;
//						}
//						state++;
//					}				
//					else
//						state = 0;	
//				}	
//			}break;
//			case 3:
//			{				
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = 0;
//						RGB[i].g = 255;
//						RGB[i].b = 0;
//					}
//					time_cnt = 0;
//					state++;
//				}
//			}break;
//			case 4:
//			{
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = 0;
//						RGB[i].g = 0;
//						RGB[i].b = 255;
//					}
//					time_cnt = 0;
//					state++;
//				}
//			}break;
//			case 5:
//			{
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = 255;
//						RGB[i].g = 255;
//						RGB[i].b = 0;
//					}
//					time_cnt = 0;
//					state++;
//				}
//			}break;
//			case 6:
//			{
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = 255;
//						RGB[i].g = 0;
//						RGB[i].b = 255;
//					}
//					time_cnt = 0;
//					state++;
//				}
//			}break;
//			case 7:
//			{
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = 0;
//						RGB[i].g = 255;
//						RGB[i].b = 255;
//					}
//					time_cnt = 0;
//					state++;
//				}
//			}break;
//			case 8:
//			{
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = 255;
//						RGB[i].g = 255;
//						RGB[i].b = 255;
//					}
//					time_cnt = 0;
//					state++;
//				}
//			}break;	
//			case 9:
//			{
//				if(time_cnt++ == 10)
//				{
//					for(uint8_t i=0;i<_RGB_NUM;i++)
//					{
//						RGB[i].r = RGB_SET.r;
//						RGB[i].g = RGB_SET.g;
//						RGB[i].b = RGB_SET.b;
//					}
//					time_cnt = 0;
//					state = 0;
//					rgb_num_cnt = 0;
//					turn_cnt = 0;
//					power_up_ok = 1;
//				}
//			}break;			
//			default:break;			
//		}
//		RGB_SET.set_en = 1;
//	}
//	else
//		return;
//}

