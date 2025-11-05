#include "Motor_ig60ec30.h"
#include "canopen_bsp.h"

/*
WorkMode：
PP：profile position mode ----1
PV：profile velocity mdoe ----3
HM：home mode ----------------6
PT：profile torque mode ------4
*/
uint8_t setMode(uint8_t node_ID, uint8_t WorkMode)
{
    return SDO_WriteExpedited(node_ID, MODES_OF_OPERATION, 0x00, WorkMode, 1);
}

/***************************** PP *****************************/
/*EnableMotor*/
//uint8_t releaseOperation(uint8_t node_ID)
//{
//    return SDO_WriteExpedited(node_ID, CONTROLWORD, 0x00,0x06,2);
//}

