#include "uart_bsp.h"
#include "usart.h"
#include "stdio.h"
#include "string.h"

/*MASTER*/
#include "Master_JoyConfig.h"

#define _UART_COMMU_HANDLE huart4
dam_uart_t dma_uart;

/*************************************************************/
/*                    DMA不定长数据接收                       */
/*************************************************************/
void DMA_Varlen_Init()
{
    /*清空接收缓冲区*/
    memset(dma_uart.rx_buffer, 0, DMA_RX_BUFFER_SIZE);
		memset(dma_uart.tx_buffer, 0, DMA_TX_BUFFER_SIZE);
    memset(dma_uart.frame_buffer, 0, DMA_FRAME_MAX_LEN);

    /*初始化状态变量*/
    dma_uart.frame_length = 0;
    dma_uart.frame_ready = 0;
    dma_uart.error_count = 0;

    //清除IDLE标志,防止历史遗留的标志位干扰
    __HAL_UART_CLEAR_IDLEFLAG(&_UART_COMMU_HANDLE); 
    //使能IDLE中断
    __HAL_UART_ENABLE_IT(&_UART_COMMU_HANDLE, UART_IT_IDLE); 
		// 在DMA初始化中禁用传输完成中断
		__HAL_DMA_DISABLE_IT(_UART_COMMU_HANDLE.hdmarx, DMA_IT_TC);
    //开启DMA接收
    HAL_UART_Receive_DMA(&_UART_COMMU_HANDLE, dma_uart.rx_buffer, DMA_RX_BUFFER_SIZE); 

    //初始化完成标志
    dma_uart.init_ok = 1;   
}

// DMA不定长数据接收中断处理函数（在stm32f4xx_it.c中调用）
void DMA_Varlen_IRQHandler()
{
    // 检测空闲中断
    if(__HAL_UART_GET_FLAG(&_UART_COMMU_HANDLE,UART_FLAG_IDLE) != RESET)
    {
        //清楚空闲中断标志
        __HAL_UART_CLEAR_IDLEFLAG(&_UART_COMMU_HANDLE); 

        // 处理接收到的数据帧
        DAM_Varlen_ProcessFrame();
    }
}

uint16_t dma_remaining_debug;
// 处理接收到的数据帧
static void DAM_Varlen_ProcessFrame()
{
		// 获取当前DMA接收的剩余数据长度
    uint16_t dma_remaining = __HAL_DMA_GET_COUNTER(_UART_COMMU_HANDLE.hdmarx);
		dma_remaining_debug = dma_remaining;
	
    // 停止DMA（防止处理过程中数据被修改）
    HAL_UART_DMAStop(&_UART_COMMU_HANDLE);
	
    // 计算实际接收到的数据长度
    uint16_t received_length = DMA_RX_BUFFER_SIZE - dma_remaining;

    if(received_length > 0 && received_length <= DMA_FRAME_MAX_LEN)
    {
        // 将接收到的数据复制到帧缓冲区
        memcpy(dma_uart.frame_buffer, dma_uart.rx_buffer, received_length);
        /*****数据转换和处理*****/ 
				Joy_Rec_orangepi(dma_uart.frame_buffer);
        /***********************/ 
        dma_uart.frame_length = received_length;
        // 设置帧接收完成标志
        dma_uart.frame_ready = 1; 
    }
    else
    {
        // 数据长度异常，增加错误计数
        dma_uart.error_count++;
    }

    // 重启DMA接收
    HAL_UART_Receive_DMA(&_UART_COMMU_HANDLE, dma_uart.rx_buffer, DMA_RX_BUFFER_SIZE);
}



//DMA非阻塞式发送数据
HAL_StatusTypeDef UART_NonBlockingSend(uint8_t *data, uint16_t len)
{
    if(dma_uart.tx_busy)
    {
        return HAL_BUSY;
    }
    
    if(len == 0 || data == NULL)
    {
        return HAL_ERROR;
    }
    
    // 确保数据长度不超过发送缓冲区DMA
    if(len > DMA_TX_BUFFER_SIZE)
    {
        len = DMA_TX_BUFFER_SIZE;
    }
    
    // 复制数据到发送缓冲区
    memcpy(dma_uart.tx_buffer, data, len);
    
    dma_uart.tx_busy = 1;
    return HAL_UART_Transmit_DMA(&_UART_COMMU_HANDLE, dma_uart.tx_buffer, len);
}


void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == _UART_COMMU_HANDLE.Instance)
    {
        dma_uart.tx_busy = 0;
    }
}