#ifndef __CANOPEN_BSP_H
#define __CANOPEN_BSP_H

#include "stm32f1xx_hal.h"
#define SDO_WRITEEXPEDTIDE_ADDR 0x600
#define SDO_READEXPEDTIDE_ADDR 0x580

uint8_t SDO_WriteExpedited(uint8_t node_ID, uint16_t index, uint8_t subindex, uint32_t data, uint8_t data_size);
uint8_t SDO_ReadExpedited(uint8_t node_ID, uint16_t index ,uint8_t subindex);
#endif /* __CANOPEN_BSP_H */