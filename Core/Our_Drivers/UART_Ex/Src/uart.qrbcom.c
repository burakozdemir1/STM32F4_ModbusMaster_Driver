/*
 * uart.qrbcom.c
 *
 *  Created on: Jan 11, 2026
 *      Author: Burak Ozdemir
 */

#include "uart.qrbcom.h"

Ring_Buffer_t usart2_InRb;
uint8_t 	usart2_inRingBuff[BUFF_SIZE];

Ring_Buffer_t usart2_OutRb;
uint8_t 	usart2_outRingBuff[BUFF_SIZE];

Uart_Comm_t uartComm;
#define	PRINT_BUFFER_SIZE	256

char printBuffer[PRINT_BUFFER_SIZE];
va_list arg;


void UARTx_Cell_Comm_Initialization(void)
{
	// ring buffer başlat
	Ring_Buffer_Initialization(&usart2_InRb, usart2_inRingBuff, BUFF_SIZE);
	Ring_Buffer_Initialization(&usart2_OutRb, usart2_outRingBuff, BUFF_SIZE);

	//uart başlat
	uartComm.huart = &huart1;
	uartComm.ringBufferIn = &usart2_InRb ;
	uartComm.ringBufferOut = &usart2_OutRb;


	UARTx_Initialization(&uartComm);

	__HAL_UART_ENABLE_IT(uartComm.huart,UART_IT_RXNE);

}

int UARTx_Printf(const char *format,...)
{
	int status;

	va_start(arg,format);

	status = vsnprintf(printBuffer,PRINT_BUFFER_SIZE,format,arg);
	va_end(arg);

	UARTx_Write_String(&uartComm, printBuffer);

	return status;


}






