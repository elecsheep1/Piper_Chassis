#include "Chassis_Control.h"
/*MASTER*/
#include "Master_JoyConfig.h"
/*MOTOR*/
#include "steppingMotor.h"
/*CHASSIS*/
#include "Chassis_math.h"

#define WHEEL_RADIUS 0.06f  // 轮子半径 (m)
#define WHEEL_BASE   0.47f   // 轮距 (m)

#define LEFT_WHEEL_ID  1
#define RIGHT_WHEEL_ID 2

#define SPEED_STEP 0.005


Chassis_t Chassis;

void Chassis_SpeedRec_Joy(joystick_t* joystick_data)
{
    #define SPEED_FACTOR 0.025f
    float mapping_v = (joystick_data->axes_lx - 127);  // -127 ~ 127
    float mapping_w = (joystick_data->axes_ry - 127);  // -127 ~ 127

    Chassis.Chassis_Speed.Speed_v = mapping_v * SPEED_FACTOR/127;  // Scale factor to convert to speed
    Chassis.Chassis_Speed.Speed_w = mapping_w * SPEED_FACTOR/127;  // Scale factor to convert to speed
}

void Chassis_SpeedRec_Auto(float speed_v, float speed_w)
{
    Chassis.Chassis_Speed.Speed_v = speed_v;
    Chassis.Chassis_Speed.Speed_w = speed_w;
}

void Chassis_Run(Chassis_Speed_t* chassis_speed, Motor_SpeedValue_t* motor_speed)
{
    // 计算线速度
    float v_left = -(chassis_speed->Speed_v - (chassis_speed->Speed_w * WHEEL_BASE / 2.0f));
    float v_right = (chassis_speed->Speed_v + (chassis_speed->Speed_w * WHEEL_BASE / 2.0f));

    // 将线速度转换为轮子转速 (r/s)
    motor_speed->Left_Wheel_Speed = Step_Length_Limit_PID((v_left / WHEEL_RADIUS),motor_speed->Left_Wheel_Speed,SPEED_STEP);
    motor_speed->Right_Wheel_Speed = Step_Length_Limit_PID((v_right / WHEEL_RADIUS),motor_speed->Right_Wheel_Speed,SPEED_STEP);
	
		MotorSetSpd(RIGHT_WHEEL_ID,motor_speed->Right_Wheel_Speed);
		osDelay(2);
    MotorSetSpd(LEFT_WHEEL_ID,motor_speed->Left_Wheel_Speed);
		osDelay(2);
		
}
