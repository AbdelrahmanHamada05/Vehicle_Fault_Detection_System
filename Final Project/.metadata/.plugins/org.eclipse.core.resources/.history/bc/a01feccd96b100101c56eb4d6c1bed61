 /******************************************************************************
 *
 * Module: Flame Sensor
 *
 * File Name: flame_sensor.c
 *
 * Description: Source file for the Flame Sensor driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/
#include "flame_sensor.h"
/* Description:
 * Initializes the flame sensor pin direction
 * */
void FlameSensor_init(void)
{
	GPIO_setupPinDirection(FLAME_SENSOR_PORT, FLAME_SENSOR_PIN, PIN_OUTPUT);
}
/* Description:
 * Reads the value from the flame sensor and returns it
 * */
uint8 FlameSensor_getValue(void)
{
	return GPIO_readPin(FLAME_SENSOR_PORT, FLAME_SENSOR_PIN);
}
