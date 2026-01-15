/*
 * timer_ex.h
 *
 *  Created on: Jan 12, 2026
 *      Author: Burak Ozdemir
 */

#ifndef OUR_DRIVERS_TIMER_EX_INC_TIMER_EX_H_
#define OUR_DRIVERS_TIMER_EX_INC_TIMER_EX_H_

/*

 bir mesaj gönderdikten sonra bir zaman başlatıalacak. başlatılan zamanın bir süresi belirtilecek.
 örn. ben şu an zaman başlatıyorum. 5 saniye geçtiğimde bana bildirim yapacak fonk. lazım.

 */

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
	uint32_t startTick;	// timer interrupt tan gelen tick leri tutarız
	uint32_t interval;	// geçen süreyi tutacak
	bool activated;		// tanımlanan objenin aktif olarak çalışıp çalışmadığını belirtir
}Tick_Timer_t;


// init
void Tick_Timer_Initialization(Tick_Timer_t *time,uint32_t intervalMs);
void Tick_Timer_Set_Time(Tick_Timer_t *time,uint32_t intervalMs);
void Tick_Timer_Stop_Time(Tick_Timer_t *time);
bool Tick_Timer_Check_Elapsed_Time(Tick_Timer_t *time); // geçen süreyi kontrol edecek süre doldu mu dolmadı mı diye






#endif /* OUR_DRIVERS_TIMER_EX_INC_TIMER_EX_H_ */
