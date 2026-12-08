/******************************************************************************
 *
 * Module: UltraSonic Sensor
 *
 * File Name: ultrasonic.h
 *
 * Description: Header file for the HC-SR04 ultrasonic sensor driver
 *
 * Author: Abdelrahman Hamada
 *
 ******************************************************************************/
#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "std_types.h"
#include "gpio.h"

/*------------------------- Configurations ----------------------------*/
#define ULTRASONIC_TRIGGER_PORT_ID   PORTD_ID
#define ULTRASONIC_TRIGGER_PIN_ID    PIN7_ID
#define ULTRASONIC_INVALID_DISTANCE  0xFFFFU

/*------------------------ Functions Prototype ------------------------*/
#define US_VCC 5

void Ultrasonic_init(void);
void Ultrasonic_Trigger(void);

/*
 * Trigger the sensor and return the measured distance in cm.
 * Returns ULTRASONIC_INVALID_DISTANCE if no complete echo is captured.
 */
uint16 Ultrasonic_readDistance(void);

void Ultrasonic_edgeProcessing(void);

#endif /* ULTRASONIC_H_ */
