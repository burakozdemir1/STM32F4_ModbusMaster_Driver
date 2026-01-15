/*
 * ring_buffer.c
 *
 *  Created on: Jan 11, 2026
 *      Author: Burak Ozdemir
 */


#include "ring_buffer.h"


void Ring_Buffer_Initialization(Ring_Buffer_t *pRingBuffer, uint8_t *buffer, uint16_t length)
{
	pRingBuffer->writePoint = 	0;
	pRingBuffer->readPoint  = 	0;
	pRingBuffer->pBuffer 	=	buffer;
	pRingBuffer->length		=	length;


}
bool Ring_Buffer_Is_Empty(Ring_Buffer_t *pRingBuffer)
{
	return (pRingBuffer->readPoint == pRingBuffer->writePoint) ? true : false; // wp ile rd eşitse demek ki buffer boş
}
bool Ring_Buffer_Is_Fully(Ring_Buffer_t *pRingBuffer)
{
	int div = (pRingBuffer->writePoint - pRingBuffer->readPoint);

	if(div < 0)
		div = pRingBuffer->length + div;

	return (div == (pRingBuffer->length - 1)) ? true : false;
}

bool Ring_Buffer_Add(Ring_Buffer_t *pRingBuffer, unsigned char ch)
{
	bool retval = false;

	if(!Ring_Buffer_Is_Fully(pRingBuffer))	// buffer dolu değilse yapılacaklar. eğer buffer doluysa yazamayız bir şey, önce bunu kontrol et
	{
		pRingBuffer->pBuffer[pRingBuffer->writePoint] = ch; // writePoint 0(bu örnek bir değer) ise ilk kısma ch örn. x karakterini yazar yani 0.indekse
		pRingBuffer->writePoint++;	// 0. kısma yazdı üstte artık bir sonraki indekse geçmesi lazım onun için arttırdık

		if(pRingBuffer->writePoint == pRingBuffer->length)	// eğer buffer ın sonuna ulaşıldıysa
			pRingBuffer->writePoint = 0;	// 0. indekse yazsın diye

		retval = true; // buraya kadar geldiyse demek ki başarılı
	}

	return retval;
}

int  Ring_Buffer_Subtract(Ring_Buffer_t *pRingBuffer)
{
	int ch = -1;	// -1 hata kodudur gömülüde

	if(!Ring_Buffer_Is_Empty(pRingBuffer))		// buffer için boş mu diye kontrol et. eğer boş değilse yani doluysa gir buraya
	{
		ch = pRingBuffer->pBuffer[pRingBuffer->readPoint]; // örn. 0. okuma indeksine karşılık gelen karakter ch ye aktarılır ch çeker yani okur
		pRingBuffer->readPoint++;	// bir sonraki indeksi okumak için arttırırız

		if(pRingBuffer->readPoint == pRingBuffer->length)	// eğer son indekse ulaşıldıysa readPoint en başa döner
			pRingBuffer->readPoint = 0;
	}

	return ch;
}


void Ring_Buffer_Clear(Ring_Buffer_t *pRingBuffer)
{
	pRingBuffer->writePoint = 0 ; // yazma ve okuma başlangıç noktalarını 0. indekse eşitleyip
	pRingBuffer->readPoint  = 0 ; // not: hatırla writePoint ile readPoint eşitse buffer boş diyorduk
}








