 /******************************************************************************
 *
 * Module: DC Motor
 *
 * File Name: dcmotor.c
 *
 * Description: Source file for the DC Motor driver
 *
 * Author: Abdelrahman Hamada
 *
 *******************************************************************************/
#include "dcmotor.h"
#include "lm35_sensor.h"
#include "pwm.h"
/* Description:
 * Initializes the DC motor by setting the direction for the motor pins and stopping the
 * motor at the beginning.
 * */
void DcMotor_Init(void)
{
	GPIO_setupPinDirection(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, PIN_OUTPUT);

	GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_LOW);
}
/* Description:
 * Controls the motor's state (Clockwise/Anti-Clockwise/Stop) and adjusts the speed based
 * on the input duty cycle.
 * o Parameters:
 * state: Enum or uint8 that indicates motor direction (CW, A-CW, Stop).
 * speed: Motor speed in percentage (0 to 100%).
 * */
void DcMotor_Rotate(DcMotor_ID id, DcMotor_State state, uint8 speed)
{
	PWM_Timer0_Start(speed);
	switch(state)
	{
		case STOP:
			if(id == MOTOR1){
				GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_LOW);
				GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_LOW);
			}
			else{
				GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_LOW);
				GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_LOW);
			}
			break;
		case CW:
			if(id == MOTOR1){
				GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_HIGH);
				GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_LOW);
			}
			else{
				GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_HIGH);
				GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_LOW);
			}

			break;
		case A_CW:
			if(id == MOTOR1){
				GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_LOW);
				GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_HIGH);
			}
			else{
				GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_LOW);
				GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_HIGH);
			}

			break;
		default:
			break;
	}
}
