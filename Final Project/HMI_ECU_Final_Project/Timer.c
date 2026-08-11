#include "Timer.h"
#include <avr/interrupt.h>

/* Global variables to hold the address of the call back function in the application */
static volatile void (*g_timerCallBackPtr[3])(void) = {NULL_PTR, NULL_PTR, NULL_PTR};

void Timer_init(const Timer_ConfigType * Config_Ptr)
{
	switch(Config_Ptr -> timer_ID)
	{
		case TIMER0_ID:

			TCCR0 = Config_Ptr -> timer_clock;

			if(Config_Ptr -> timer_mode == TIMER_NORMAL_MODE)
			{
				TCCR0 |= (1 << FOC0);

				TIMSK |= (1 << TOIE0);

				TIMSK &= ~(1 << OCIE0);
			}
			else
			{
				TCCR0 |= (1 << FOC0) | (1 << WGM01);

                TIMSK |= (1 << OCIE0);

                TIMSK &= ~(1 << TOIE0);

                OCR0 = (uint8)(Config_Ptr -> timer_InitialValue & 0xFF);
			}
			TCNT0 = (uint8)(Config_Ptr -> timer_InitialValue & 0xFF);
			break;
		case TIMER1_ID:

			TCCR1A = 0x00;
			TCCR1B = Config_Ptr -> timer_clock;

			if(Config_Ptr -> timer_mode == TIMER_NORMAL_MODE)
			{
				TIMSK |= (1 << TOIE1);

				TIMSK &= ~(1 << OCIE1A);

				TIMSK &= ~(1 << OCIE1B);
			}
			else
			{
				TCCR1A |= (1 << FOC1A);

				TCCR1B |= (1 << WGM12);

				OCR1A = (uint16)(Config_Ptr -> timer_compare_MatchValue);

				TIMSK |= (1 << OCIE1A);

                TIMSK &= ~(1 << TOIE1);
			}

			TCNT1 = (uint16)(Config_Ptr -> timer_InitialValue);
			break;
		case TIMER2_ID:

			TCCR2 = Config_Ptr -> timer_clock;

			if(Config_Ptr -> timer_mode == TIMER_NORMAL_MODE)
			{
				 TIMSK |= (1 << TOIE2);

				 TIMSK &= ~(1 << OCIE2);
			}
			else
			{
				TCCR2 |= (1 << WGM21);

				OCR2 = (uint8)(Config_Ptr -> timer_compare_MatchValue & 0xFF);

				TIMSK |= (1 << OCIE2);

				TIMSK &= ~(1 << TOIE2);
			}
			TCNT2 = (uint8)(Config_Ptr -> timer_InitialValue & 0xFF);
			break;
		}

}

void Timer_deInit(Timer_ID_Type timer_type)
{
	switch(timer_type)
	{
		case TIMER0_ID:
			TCCR0 = 0x00;

			TIMSK &= ~(1 << OCIE0);
			TIMSK &= ~(1 << TOIE0);

			g_timerCallBackPtr[TIMER0_ID] = NULL_PTR;
			break;
		case TIMER1_ID:
			TCCR1A = 0x00;
			TCCR1B = 0x00;

			TIMSK &= ~(1<<TOIE1);
			TIMSK &= ~(1<<OCIE1A);
			TIMSK &= ~(1<<OCIE1B);

			g_timerCallBackPtr[TIMER1_ID] = NULL_PTR;
			break;
		case TIMER2_ID:
			TCCR2 = 0x00;

			TIMSK &= ~(1 << TOIE2);
			TIMSK &= ~(1 << OCIE2);

			g_timerCallBackPtr[TIMER2_ID] = NULL_PTR;
			break;
	}
}

void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID)
{
	if(a_timer_ID >= TIMER0_ID && a_timer_ID <= TIMER2_ID)
	{
		g_timerCallBackPtr[a_timer_ID] = a_ptr;
	}
}
/* TIMER0 - Overflow */
ISR(TIMER0_OVF_vect)
{
    if (g_timerCallBackPtr[TIMER0_ID] != NULL_PTR)
    {
    	g_timerCallBackPtr[TIMER0_ID]();
    }
}

/* TIMER0 - Compare Match */
ISR(TIMER0_COMP_vect)
{
    if (g_timerCallBackPtr[TIMER0_ID] != NULL_PTR)
    {
    	g_timerCallBackPtr[TIMER0_ID]();
    }
}

/* TIMER1 - Overflow (16-bit) */
ISR(TIMER1_OVF_vect)
{
    if (g_timerCallBackPtr[TIMER1_ID] != NULL_PTR)
    {
    	g_timerCallBackPtr[TIMER1_ID]();
    }
}

/* TIMER1 - Compare A Match (we used OCR1A for compare mode) */
ISR(TIMER1_COMPA_vect)
{
    if (g_timerCallBackPtr[TIMER1_ID] != NULL_PTR)
    {
    	g_timerCallBackPtr[TIMER1_ID]();
    }
}

/* TIMER2 - Overflow */
ISR(TIMER2_OVF_vect)
{
    if (g_timerCallBackPtr[TIMER2_ID] != NULL_PTR)
    {
    	g_timerCallBackPtr[TIMER2_ID]();
    }
}

/* TIMER2 - Compare Match */
ISR(TIMER2_COMP_vect)
{
    if (g_timerCallBackPtr[TIMER2_ID] != NULL_PTR)
    {
    	g_timerCallBackPtr[TIMER2_ID]();
    }
}
