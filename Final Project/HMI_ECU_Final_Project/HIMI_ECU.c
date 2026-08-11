#include "lcd.h"
#include "keypad.h"
#include "uart.h"
#include "Timer.h"
#include "UART_Commands.h"
#include <util/delay.h>

volatile uint8 seconds = 0, waiting = 0;
void displayRealValues(void);
void TIMER_function(void);
void TIMER_startCounting(void);
void displayRealValues(void);
void retrieveFaults2(void);

int main()
{
	SREG |= (1 << 7);
    LCD_init();
    UART_ConfigType uartCfg = {BIT_DATA_8, NO_PARITY, ONE_BIT, 9600};
    UART_init(&uartCfg);

    uint8 key;
	while(1)
	{

		LCD_displayStringRowColumn(0,0,"1-Init Operation");
		LCD_displayStringRowColumn(1,0,"2-Display Values");
		LCD_displayStringRowColumn(2,0,"3-Retrieve Faults");
		LCD_displayStringRowColumn(3,0,"4-Stop Monitoring");

		key = KEYPAD_getPressedKey();
		_delay_ms(500);

		switch(key)
		{
			case 1:
				/* Starting Operation and sending start command to
				 * the Control ECU
				 * */
				UART_sendByte(COMMAND_START_OPERATION);
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"Operation Start!");
				LCD_displayStringRowColumn(1,0,"Monitoring.....");

				TIMER_startCounting();
				break;
			case 2:
				/* Sending request for the values of the live sensors
				 * and windows states
				 * */
				UART_sendByte(COMMAND_DISPLAY_VALUES);
				LCD_clearScreen();
				displayRealValues();
				break;
			case 3:
				/* Sending Retrieving Request to the control ECU
				 * and displaying the retrieved data from the external EEPROM
				 * */
				UART_sendByte(COMMAND_RETRIEVE_FAULTS);
				retrieveFaults2();
				break;
			case 4:
				/* Sending Halting Request to Stop Reading Sensor and windows state
				 * and Stop Logging Faults
				 * */
				UART_sendByte(COMMAND_STOP_MONITORING);
				LCD_clearScreen();
				LCD_displayString("Halting Op...!");
				break;
			default:
				break;
		}
	}
}
/* ----------Call Back Function for TIMER-1 ------------*/
void TIMER_function(void)
{
	seconds++;
	if(seconds == 10)
	{
		seconds = 0;
		waiting = 1;
		/*Deinitializing the TIMER */
		Timer_deInit(TIMER1_ID);
	}
}
/*-------------Start Counting Function--------------*/
void TIMER_startCounting(void)
{
	/* Starting the timer counter by initializing the timer
	 * 1024 Prescaler and compare mode with compare value of 7812 which represents
	 * One Second and then setting the callback funtion
	 * */
	waiting = 0;
	Timer_ConfigType config = {0, 7812, TIMER1_ID, TIMER01_CLOCK_1024, TIMER_COMPARE_MODE};
	Timer_init(&config);
	Timer_setCallBack(TIMER_function, TIMER1_ID);

	while(!waiting);
}
/*--------- Display Real Values Function ----------*/
void displayRealValues(void)
{
	uint8 temp, dist, win1, win2, recievedByte;

	while(1)
	{
		recievedByte = UART_recieveByte();
		if(recievedByte == REAL_VALUES)
		{
			temp = UART_recieveByte();
			dist = UART_recieveByte();
			win1 = UART_recieveByte();
			win2 = UART_recieveByte();

			LCD_clearScreen();

			LCD_displayStringRowColumn(0,0,"Temp: ");
			LCD_intgerToString(temp);
			LCD_displayString("C");

			LCD_displayStringRowColumn(1,0,"Distance: ");
			LCD_intgerToString(dist);
			LCD_displayString("cm");

			LCD_displayStringRowColumn(2,0,"Win1: ");
			if(win1 == WINDOW_CLOSED)
			{
				LCD_displayString("CLOSED");
			}
			else
			{
				LCD_displayString("OPEN");
			}

			LCD_displayStringRowColumn(3,0,"Win2: ");
			if(win2 == WINDOW_CLOSED)
			{
				LCD_displayString("CLOSED");
			}
			else
			{
				LCD_displayString("OPEN");
			}
		}
		TIMER_startCounting();

		LCD_clearScreen();

		LCD_displayStringRowColumn(0,0,"Display Again?");
		LCD_displayStringRowColumn(1,0,"Press 2:YES");
		LCD_displayStringRowColumn(2,0,"Other Key:RETURN");
		uint8 key = 8;
		do{
			key = KEYPAD_getPressedKey();
		}while(key == 8);
		if(key == 2)
		{
			UART_sendByte(COMMAND_DISPLAY_VALUES);
			continue;
		}
		else
		{
			return;
		}
	}
}
//void retrieveFaults(void)
//{
//	uint8 codes[2], line = 0;
//	uint8 recievedByte;
//	while(1)
//	{
//		recievedByte = UART_recieveByte();
//		if(recievedByte == DTC_CODE)
//		{
//			codes[0] = UART_recieveByte();
//			codes[1] = UART_recieveByte();
//			LCD_displayStringRowColumn(0,0,"Logged Faults:");
//			if(codes[1])
//			{
//				line++;
//				LCD_displayStringRowColumn(line,0,"P001: TooClose");
//			}
//			if(codes[0])
//			{
//				line++;
//				LCD_displayStringRowColumn(line,0,"P002: Overheat");
//			}
//			LCD_displayStringRowColumn(line+1,0,"-- END OF LIST --");
//		}
//
//		TIMER_startCounting();
//
//
//		LCD_clearScreen();
//
//		LCD_displayStringRowColumn(0,0,"Display Again?");
//		LCD_displayStringRowColumn(1,0,"Press 3:YES");
//		LCD_displayStringRowColumn(2,0,"Other Key:RETURN");
//		uint8 key = 8;
//		do{
//			key = KEYPAD_getPressedKey();
//		}while(key == 8);
//		if(key == 3)
//		{
//			UART_sendByte(COMMAND_RETRIEVE_FAULTS);
//			continue;
//		}
//		else
//		{
//			return;
//		}
//	}
//}
/*--------- Retrieving Function ----------*/
void retrieveFaults2(void)
{
    uint8 recvByte, code, line = 0;

    LCD_clearScreen();
    LCD_displayString("Logged Faults:");

    while (1)
    {
        recvByte = UART_recieveByte();

        if (recvByte == DTC_CODE)
        {
            code = UART_recieveByte();
            /*Checking if the error is logged*/
            if (code == DTC_P001)
                LCD_displayStringRowColumn(1, 0, "P001: TooClose");
            else if (code == DTC_P002)
                LCD_displayStringRowColumn(2, 0, "P002: Overheat");
            else if (code == DTC_NO_FAULTS)
                LCD_displayStringRowColumn(1, 0, "No Faults");
        }
        else if (recvByte == DTC_END)
        {
            LCD_displayStringRowColumn(3, 0, "--End of List--");
            break;   // exit cleanly after full list
        }

		TIMER_startCounting();

		LCD_clearScreen();
		LCD_displayStringRowColumn(0,0,"Display Again?");
		LCD_displayStringRowColumn(1,0,"Press 3:YES");
		LCD_displayStringRowColumn(2,0,"Other:RETURN");

		uint8 key = 8;
		do {
			key = KEYPAD_getPressedKey();
		} while (key == 8);

		if (key == 3)
		{
			UART_sendByte(COMMAND_RETRIEVE_FAULTS);
			continue;  // re-enter
		}
		else
		{
			break;
		}
    }
}

