#ifndef __IIC_BSP_H
#define __IIC_BSP_H

#include "stm32f1xx_hal.h"
#include "main.h"

#define _IIC_SCL_H	    HAL_GPIO_WritePin(IIC_SCL_GPIO_Port, IIC_SCL_Pin, GPIO_PIN_SET)
#define _IIC_SCL_L	    HAL_GPIO_WritePin(IIC_SCL_GPIO_Port, IIC_SCL_Pin, GPIO_PIN_RESET)
#define _IIC_SDA_H	    HAL_GPIO_WritePin(IIC_SDA_GPIO_Port, IIC_SDA_Pin, GPIO_PIN_SET)
#define _IIC_SDA_L	    HAL_GPIO_WritePin(IIC_SDA_GPIO_Port, IIC_SDA_Pin, GPIO_PIN_RESET)
#define _IIC_READ_SDA	HAL_GPIO_ReadPin(IIC_SDA_GPIO_Port, IIC_SDA_Pin)

void IIC_Soft_Init();
void IIC_Soft_Config_Sda_Input();
void IIC_Soft_Config_Sda_Output();
void IIC_Soft_Start();
void IIC_Soft_Stop();
uint8_t IIC_Soft_WaitAcK();
void IIC_Soft_Ack();
void IIC_Soft_NAck();
void IIC_Soft_SendByte(uint8_t txd);
uint8_t IIC_Soft_ReadByte(uint8_t ack);
#endif /* __SIMULATE_IIC_BSP_H */