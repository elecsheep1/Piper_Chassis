/**
 *@ 本驱动程序通过GPIO引脚和精确延时来模拟I2C硬件控制器的时序逻辑，
    实现标准的I2C通信协议。
 *@ 1. 起始条件：SCL高电平期间，SDA从高到低跳变
    2. 数据传输：每个时钟周期传输1位数据，SCL高电平时数据必须稳定
    3. 应答机制：每字节传输后接收方在第9个时钟周期拉低SDA作为应答
    4. 停止条件：SCL高电平期间，SDA从低到高跳变
**/

#include "iic_bsp.h"
#include "timer_bsp.h"

/**
定义IIC通信中延时时间
长延时——2us
短延时——1us
若IIC通信不稳定，可尝试增加该延时
**/

#define IIC_LONG_DELAY_US    2
#define IIC_SHORT_DELAY_US   1

void IIC_Soft_Init()
{
    _IIC_SCL_H;
    _IIC_SDA_H;
}

/*设置SDA线输入*/
void IIC_Soft_Config_Sda_Input()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = IIC_SDA_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(IIC_SDA_GPIO_Port, &GPIO_InitStruct);
}

/*设置SDA线输出*/
void IIC_Soft_Config_Sda_Output()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = IIC_SDA_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(IIC_SDA_GPIO_Port, &GPIO_InitStruct);
}

//产生IIC起始信号
void IIC_Soft_Start()
{
    IIC_Soft_Config_Sda_Output();
    _IIC_SDA_H;
    _IIC_SCL_H;
    Timer_Delay_us(IIC_LONG_DELAY_US);
    _IIC_SDA_L;//起始信号：当时钟线为高，数据线由高变低
    Timer_Delay_us(IIC_LONG_DELAY_US);
    _IIC_SCL_L;//钳住I2C总线，准备发送或接收数据 
}

//产生IIC停止信号
void IIC_Soft_Stop()
{
    IIC_Soft_Config_Sda_Output();
    _IIC_SCL_L;
    _IIC_SDA_L;
    Timer_Delay_us(IIC_LONG_DELAY_US);
    _IIC_SCL_H;
    _IIC_SDA_H;//停止信号：当时钟线为高，数据线由低变高
    Timer_Delay_us(IIC_LONG_DELAY_US);
}

//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
uint8_t IIC_Soft_WaitAcK()
{
    uint8_t ucErrTime = 0;
    IIC_Soft_Config_Sda_Input();
    _IIC_SDA_H;
    Timer_Delay_us(IIC_SHORT_DELAY_US);
    _IIC_SCL_H;
    Timer_Delay_us(IIC_SHORT_DELAY_US);
    while(_IIC_READ_SDA)
    {
        ucErrTime++;
        if(ucErrTime > 250)
        {
            IIC_Soft_Stop();
            return 1;
        }
    }
    _IIC_SCL_L;
    return 0;
}

//产生ACK应答
void IIC_Soft_Ack()
{
    _IIC_SCL_L;
    IIC_Soft_Config_Sda_Output();
    _IIC_SDA_L;
    Timer_Delay_us(IIC_SHORT_DELAY_US);
    _IIC_SCL_H;
    Timer_Delay_us(IIC_SHORT_DELAY_US);
    _IIC_SCL_L;
}

//不产生ACK应答
void IIC_Soft_NAck()
{
    _IIC_SCL_L;
    IIC_Soft_Config_Sda_Output();
    _IIC_SDA_H;
    Timer_Delay_us(IIC_SHORT_DELAY_US);
    _IIC_SCL_H;
    Timer_Delay_us(IIC_SHORT_DELAY_US);
    _IIC_SCL_L;
}

//IIC发送一个字节
void IIC_Soft_SendByte(uint8_t txd)
{
    uint8_t t;
    IIC_Soft_Config_Sda_Output();
    _IIC_SCL_L;//拉低时钟开始数据传输
    for(t = 0; t < 8; t++)
    {
        if((txd & 0x80) >> 7)
            _IIC_SDA_H;
        else
            _IIC_SDA_L;
        txd <<= 1;
        Timer_Delay_us(IIC_SHORT_DELAY_US);
        _IIC_SCL_H;
        Timer_Delay_us(IIC_SHORT_DELAY_US);
        _IIC_SCL_L;
        Timer_Delay_us(IIC_SHORT_DELAY_US);
    }
}

//IIC读取一个字节
/*
ack=1时，发送ACK，ack=0，发送nACK  
*/
uint8_t IIC_Soft_ReadByte(uint8_t ack)
{
    uint8_t i, receive = 0;
    IIC_Soft_Config_Sda_Input();
    for(i = 0; i < 8; i++)
    {
        _IIC_SCL_L;
        Timer_Delay_us(IIC_SHORT_DELAY_US);
        _IIC_SCL_H;
        receive <<= 1;
        if(_IIC_READ_SDA)
            receive++;
        Timer_Delay_us(IIC_SHORT_DELAY_US);
    }
    if(!ack)
        IIC_Soft_NAck(); //发送nACK
    else
        IIC_Soft_Ack(); //发送ACK
    return receive;
}