/*
 * Push_Button.h
 *
 *  Created on: Oct 31, 2025
 *      Author: Hp
 */

#ifndef PUSH_BUTTON_H_
#define PUSH_BUTTON_H_

#include "std_types.h"

#define BUTTON_WIN1_OPEN_PORT   PORTA_ID
#define BUTTON_WIN1_OPEN_PIN    PIN3_ID

#define BUTTON_WIN1_CLOSE_PORT  PORTA_ID
#define BUTTON_WIN1_CLOSE_PIN   PIN4_ID

#define BUTTON_WIN2_OPEN_PORT   PORTA_ID
#define BUTTON_WIN2_OPEN_PIN    PIN5_ID

#define BUTTON_WIN2_CLOSE_PORT  PORTA_ID
#define BUTTON_WIN2_CLOSE_PIN   PIN6_ID

typedef enum{
	WIN1_CLOSE,
	WIN1_OPEN,
	WIN2_CLOSE,
	WIN2_OPEN
}Window_ID;

typedef enum{
	BUTTON_RELEASED,
	BUTTON_PRESSED
}Button_State;

void Buttons_init(void);

uint8 checkButtonsStatue(Window_ID id);

#endif /* PUSH_BUTTON_H_ */
