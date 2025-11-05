#ifndef __CHASSIS_CONTROL_H
#define __CHASSIS_CONTROL_H

#include "stm32f1xx_hal.h"
#include "Master_JoyConfig.h"

typedef struct 
{
    float Speed_v;  // Chassis linear speed
    float Speed_w;  // Chassis rotational speed
}Chassis_Speed_t;

typedef struct
{
    float Left_Wheel_Speed;   // Left wheel speed
    float Right_Wheel_Speed;  // Right wheel speed
}Motor_SpeedValue_t;

typedef struct
{
    Chassis_Speed_t Chassis_Speed;
    Motor_SpeedValue_t Motor_Speed;
}Chassis_t;

extern Chassis_t Chassis;

void Chassis_SpeedRec_Joy(joystick_t* joystick_data);
void Chassis_SpeedRec_Auto(float speed_v, float speed_w);
void Chassis_Run(Chassis_Speed_t* chassis_speed, Motor_SpeedValue_t* motor_speed);
#endif // __MASTER_RTOS_H