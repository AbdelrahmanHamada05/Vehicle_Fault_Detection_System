 /******************************************************************************
 *
 * Module: ADC
 *
 * File Name: adc.c
 *
 * Description: source file for the ADC driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/

#include "adc.h"
#include "gpio.h"
#include "common_macros.h"
#include <avr\io.h>
/* Description
 * Initializes the ADC by setting the reference voltage and prescaler
 * */
void ADC_init(const ADC_ConfigType *config)
{
	ADMUX &= 0xE0;
	ADMUX |= (config -> ref << 6);
	 ADMUX &= ~(1 << ADLAR);
	ADCSRA = (1 << ADEN) | (config -> clk);
	ADCSRA &= ~(1 << ADIE);
}
/* Description
 * Reads analog data from a specific ADC channel and converts it to digital
 * */
uint16 ADC_readChannel(uint8 ch_num)
{
	ch_num &= 0x07;
	ADMUX = (ADMUX & 0xE0) | ch_num;
	ADCSRA |= (1 << ADSC);
	while(!(ADCSRA & (1 << ADIF)));
	ADCSRA |= (1 << ADIF);
	return ADC;
}
