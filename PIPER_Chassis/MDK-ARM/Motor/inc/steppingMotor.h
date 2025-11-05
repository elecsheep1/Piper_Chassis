#ifndef __STEPPINGMOTOR_H
#define __STEPPINGMOTOR_H
#include "main.h"
#include "can.h"
#include "cmsis_os.h"


//4000脉冲/圈 

#define master_ID 0x600
#define slave_ID 0x580

#define ObjectDictionary_POS 0x6064	//实际位置
#define ObjectDictionary_SPD 0x606C //实际速度
#define ObjectDictionary_CUR 0x6078 //实际电流

#define ObjectDictionary_ACC 0x6083 // 加速度
#define ObjectDictionary_DEC 0x6084 // 减速度
#define ObjectDictionary_MAX_SPEED 0x6081 // 最大速度

#define ObjectDictionary_TARGET_POS 0x607A // 目标位置
#define ObjectDictionary_TARGET_SPD 0x60FF // 目标位置

#define ObjectDictionary_CONTROL 0x6040 // 控制字
#define ObjectDictionary_STATUS 0x6041 // 状态字

#define POSMODE 1
#define SPDMODE 2

typedef struct
{
	int32_t posNow;
	int32_t spdNow;
	int16_t curNow;
	int32_t posTarget;
	int32_t spdTarget;
	int16_t curTarget;
	
}stepmotorState;

typedef struct
{
	uint8_t id;
	uint32_t acceleration;
	uint32_t deceleration;
	int32_t maxSpeed;
	int32_t targetPos;
}stepmotorPara;

typedef struct
{
	float speed_m1;
	float speed_m2;
	float speed_m3;
	float speed_m4;
}USER_STEP_MOTOR_SET_TYPE;

extern stepmotorState stepmotorstate[4];//
extern stepmotorPara stepmotorparainit;
extern USER_STEP_MOTOR_SET_TYPE STEP_MOTOR_SET;

/******************外部调用函数**********************/
//初始化函数，需设定id和工作模式
void motorParaInit(uint8_t id, uint8_t modeid);

//电机控制函数
void MotorSetPos(uint8_t id, int32_t targetPos);//范围是 (-536870 -- 536870)角度值
void MotorSetSpd(uint8_t id, float targetSpd);//单位r/s	理论范围(-536870 -- 536870)
//以下为读取点击状态函数
void steppingMotor_Feedback(uint32_t std_id,uint8_t* data_p);
void readPos_steppingMotor(uint8_t id);
void readSpd_steppingMotor(uint8_t id);
void readCur_steppingMotor(uint8_t id);
void userMotorStepinit(void);

void userMotorStepSetSpeed(void);


#endif
