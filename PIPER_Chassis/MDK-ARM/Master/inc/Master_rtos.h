#ifndef __MASTER_RTOS_H
#define __MASTER_RTOS_H

#include "stm32f1xx_hal.h"

typedef enum
{
    MASTER_IDLE,
    MASTER_REMOTE,
    MASTER_TEST
}Basic_Status_e;

typedef struct
{
    Basic_Status_e Basic_State;
}Master_state_t;

extern Master_state_t MasterState;

void Master_Init();
void Basic_StateMachine(Basic_Status_e state);
#endif // __MASTER_RTOS_H
