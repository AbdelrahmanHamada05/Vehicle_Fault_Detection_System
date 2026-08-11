 /******************************************************************************
 *
 * Module: ADC
 *
 * File Name: adc.h
 *
 * Description: header file for the ADC driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/
#ifndef ADC_H_
#define ADC_H_

#include "std_types.h"

/*------------------------- Configurations ----------------------------*/
#define ADC_MAXIMUM_VALUE    1023
#define ADC_REF_VOLT_VALUE   5

typedef enum{
	ADC_VREF, ADC_VCC, ADC_256_VREF = 3
}ADC_RefType;

typedef enum{
	F_CPU_CLOCK, F_CPU_2, F_CPU_4, F_CPU_8, F_CPU_16, F_CPU_32, F_CPU_64, F_CPU_128
}ADC_ClockType;

typedef struct{
	ADC_RefType ref;
	ADC_ClockType clk;
}ADC_ConfigType;

/*------------------------ Functions Prototype ------------------------*/
void ADC_init(const ADC_ConfigType *config);

uint16 ADC_readChannel(uint8 ch_num);

#endif /* ADC_H_ */
