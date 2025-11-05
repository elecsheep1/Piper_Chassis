#ifndef __CAN_BSP_H
#define __CAN_BSP_H

#include "stm32f1xx_hal.h"

void CAN_Init(CAN_HandleTypeDef *hcan);
uint8_t CAN_SendData(CAN_HandleTypeDef *hcan,uint8_t *pData,uint16_t ID,uint8_t len);

#endif /* __CAN_BSP_H */