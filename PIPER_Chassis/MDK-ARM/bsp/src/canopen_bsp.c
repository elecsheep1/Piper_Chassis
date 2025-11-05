#include "canopen_bsp.h"
#include "can.h"
#include "can_bsp.h"


//如无特殊说明，所有数据装填均为小端格式
//SDO加速写（不超过4字节）
uint8_t SDO_WriteExpedited(uint8_t node_ID, uint16_t index, uint8_t subindex, uint32_t data, uint8_t data_size)
{
    uint8_t tx_data[8];
    uint16_t cob_id = SDO_WRITEEXPEDTIDE_ADDR + node_ID;
    switch(data_size)
    {
        case 1:
            tx_data[0] = 0x2F; //命令字节,一字节数据
            tx_data[4] = (uint8_t)(data & 0xFF);
            tx_data[5] = 0;
            tx_data[6] = 0;
            tx_data[7] = 0;
            break;
        case 2:
            tx_data[0] = 0x2B; //命令字节,两字节数据
            tx_data[4] = (uint8_t)(data & 0xFF);
            tx_data[5] = (uint8_t)((data >> 8) & 0xFF);
            tx_data[6] = 0;
            tx_data[7] = 0;
            break;
        case 3:
            tx_data[0] = 0x27; //命令字节,三字节数据
            tx_data[4] = (uint8_t)(data & 0xFF);
            tx_data[5] = (uint8_t)((data >> 8) & 0xFF);
            tx_data[6] = (uint8_t)((data >> 16) & 0xFF);
            tx_data[7] = 0;
            break;
        case 4:
            tx_data[0] = 0x23; //命令字节,四字节数据
            tx_data[4] = (uint8_t)(data & 0xFF);
            tx_data[5] = (uint8_t)((data >> 8) & 0xFF);
            tx_data[6] = (uint8_t)((data >> 16) & 0xFF);
            tx_data[7] = (uint8_t)((data >> 24) & 0xFF);
            break;
    }
    tx_data[1] = (uint8_t)(index & 0xFF); //索引低字节
    tx_data[2] = (uint8_t)((index >> 8) & 0xFF); //索引高字节
    tx_data[3] = subindex; //子索引

	return CAN_SendData(&hcan, tx_data, cob_id, 8);
}


// SDO加速读
uint8_t SDO_ReadExpedited(uint8_t node_ID, uint16_t index ,uint8_t subindex)
{
    uint8_t tx_data[8];
    uint16_t cob_id = SDO_READEXPEDTIDE_ADDR + node_ID;
    tx_data[0] = 0x40; //命令字节,读命令
    tx_data[1] = (uint8_t)(index & 0xFF);
    tx_data[2] = (uint8_t)((index >> 8) & 0xFF);
    tx_data[3] = subindex;
    tx_data[4] = 0;
    tx_data[5] = 0;
    tx_data[6] = 0;
    tx_data[7] = 0;
    return CAN_SendData(&hcan, tx_data, cob_id, 8);
}

