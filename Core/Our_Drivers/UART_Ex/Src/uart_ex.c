/*
 * uart_ex.c
 *
 *  Created on: Jan 11, 2026
 *      Author: Burak Ozdemir
 */
#include "main.h"
#include "uart_ex.h"

Ring_Buffer_t *usart2In;	// alınacak veriler
Ring_Buffer_t *usart2Out; // gönderilecek veriler


void UARTx_Initialization(Uart_Comm_t *uart)
{
	if(uart -> huart == &huart1)
	{
		usart2In  = uart->ringBufferIn;
		usart2Out = uart->ringBufferOut;
	}
}
void UARTx_Write_Single_Char(Uart_Comm_t *uart, char ch)
{
	if(Ring_Buffer_Is_Fully(uart->ringBufferOut)) // ringBufferOut dolu ise yani sen veri göndereceksin ama doluysa içi önce bunu boşalt
	{
		if(!(uart->huart->Instance->CR1 & UART_TX_INT)) // interrupt aktif mi değil mi diye bak, veri gönderiliyor mu yani eğer aktif bir intr. yoksa buraya gir
		{
			HAL_UART_Transmit_IT(&huart1, (uint8_t *)Ring_Buffer_Subtract(uart->ringBufferOut), 1); // Ring_Buffer_Subtract buffer dan bir tane veri çıkar dedik
		}
		while(Ring_Buffer_Is_Fully(uart->ringBufferOut)); // boşalana kadar bekle
	}
	Ring_Buffer_Add(uart->ringBufferOut, ch);
}
void UARTx_Write_String(Uart_Comm_t *uart, char *str)
{
	int check;
	char *ptr;
	ptr = str; // str nin adresini ptr a verip bu ptr üzerinden işlemler yapılacak

	while(*ptr)
	{
		UARTx_Write_Single_Char(uart,*ptr);
		ptr++;
	}
	if(!(uart->huart->Instance->CR1 & UART_TX_INT)) // interrupt aktif değilse
	{
		check = Ring_Buffer_Subtract(uart->ringBufferOut);
		if(check > -1) // -1 den büyükse demek ki veri var
		{
			uart->huart->Instance->DR = (uint8_t) (check & 0xFF);
			__HAL_UART_ENABLE_IT(uart->huart,UART_IT_TXE);
		}
	}



}

















