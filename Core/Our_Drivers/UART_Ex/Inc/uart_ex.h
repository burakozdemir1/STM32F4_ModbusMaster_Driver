/*
 * uart_ex.h
 *
 *  Created on: Jan 11, 2026
 *      Author: burak
 */

#ifndef OUR_DRIVERS_UART_EX_INC_UART_EX_H_
#define OUR_DRIVERS_UART_EX_INC_UART_EX_H_

#include "main.h"
#include "ring_buffer.h"

#define	UART_TX_INT		1 << 7	// tx interrupt aktif mi değil mi diye bakmak için(control registerındaki interrupt biti)
#define	UART_TX_EMPTY	1 << 7	//tx registerının boş olup olmadığını kotnrol etmek için(status registerındaki bit)



typedef struct
{
	UART_HandleTypeDef *huart; 	// huart1,2 vs yerine kendi uartımızı kullanmak için
	Ring_Buffer_t	*ringBufferIn;		// gelen verileri tutmak için
	Ring_Buffer_t	*ringBufferOut;		// gönderilecek verileri tutmak için
}Uart_Comm_t;

void UARTx_Initialization(Uart_Comm_t *uart); // hangi uart ile çalışacağımızı ve buffer ı hazırlayacak
void UARTx_Write_Single_Char(Uart_Comm_t *uart, char ch); // uart ile tek karakterli char ı gönderecek
void UARTx_Write_String(Uart_Comm_t *uart, char *str); // string göndermek için





#endif /* OUR_DRIVERS_UART_EX_INC_UART_EX_H_ */
