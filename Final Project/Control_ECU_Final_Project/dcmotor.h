 /******************************************************************************
 *
 * Module: DC Motor
 *
 * File Name: dcmotor.h
 *
 * Description: header file for the DC Motor driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/
#ifndef DCMOTOR_H_
#define DCMOTOR_H_

#include "std_types.h"
#include "gpio.h"

/*------------------------- Configurations ----------------------------*/
#define DCMOTOR_IN1_PIN PIN2_ID
#define DCMOTOR_IN1_PORT PORTC_ID

#define DCMOTOR_IN2_PIN PIN3_ID
#define DCMOTOR_IN2_PORT PORTC_ID

#define DCMOTOR_IN3_PIN PIN4_ID
#define DCMOTOR_IN3_PORT PORTC_ID

#define DCMOTOR_IN4_PIN PIN5_ID
#define DCMOTOR_IN4_PORT PORTC_ID

typedef enum{
	STOP, CW, A_CW
}DcMotor_State;

typedef enum{
	MOTOR1,
	MOTOR2
}DcMotor_ID;

/*------------------------ Functions Prototype ------------------------*/
/* Description:
 * Initializes the DC motor by setting the direction for the motor pins and stopping the
 * motor at the beginning.
 * */
void DcMotor_Init(void);
/* Description:
 * Controls the motor's state (Clockwise/Anti-Clockwise/Stop) and adjusts the speed based
 * on the input duty cycle.
 * o Parameters:
 * state: Enum or uint8 that indicates motor direction (CW, A-CW, Stop).
 * speed: Motor speed in percentage (0 to 100%).
 * */
void DcMotor_Rotate(DcMotor_ID id, DcMotor_State state, uint8 speed);

#endif /* DCMOTOR_H_ */
