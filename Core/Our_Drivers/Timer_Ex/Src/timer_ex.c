/*
 * timer_ex.c
 *
 *  Created on: Jan 12, 2026
 *      Author:  Burak Ozdemir
 */

#include "timer_ex.h"

extern uint32_t msTick;

void Tick_Timer_Initialization(Tick_Timer_t *time,uint32_t intervalMs)
{
	Tick_Timer_Set_Time(time,intervalMs);
}
void Tick_Timer_Set_Time(Tick_Timer_t *time,uint32_t intervalMs)
{
	time->activated = true ;	// çalışmaya başladığını bildiriyor
	time->interval  = intervalMs;
	time->startTick = msTick;	//başlangıç değeri her 1 ms de bir timer interrpt ta artan değer

}
void Tick_Timer_Stop_Time(Tick_Timer_t *time)
{
	time->activated = false ; //
}
bool Tick_Timer_Check_Elapsed_Time(Tick_Timer_t *time)
{
	/*
	 senin bir baş değerin var ve o an ki  süre değerin var.
	 geçen süreyi, o an ki değerden baş değerini çıkarttığında bulursun.
	 */

	uint32_t currentTick; // o an ki zaman değerini almak için

	if(time->activated)	// time aktif mi kontrol et
	{
		currentTick = msTick; // o an ki değeri çeker

		if(time->startTick <= currentTick)
		{
			if(currentTick - time->startTick >= time->interval) // süre dolduğunda buraya girer
			{
				time -> activated = false; // süre dolduğu için timer ı durdur
				return true;	// girilen zaman değeri başarıyla doldu
			}
		}
		else	// demek ki negatif çalışıyoruz burada
		{
			if((0xFFFFFFFF - (time->startTick - currentTick)) >= time->interval) // 32 bit old. için 0xFFFFFFFF
			{
				time -> activated = false;
				return true;
			}
		}


	}
	return false;	// eğer time aktif değilse false döner
}










