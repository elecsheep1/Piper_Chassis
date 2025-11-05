#include "comm_handle.h"
#include "stdio.h"
#include "string.h"

/*BSP*/
#include "uart_bsp.h"
/*CHASSIS*/
#include "user_imu.h"




Tx_packet IMU_packet;
void comm_imudata_send(USART_IMU_TYPEDEF* IMU)
{
	IMU_packet.tx_c_8_f.data_float[0] = IMU->angx;
	IMU_packet.tx_c_8_f.data_float[1] = IMU->angy;
	IMU_packet.tx_c_8_f.data_float[2] = IMU->angz;
	IMU_packet.tx_c_8_f.data_float[3] = IMU->gyrox;
	IMU_packet.tx_c_8_f.data_float[4] = IMU->gyroy;
	IMU_packet.tx_c_8_f.data_float[5] = IMU->gyroz;
	IMU_packet.tx_c_8_f.data_float[6] = IMU->accx;
	IMU_packet.tx_c_8_f.data_float[7] = IMU->accy;
	IMU_packet.tx_c_8_f.data_float[8] = IMU->accz;
	IMU_packet.tx_buffer[0] = '?';
	IMU_packet.tx_buffer[1] = '!';
	memcpy(&IMU_packet.tx_buffer[2] , &IMU_packet.tx_c_8_f.data_uint8, 36);
	IMU_packet.tx_buffer[38] = '!';
	UART_NonBlockingSend(IMU_packet.tx_buffer,39);
}