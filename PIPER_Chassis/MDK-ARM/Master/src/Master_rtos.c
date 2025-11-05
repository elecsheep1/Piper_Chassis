#include "Master_rtos.h"
#include "cmsis_os.h"

/*BSP*/
#include "uart_bsp.h"
/*MOTOR*/
#include "steppingMotor.h"
/*CHASSIS*/
#include "Chassis_Control.h"
#include "user_imu.h"
/*COMMU*/
#include "comm_handle.h"
/*LED*/
#include "user_led.h"
/*MASTER*/
#include "Master_JoyConfig.h"

/*TEST*/
uint32_t TEST_1 = 0;
uint32_t TEST_2 = 0;
uint32_t TEST_3 = 0;



Master_state_t MasterState;


void StartMasterTask()
{
	Master_Init();
  for(;;)
  {
	Basic_StateMachine(MasterState.Basic_State);
    osDelay(1);
  }
}

void StartMotorControl()
{
  for(;;)
  {
		Chassis_Run(&Chassis.Chassis_Speed,&Chassis.Motor_Speed);
    osDelay(1);
  }
}

void StartDataHandle()
{
  for(;;)
  {
		Joy_Data_Handle();
		comm_imudata_send(&IMU1);
    osDelay(2);
  }
}


void Master_Init()
{
		__disable_irq();
		DMA_Varlen_Init();
		User_ImuInit();
		User_LedInit();
		Joy_Data_Init();
		userMotorStepinit();
		__enable_irq();
	
		osDelay(100);
}

void Basic_StateMachine(Basic_Status_e state)
{
    switch(state)
    {
        case MASTER_IDLE:
            break;
        case MASTER_REMOTE:
						Chassis_SpeedRec_Joy(&joystick_data);
            break;
        case MASTER_TEST:
						//MotorSetSpd(1,TEST_1);
						MotorSetSpd(2,TEST_2);
            break;
        default:
            break;
    }
}


