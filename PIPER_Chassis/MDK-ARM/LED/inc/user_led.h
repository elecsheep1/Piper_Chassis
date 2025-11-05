#ifndef _user_led_h
#define _user_led_h

#include "main.h"


#define _LED_TASK_TIME 10 //20ms
#define _RGB_NUM 12 //

#define LED_R 0
#define LED_G 1
#define LED_P 2


#define LED_R_ON 		HAL_GPIO_WritePin(LED_R_GPIO_Port, LED_R_Pin, GPIO_PIN_RESET)
#define LED_R_OFF		HAL_GPIO_WritePin(LED_R_GPIO_Port, LED_R_Pin, GPIO_PIN_SET)

#define LED_G_ON 		HAL_GPIO_WritePin(LED_G_GPIO_Port, LED_G_Pin, GPIO_PIN_RESET)
#define LED_G_OFF		HAL_GPIO_WritePin(LED_G_GPIO_Port, LED_G_Pin, GPIO_PIN_SET)

#define LED_B_ON 		HAL_GPIO_WritePin(LED_B_GPIO_Port, LED_B_Pin, GPIO_PIN_RESET)
#define LED_B_OFF		HAL_GPIO_WritePin(LED_B_GPIO_Port, LED_B_Pin, GPIO_PIN_SET)

#define BUZ_ON 		HAL_GPIO_WritePin(U1_TX_BUZ_GPIO_Port, U1_TX_BUZ_Pin, GPIO_PIN_SET)
#define BUZ_OFF		HAL_GPIO_WritePin(U1_TX_BUZ_GPIO_Port, U1_TX_BUZ_Pin, GPIO_PIN_RESET)

#define LASER_ON 		HAL_GPIO_WritePin(LASER_TRIG_GPIO_Port, LASER_TRIG_Pin, GPIO_PIN_SET)
#define LASER_OFF		HAL_GPIO_WritePin(LASER_TRIG_GPIO_Port, LASER_TRIG_Pin, GPIO_PIN_RESET)


typedef enum
{
	RGB_DUCK,
	RGB_RED,
	RGB_GREEN,
	RGB_BLUE,
	RGB_PINK,
	RGB_YELLOW,
	RGB_WHITE
}RGB_COLOR;



typedef struct
{
	uint8_t flash_freq;
	uint8_t flash_time;
	uint8_t flash_en;
	
	uint16_t task_cnt;
	uint8_t remain_time;
	uint8_t on_cnt;

}LED_TYPEDEF;
extern LED_TYPEDEF LED[3];

typedef struct
{
	uint32_t grb;	
	uint8_t send_busy;
}LEDA_TYPEDEF;
extern LEDA_TYPEDEF LEDA;

typedef struct
{
	int16_t remain_ms;
}BUZ_TYPEDEF;
extern BUZ_TYPEDEF BUZ;

typedef struct
{
	int16_t shoot_ms;
	uint8_t shoot;
	uint8_t rev;
	uint16_t rev_cnt;
	
}LASER_TYPEDEF;
extern LASER_TYPEDEF LASER;

//存储一个转化后的RGB2进制数  共24bits
typedef struct 
{
  uint8_t r;                 //绿色  0-255
  uint8_t g;                 //红色 0-255
  uint8_t b;                 //蓝色0-255
}RGB_TYPEDEF;
extern RGB_TYPEDEF RGB[_RGB_NUM];

typedef struct 
{
  uint8_t r;                 //绿色  0-255
  uint8_t g;                 //红色 0-255
  uint8_t b;                 //蓝色0-255
	
	uint8_t set_en;
}RGB_SET_TYPEDEF;
extern RGB_SET_TYPEDEF RGB_SET;

void User_LedInit(void);
void User_LedShow(void);
void User_BuzSound(void);
void User_LedShowSet(uint8_t rgb,uint8_t freq,uint8_t time,uint8_t en);
void User_Ws2812_Send(void);
void User_Ws2812_PowerUpShow(void);
void User_Ws2812_SetRed(void);
void User_Ws2812_SetGreen(void);
void User_Ws2812_SetBlue(void);
void User_Ws2812_SetDuck(void);
void User_LaserShootCheck(void);
void User_LaserShootSet(uint16_t ms);

#endif










