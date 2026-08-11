/*
 * Timer.h
 *
 *  Created on: Oct 25, 2025
 *      Author: Hp
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "std_types.h"
#include "avr/io.h"

typedef enum{
	TIMER0_ID,
	TIMER1_ID,
	TIMER2_ID
}Timer_ID_Type;

#define TIMER_NO_CLOCK 0
#define TIMER_CLOCK_1 1
#define TIMER_CLOCK_8 2

#define TIMER01_CLOCK_64 3
#define TIMER01_CLOCK_256 4
#define TIMER01_CLOCK_1024 5
#define TIMER01_EXTERNAL_FALLING 6
#define TIMER01_EXTERNAL_RISING 7

#define TIMER2_CLOCK_32 3
#define TIMER2_CLOCK_64 4
#define TIMER2_CLOCK_128 5
#define TIMER2_CLOCK_256 6
#define TIMER2_CLOCK_1024 7

typedef uint8 Timer_ClockType;

typedef enum{
	TIMER_NORMAL_MODE,
	TIMER_COMPARE_MODE
}Timer_ModeType;

typedef struct
{
	uint16 timer_InitialValue;
	uint16 timer_compare_MatchValue;     /*it will be used in compare mode only*/
	Timer_ID_Type  timer_ID;
	Timer_ClockType timer_clock;
	Timer_ModeType timer_mode;
}Timer_ConfigType;

void Timer_init(const Timer_ConfigType * Config_Ptr);

void Timer_deInit(Timer_ID_Type timer_type);

void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID );

#endif /* TIMER_H_ */
