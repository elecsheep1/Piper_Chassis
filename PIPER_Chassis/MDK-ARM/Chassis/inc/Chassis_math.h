#ifndef __CHASSIS_MATH_H
#define __CHASSIS_MATH_H

#include "stm32f1xx_hal.h"

float Step_Length_Limit_PID(float input, float last_output, float step);
#endif // __CHASSIS_MATH_H