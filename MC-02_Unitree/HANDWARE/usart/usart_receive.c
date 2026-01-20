#include "./usart/usart_receive.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
//#include "uart_bsp.h"
#include "string.h"
#include "usart.h"


uint8_t rx_buff[SBUS_BUFLEN];
//remoter_t remoter;
subs_measure_t subs;
void sbus_frame_parse(subs_measure_t *subs, uint8_t *buff)
{

if(buff[0] == 0x0f&&buff[24] == 0)
	{
		if((buff[23]&0x08) ==0)
		{
			subs->open = 1;
			subs->Z					= (((	buff[2]  & 0x07) << 8) + 		buff[1]) - 0x400;
			subs->Y					= (((	buff[2]  & 0xf8) >> 3) + (( buff[3] & 0x3f) << 5))  -  0x400;
			subs->X				= (((	buff[3]  & 0xc0) >> 6) + (	buff[4] << 2) + ((buff[5] & 0x01) << 10)) - 0x400;
			subs->yaw					= ((((buff[5]  & 0xfe) >> 1) + ((	buff[6] & 0x0f) << 7)) -  0x400);
			subs->SA				= (((	buff[6]  & 0xf0) >> 4) + ((	buff[7] & 0x7f) << 4))  -  0x400;
			subs->SB				= (((	buff[7]  & 0x80) >> 7) + (	buff[8] << 1) + ((buff[9] & 0x03) << 9)) - 0x400;
			subs->SC				= (((	buff[9]  & 0xfc) >> 2) + ((	buff[10] & 0x1f) << 6)) - 0x400;
			subs->SD				= (((	buff[10] & 0xe0) >> 5) + (	buff[11] << 3)) - 0x161;
			subs->rotary		= (((	buff[13] & 0x07) << 8) + 		buff[12]) - 0x161;								 
			subs->idler			= (((	buff[13] & 0xf8) >> 3) + ((	buff[14] & 0x3f) << 5)) - 0x400;
		}
			else 
		{
			subs->open = 0;
		}
	}
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef * huart, uint16_t Size)
{

	if(huart->Instance == UART5)
	{

		if (Size <= SBUS_BUFLEN)
		{

			HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, SBUS_BUFLEN); // 接收完毕后重启
			sbus_frame_parse(&subs, rx_buff);

		}
		else  // 接收数据长度大于BUFF_SIZE，错误处理
		{	
			HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, SBUS_BUFLEN); // 接收完毕后重启
			memset(rx_buff, 0, SBUS_BUFLEN);							   
		}
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef * huart)
{
	if(huart->Instance == UART5)
	{
		HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, SBUS_BUFLEN); // 接收发生错误后重启
		memset(rx_buff, 0, SBUS_BUFLEN);							   // 清除接收缓存		
	}
}
void dbus_uart_init(void)
{
  // 清除空闲标志：推荐用 H7 的方式
//  __HAL_UART_CLEAR_FLAG(&huart5, UART_CLEAR_IDLEF);
//  __HAL_UART_ENABLE_IT(&huart5, UART_IT_IDLE);

//#if Remote_type
//  uart_receive_dma_no_it(&huart5, dbus_buf, DBUS_MAX_LEN);
//#else
  HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, SBUS_BUFLEN);
//#endif
}
void remote_deal(void)
{
//	printf("你好\n");
	HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rx_buff, SBUS_BUFLEN); // 接收完毕后重启
}