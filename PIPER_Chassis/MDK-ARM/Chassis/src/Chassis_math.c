#include "Chassis_math.h"

/*********************************************************************************
 *@  name      : Step_Length_Limit_PID(float input, float last_output, float step)
 *@  function  : 限步长输出
 *@  input     : 输入值 上一次输出值 步长
 *@  output    : 当前输出值
 *********************************************************************************/
float Step_Length_Limit_PID(float input, float last_output, float step)
{
    float output = 0;
    if (input > last_output + step)
    {
        output = last_output + step;
    }
    else if (input < last_output - step)
    {
        output = last_output - step;
    }
    else
        output = input;
    return output;
}