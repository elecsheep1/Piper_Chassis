#ifndef __UART_BSP_H
#define __UART_BSP_H

#include "stm32f1xx_hal.h"
#include "main.h"

#define DMA_TX_BUFFER_SIZE 512
#define DMA_RX_BUFFER_SIZE 512
#define DMA_FRAME_MAX_LEN  256

typedef struct 
{
    uint8_t tx_buffer[DMA_TX_BUFFER_SIZE];   // DMA发送缓冲区
    uint8_t rx_buffer[DMA_RX_BUFFER_SIZE];   // DMA接收缓冲区
    uint8_t frame_buffer[DMA_FRAME_MAX_LEN]; // 完整帧数据缓冲区
    volatile uint16_t frame_length;        // 完整帧数据长度
    volatile uint8_t frame_ready;          // 帧接收完成标志
    uint16_t error_count;                  // 错误计数
    uint8_t init_ok;                       // 初始化完成标志
		uint8_t tx_busy;                       // 发送繁忙标志
}dam_uart_t;

extern dam_uart_t dma_uart;

void DMA_Varlen_Init();
void DMA_Varlen_IRQHandler();
static void DAM_Varlen_ProcessFrame();
HAL_StatusTypeDef UART_NonBlockingSend(uint8_t *data, uint16_t len);
#endif /* __UART_BSP_H */