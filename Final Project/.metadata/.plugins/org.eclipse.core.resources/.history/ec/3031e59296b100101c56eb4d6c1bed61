 /******************************************************************************
 *
 * Module: LDR SENSOR
 *
 * File Name: ldr.c
 *
 * Description: source file for the LDR Light Sensor driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/

#include "ldr.h"
/* Description
 * Reads the LDR sensor value and returns the light intensity
 * */
uint16 LDR_getLightIntensity(void)
{
	uint16 LDR_ADCValue = ADC_readChannel(LDR_SENSOR_CHANNEL_ID);
	/* From (0-1023) */
	float32 lightIntensity = (((float32)LDR_ADCValue / 1023.0) * LDR_SENSOR_MAX_LIGHT_INTENSITY);
	return (uint16)(lightIntensity);
}
