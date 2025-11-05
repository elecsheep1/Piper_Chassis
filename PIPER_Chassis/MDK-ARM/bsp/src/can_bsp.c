#include "can_bsp.h"
#include "can.h"
#include "string.h"
#include "math.h"

void CAN_Init(CAN_HandleTypeDef *hcan)
{
		CAN_FilterTypeDef  sFilterConfig;
    if(hcan->Instance == CAN1)
    {
        /*##-1- Configure the CAN1 Filter #######################################*/
        //配置过滤器
		sFilterConfig .FilterBank  = 0;   //过滤器组0
		sFilterConfig .FilterMode  = CAN_FILTERMODE_IDMASK ; //设置过滤器模式为ID掩码模式 CAN_FILTERMODE_IDLIST  CAN_FILTERMODE_IDMASK
		sFilterConfig .FilterScale = CAN_FILTERSCALE_32BIT ; //设置过滤器大小为32位
		sFilterConfig .FilterIdHigh  = 0x0000;
		sFilterConfig .FilterIdLow   = 0x0000;//设置过滤器ID为0，即不针对某个ID过滤 	
		sFilterConfig .FilterMaskIdHigh  = 0x0000;
		sFilterConfig .FilterMaskIdLow   = 0x0000;//设置过滤器掩码为0，即不对消息进行掩码处理
		sFilterConfig .FilterFIFOAssignment  = CAN_RX_FIFO0 ;//设置接收邮箱为FIFO0
		sFilterConfig .FilterActivation  = ENABLE;//使能过滤器
		sFilterConfig .SlaveStartFilterBank  = 1;//表示can1的过滤器从第一个过滤器组开始分配

    //调用函数进行配置	
	  HAL_CAN_ConfigFilter(hcan,&sFilterConfig);
    //启动CAN
    HAL_CAN_Start (hcan);		
    //启用CAN接收FIFO0的中断通知
    HAL_CAN_ActivateNotification(hcan,CAN_IT_RX_FIFO0_MSG_PENDING	);
    }

//    if(hcan->Instance == CAN2)
//    {
//        /*##-1- Configure the CAN2 Filter #######################################*/
//        //配置过滤器
//		sFilterConfig .FilterBank  = 15;   //过滤器组15
//		sFilterConfig .FilterMode  = CAN_FILTERMODE_IDMASK ; //设置过滤器模式为ID掩码模式 CAN_FILTERMODE_IDLIST  CAN_FILTERMODE_IDMASK
//		sFilterConfig .FilterScale = CAN_FILTERSCALE_32BIT ; //设置过滤器大小为32位
//		sFilterConfig .FilterIdHigh  = 0x0000;
//		sFilterConfig .FilterIdLow   = 0x0000;//设置过滤器ID为0，即不针对某个ID过滤 	
//		sFilterConfig .FilterMaskIdHigh  = 0x0000;
//		sFilterConfig .FilterMaskIdLow   = 0x0000;//设置过滤器掩码为0，即不对消息进行掩码处理
//		sFilterConfig .FilterFIFOAssignment  = CAN_RX_FIFO1 ;//设置接收邮箱为FIFO0
//		sFilterConfig .FilterActivation  = ENABLE;//使能过滤器
//		sFilterConfig .SlaveStartFilterBank  = 15;//表示can2的过滤器从第十五个过滤器组开始分配
//		//f405rgt6共有28个过滤器，这里选15涉及过滤器分区问题

//    //调用函数进行配置	
//	  HAL_CAN_ConfigFilter(hcan,&sFilterConfig);
//    //启动CAN
//    HAL_CAN_Start (hcan);		
//    //启用CAN接收FIFO0的中断通知
//    HAL_CAN_ActivateNotification(hcan,CAN_IT_RX_FIFO1_MSG_PENDING	);
//    }
}

uint8_t CAN_SendData(CAN_HandleTypeDef *hcan,uint8_t *pData,uint16_t ID,uint8_t len)
{
	HAL_StatusTypeDef HAL_RetVal = HAL_ERROR;//HAL_RetVal用于储存HAL_CAN_AddTxMessage函数的返回值，初值为HAL_ERROR
	uint32_t TxMailbox = CAN_TX_MAILBOX0;
  uint8_t FreeTxNum = 0;//用于储存can中可用邮箱数量
	CAN_TxHeaderTypeDef TxMessage;
	TxMessage .StdId  = ID;//CAN发送消息的对应ID
	TxMessage .DLC = len;//默认一帧传输长度为8字节
	TxMessage .IDE =CAN_ID_STD ;//设置标识符类型为标准标识符（11位），EXT扩展标识符（29位）
	TxMessage .RTR =CAN_RTR_DATA ;//设置远程传输请求位数据帧,REMOTE遥控帧
	//等待发送空邮箱
	while (!HAL_CAN_GetTxMailboxesFreeLevel(hcan)) // 等待空邮箱
		   FreeTxNum = HAL_CAN_GetTxMailboxesFreeLevel(hcan);
		//判断哪一个邮箱是空的
  if ((hcan->Instance->TSR & CAN_TSR_TME0) != RESET) // 检查发送邮箱状态
      TxMailbox = CAN_TX_MAILBOX0;
  else if ((hcan->Instance->TSR & CAN_TSR_TME1) != RESET)
      TxMailbox = CAN_TX_MAILBOX1;
  else if ((hcan->Instance->TSR & CAN_TSR_TME2) != RESET)
      TxMailbox = CAN_TX_MAILBOX2;
	//发送CAN消息
	HAL_RetVal = HAL_CAN_AddTxMessage (hcan,&TxMessage,pData ,(uint32_t *)TxMailbox );
	//发送失败处理
	if(HAL_RetVal != HAL_OK)
	{
		return 2;
	}
	return 0;
	
}

