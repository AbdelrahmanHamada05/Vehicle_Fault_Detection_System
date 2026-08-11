 /******************************************************************************
 *
 * Module: Timer0 PWM Mode
 *
 * File Name: pwm.c
 *
 * Description: source file for the PWM Mode in Timer0 driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/
#include "pwm.h"
#include <avr\io.h>
void PWM_Timer0_Start(uint8 duty_cycle){

	/* Configure OC0 as an OUTPUT*/
	GPIO_setupPinDirection(OC0_PORT, OC0_PIN, PIN_OUTPUT);
	TCNT0 = 0;
	/* Configure PWM for Timer0
	 * 1. Fast PWM mode FOC0=0
	 * 2. Fast PWM Mode WGM01=1 WGM00=1
	 * 3. Non-inverted mode COM00=0 & COM01=1
	 * 4. clock = F_CPU/1024 CS00=1 CS01=0 CS02=1
	 */
	TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << CS02) | (1 << CS00) | (1 << COM01);
	if(duty_cycle >= 100){
		OCR0 = 255;
	}
	else{
		OCR0 = (uint8)((duty_cycle * 256) / 100);
	}

}
