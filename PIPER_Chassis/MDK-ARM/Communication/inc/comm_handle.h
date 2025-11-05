#ifndef __COMM_HANDLE_H
#define __COMM_HANDLE_H

#include "stm32f1xx_hal.h"
/*CHASSIS*/
#include "user_imu.h"

#define TX_BUFFER_MAX 64


typedef union __attribute__((packed))
{
	uint8_t data_uint8[48];
	int16_t data_int16[12];
} UINT8_INT16_T;

typedef union __attribute__((packed))
{
	uint8_t data_uint8[48];
	uint32_t data_uint32[12];
} UINT8_UINT32_t;

typedef union __attribute__((packed))
{
	uint8_t data_uint8[48];
	int32_t data_int32[12];
} UINT8_INT32_t;

typedef union __attribute__((packed))
{
	uint8_t data_uint8[48];
	float data_float[12];
} UINT8_FLOAT_t;


typedef struct
{
	UINT8_FLOAT_t tx_c_8_f;
	uint8_t tx_buffer[TX_BUFFER_MAX];
	uint32_t Heartbeat;
}Tx_packet;


void comm_imudata_send(USART_IMU_TYPEDEF* IMU);
#endif // __COMM_HANDLE_H