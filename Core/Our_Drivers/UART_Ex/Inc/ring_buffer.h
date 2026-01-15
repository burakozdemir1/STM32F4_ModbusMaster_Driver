/*
 * ring_buffer.h
 *
 *  Created on: Jan 11, 2026
 *      Author: burak
 */

#ifndef OUR_DRIVERS_UART_EX_INC_RING_BUFFER_H_
#define OUR_DRIVERS_UART_EX_INC_RING_BUFFER_H_

#include "stdio.h"
#include "stdbool.h"
#include <stdint.h>

typedef struct
{
	unsigned char *pBuffer; // uarrtan gelen verileri yazaacağımız buffer
	uint32_t	   writePoint;
	uint32_t	   readPoint;
	uint16_t	   length;


}Ring_Buffer_t;


void Ring_Buffer_Initialization(Ring_Buffer_t *pRingBuffer, uint8_t *buffer, uint16_t length);
bool Ring_Buffer_Is_Empty(Ring_Buffer_t *pRingBuffer); //gelen buffer ın boş olup olmadığı kontrol edilir
bool Ring_Buffer_Is_Fully(Ring_Buffer_t *pRingBuffer); //gelen buffer dolu mu değil mi diye bakar
bool Ring_Buffer_Add(Ring_Buffer_t *pRingBuffer, unsigned char ch); // buffer a veri eklemek için
int  Ring_Buffer_Subtract(Ring_Buffer_t *pRingBuffer); // ilgili buffer daki bir veriyi çıkarıp isteyen kişiye döner
void Ring_Buffer_Clear(Ring_Buffer_t *pRingBuffer);	// master bir sorgu gönderecek ve slave den yanıtı gelecek. bundan dolayı önceki yanıtların bizim için önemi yok. öncek yanıtları temizler














#endif /* OUR_DRIVERS_UART_EX_INC_RING_BUFFER_H_ */
