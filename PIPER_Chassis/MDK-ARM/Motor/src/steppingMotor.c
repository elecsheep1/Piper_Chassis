#include "steppingMotor.h"
#include "user_math.h"

stepmotorState stepmotorstate[4];//
stepmotorPara stepmotorparainit;

USER_STEP_MOTOR_SET_TYPE STEP_MOTOR_SET;
 
extern CAN_HandleTypeDef hcan;

CAN_TxHeaderTypeDef TxMessage;

#define _CHASS_HCAN hcan
/*********************************************
CAN1滤波器设置
**********************************************/
void User_CanFilterInit(void)
{
	CAN_FilterTypeDef  sFilterConfig;
	
	/* Configure the CAN Filter */
  sFilterConfig.FilterBank = 0;
  sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
  sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
  sFilterConfig.FilterIdHigh = 0x0000;
  sFilterConfig.FilterIdLow = 0x0000;
  sFilterConfig.FilterMaskIdHigh = 0x0000;
  sFilterConfig.FilterMaskIdLow = 0x0000;
  sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;//映射到FIFO0/1
  sFilterConfig.FilterActivation = ENABLE;
  sFilterConfig.SlaveStartFilterBank = 0;//只有一个can的芯片该参数无意义 
  if (HAL_CAN_ConfigFilter(&_CHASS_HCAN, &sFilterConfig) != HAL_OK)
  {
    /* Filter configuration Error */
    Error_Handler();
  }
	
  /* Start the CAN peripheral */
  if (HAL_CAN_Start(&_CHASS_HCAN) != HAL_OK)
  {
    /* Start Error */
    Error_Handler();
  }
  /* Activate CAN RX notification */
	if (HAL_CAN_ActivateNotification(&_CHASS_HCAN, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
  {
    /* Notification Error */
    Error_Handler();
  }
}

uint8_t SteppingMotor_CAN_Send_Data(CAN_HandleTypeDef* hcan, uint8_t *pData, uint16_t ID, uint16_t Len)
{
	HAL_StatusTypeDef HAL_RetVal = HAL_ERROR;
	uint8_t FreeTxNum = 0;
	
	TxMessage.IDE = CAN_ID_STD;  //标准帧,CAN_ID_EXT扩展帧;
	TxMessage.RTR = CAN_RTR_DATA;  //数据帧,CAN_RTR_REMOTE遥控帧
	TxMessage.StdId = ID;
	TxMessage.DLC = Len;
	
	FreeTxNum = HAL_CAN_GetTxMailboxesFreeLevel(hcan);	
		
	while(FreeTxNum==0)  //等待空邮箱
	{
		FreeTxNum = HAL_CAN_GetTxMailboxesFreeLevel(hcan);
	}
	
//	HAL_Delay(1); //没有延时很有可能会发送失败
	
	uint32_t tx_mailbox = CAN_TX_MAILBOX0;
	HAL_RetVal = HAL_CAN_AddTxMessage(hcan,&TxMessage,pData,&tx_mailbox);
	
	if(HAL_RetVal!=HAL_OK)
	{
		return 2;
	}
	
	return 0;
}
/**************************设置函数********************************/
/*
通讯地址6060H=1 PP(轮廓位置模式)
通讯地址6060H=3 PV(轮廓速度模式)
通讯地址6060H=6 HM(回原点模式)
通讯地址6060H=4 PT(力矩模式)
*/
void switchMode(uint8_t id, uint8_t modeid)
{
	uint8_t mode;
	switch(modeid)
	{
		case POSMODE:
			mode = 1;//位置
		break;
		case SPDMODE:
			mode = 3;//速度
		break;
	}
	uint8_t txdata[8] = {0};
	txdata[0] = 0x2F; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = 0x6060; // 模式控制变量索引
	txdata[3] = 0x00; // 子索引
	txdata[4] = mode; // 模式
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(10);
}
//单位r/s^2 		范围 0---1073741(1073741/4000)
  void setAcceleration(uint8_t id, float acceleration)
{
	if(acceleration > 1073741) acceleration = 1073741;
	uint8_t txdata[8] = {0};
	txdata[0] = 0x23; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = ObjectDictionary_ACC; // 加速度索引
	txdata[3] = 0x00; // 子索引
	uint32_t acceleration_Pulse = (uint32_t)(acceleration * 4000.0);
	*(uint32_t *)&txdata[4] = acceleration_Pulse; // 加速度值
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(10);
}
//单位r/s^2			范围 0---1073741(4294967295/4000)
void setDeceleration(uint8_t id, float deceleration)
{
	if(deceleration > 1073741) deceleration = 1073741;
	uint8_t txdata[8] = {0};
	txdata[0] = 0x23; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = ObjectDictionary_DEC; // 减速度索引
	txdata[3] = 0x00; // 子索引
	uint32_t deceleration_Pulse = (uint32_t)(deceleration * 4000.0);
	*(uint32_t *)&txdata[4] = deceleration_Pulse; // 减速度值
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(10);
}

//单位r/s		范围(-536870 -- 536870)
void setMaxSpeed(uint8_t id, float maxSpeed)
{
	if(maxSpeed > 536870) maxSpeed = 536870;
	else if(maxSpeed < -536870) maxSpeed = -536870;
	uint8_t txdata[8] = {0};
	txdata[0] = 0x23; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = ObjectDictionary_MAX_SPEED; // 最大速度索引
	txdata[3] = 0x00; // 子索引
	int32_t maxSpeed_Pulse = (int32_t)(maxSpeed * 4000.0);
	*(int32_t *)&txdata[4] = maxSpeed_Pulse; // 最大速度值
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(10);
}

//角度°		范围(-536870 -- 536870)
void setTargetPosition(uint8_t id, float targetPos)
{
	if(targetPos > 536870) targetPos = 536870;
	else if(targetPos < -536870) targetPos = -536870;
	uint8_t txdata[8] = {0};
	txdata[0] = 0x23; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = ObjectDictionary_TARGET_POS; // 目标位置索引
	txdata[3] = 0x00; // 子索引
	int32_t targetPos_Pulse = (int32_t)(targetPos * 11.111111111111111);
	*(int32_t *)&txdata[4] = targetPos_Pulse; // 目标位置值
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(1);
}

//23 FF 60 00 40 1F 00 00
//单位r/s		范围(-536870 -- 536870)
void setTargetSpdition(uint8_t id, float targetSpd)
{
	if(targetSpd > 536870) targetSpd = 536870;
	else if(targetSpd < -536870) targetSpd = -536870;
	uint8_t txdata[8] = {0};
	txdata[0] = 0x23; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = ObjectDictionary_TARGET_SPD; // 目标速度索引
	txdata[3] = 0x00; // 子索引
	int32_t targetSpeed_Pulse = targetSpd * 4000;
	*(int32_t *)&txdata[4] = targetSpeed_Pulse; // 速度值
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(2);
}

void releaseOperation(uint8_t id)
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x2B; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = 0x6040; // 控制字索引
	txdata[3] = 0x00; // 子索引
	txdata[4] = 0x06; // 电机脱机
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(10);
}

void enableOperation(uint8_t id)
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x2B; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = 0x6040; // 控制字索引
	txdata[3] = 0x00; // 子索引
	txdata[4] = 0x07; // 使能锁机
//	txdata[5] = txdata[6] = txdata[7] = 0;
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(2);
}

void runOperation(uint8_t id)
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x2B; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = 0x6040; // 控制字索引
	txdata[3] = 0x00; // 子索引
	txdata[4] = 0x0F; // 绝对位置设置/速度运行
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(2);
}

void triggerPositionCommand(uint8_t id)
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x2B; // 加速SDO写命令代码
	*(int16_t *)&txdata[1] = 0x6040; // 控制字索引
	txdata[3] = 0x00; // 子索引
	txdata[4] = 0x3F; // 触发新的位置指令
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
	osDelay(1);
}

void MotorInitTask(uint8_t id, uint32_t acceleration, uint32_t deceleration, int32_t maxSpeed, int32_t targetPos)
{
	// 设置加速度
	setAcceleration(id, acceleration);
	
	// 设置减速度
	setDeceleration(id, deceleration);
	
	// 设置最大速度
	setMaxSpeed(id, maxSpeed);
	setTargetPosition(id, targetPos);
	
}


//modeid==1->位置模式；modeid==2->速度模式；
void motorParaInit(uint8_t id, uint8_t modeid)
{
	stepmotorparainit.id = id;
	releaseOperation(stepmotorparainit.id);//脱机
	enableOperation(stepmotorparainit.id);//使能锁机
	switchMode(stepmotorparainit.id, modeid);
	stepmotorparainit.maxSpeed = 20; //r/s  150000p/s
	stepmotorparainit.acceleration = 100;//r/(s^2) 1000000p/s
	stepmotorparainit.deceleration = 100;//r/(s^2) 100000p/s
	stepmotorparainit.targetPos = 0;//4000脉冲/圈
	MotorInitTask(stepmotorparainit.id,stepmotorparainit.acceleration,stepmotorparainit.deceleration,stepmotorparainit.maxSpeed,stepmotorparainit.targetPos);
}


/**************************控制函数********************************/
//范围是 (-536870 -- 536870)角度值
void MotorSetPos(uint8_t id, int32_t targetPos)
{
//	static int32_t targetPosLast = 0;
//	if(targetPosLast != targetPos)
//	{
		// 设置运行角度
		setTargetPosition(id, targetPos);
//		releaseOperation(id);
//		enableOperation(id);
		
		//清除新的位置指令+设置绝对位置运行
		runOperation(id);
		// 触发新的位置指令+立即执行
		triggerPositionCommand(id);
//	}
//	targetPosLast = targetPos;
}

//单位r/s		范围(-536870 -- 536870)
void MotorSetSpd(uint8_t id, float targetSpd)
{
//	static int32_t targetSpdLast = 0;++
//	if(targetSpdLast != targetSpd)
//	{
		// 速度限幅
	targetSpd = ((((targetSpd > 10)? 10:targetSpd) < -10)? -10:targetSpd);
		// 设置速度
		setTargetSpdition(id, targetSpd);
		//速度运行
		runOperation(id);
//	}
//	targetSpdLast = targetSpd;
}

/**************************读取状态函数********************************/
void readPos_steppingMotor(uint8_t id)//int32
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x40;//表示读取小于4byte的加速传输
	*(int16_t *)&txdata[1] = ObjectDictionary_POS;//位置的索引
	txdata[3] = 0x00;//子索引
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
}

void readSpd_steppingMotor(uint8_t id)//int32
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x40;//表示读取小于4byte的加速传输
	*(int16_t *)&txdata[1] = ObjectDictionary_SPD;//速度的索引
	txdata[3] = 0x00;//子索引
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
}

void readCur_steppingMotor(uint8_t id)//int16
{
	uint8_t txdata[8] = {0};
	txdata[0] = 0x40;//表示读取小于4byte的加速传输
	*(int16_t *)&txdata[1] = ObjectDictionary_CUR;//电流的索引
	txdata[3] = 0x00;//子索引
	uint16_t sendid = master_ID + id;
	SteppingMotor_CAN_Send_Data(&hcan, txdata, sendid, 8);
}

//中断回调调用
void steppingMotor_Feedback(uint32_t std_id,uint8_t* data_p)
{
	int32_t data_32;
	int16_t data_16;
	int8_t data_8;
	uint8_t id = std_id - 0x581;
	switch(data_p[0])
	{
		case 0x43:
		case 0x47:
			data_32 = *(int32_t *)&data_p[4];
			break;
		
		case 0x4b:
			data_16 = *(int16_t *)&data_p[4];
			break;
		
		case 0x4f:
			data_8 = *(int8_t *)&data_p[4];
			break;
	}
	
	data_8 = data_8;//防报警告
	uint16_t INDEX = *(int16_t *)&data_p[1];
	switch(INDEX)
	{
		case ObjectDictionary_POS:
			stepmotorstate[id].posNow = data_32;
			break;
		
		case ObjectDictionary_SPD:
			stepmotorstate[id].spdNow = data_32;
			break;
		
		case ObjectDictionary_CUR:
			stepmotorstate[id].curNow = data_16;
			break;
	}
}

void userMotorStepinit(void)
{
  User_CanFilterInit();  
	
	motorParaInit(1,2);
	  motorParaInit(2,2);
//	  motorParaInit(3,2);
//  motorParaInit(4,2);
}

void userMotorStepSetSpeed(void)
{
	STEP_MOTOR_SET.speed_m1 = LimitMax(STEP_MOTOR_SET.speed_m1,10);
	STEP_MOTOR_SET.speed_m2 = LimitMax(STEP_MOTOR_SET.speed_m2,10);
	STEP_MOTOR_SET.speed_m3 = LimitMax(STEP_MOTOR_SET.speed_m3,10);
//	STEP_MOTOR_SET.speed_m4 = LimitMax(STEP_MOTOR_SET.speed_m4,10);
	MotorSetSpd(1, STEP_MOTOR_SET.speed_m1);
	MotorSetSpd(2, STEP_MOTOR_SET.speed_m2);
	MotorSetSpd(3, STEP_MOTOR_SET.speed_m3);
//	MotorSetSpd(4, STEP_MOTOR_SET.speed_m4);
}






