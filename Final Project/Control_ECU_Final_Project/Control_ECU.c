#include "dcmotor.h"
#include "ultrasonic.h"
#include "lm35_sensor.h"
#include "adc.h"
#include "uart.h"
#include "external_eeprom.h"
#include "twi.h"
#include "UART_Commands.h"
#include "gpio.h"
#include <util/delay.h>
#include <avr/io.h>

/* Defining Push Buttons Pins */
#define BUTTON_WIN1_OPEN_PORT   PORTA_ID
#define BUTTON_WIN1_OPEN_PIN    PIN3_ID

#define BUTTON_WIN1_CLOSE_PORT  PORTA_ID
#define BUTTON_WIN1_CLOSE_PIN   PIN4_ID

#define BUTTON_WIN2_OPEN_PORT   PORTA_ID
#define BUTTON_WIN2_OPEN_PIN    PIN5_ID

#define BUTTON_WIN2_CLOSE_PORT  PORTA_ID
#define BUTTON_WIN2_CLOSE_PIN   PIN6_ID

#define FAULT_EEPROM_BASE_ADDR  0x0000
#define MAX_FAULTS 30

uint8 AccidentHappen = 0;
uint8 TempOVR = 0;
uint16 faultCount = 0, faultLogged_P001 = 0, faultLogged_P002 = 0;
uint8 monitoring_enable = 0;
uint8 win1 = WINDOW_CLOSED, win2 = WINDOW_CLOSED;
uint8 p001_flag = 0, p002_flag = 1;

void WindowsWithButtons(void);

int main()
{
	SREG |= (1 << 7);
	UART_ConfigType uartConfig = {BIT_DATA_8, NO_PARITY, ONE_BIT, 9600};
	UART_init(&uartConfig);

    TWI_ConfigType twiConfig = {0x01, TWI_100KBPS};
    TWI_init(&twiConfig);

    /* ---- ADC for LM35 ---- */
    ADC_ConfigType adcConfig = {ADC_VREF, F_CPU_8};
    ADC_init(&adcConfig);

    uint8 recievedByte, temp;

    uint16 dist;

	GPIO_setupPinDirection(BUTTON_WIN1_OPEN_PORT, BUTTON_WIN1_OPEN_PIN, PIN_INPUT);
	GPIO_setupPinDirection(BUTTON_WIN2_OPEN_PORT, BUTTON_WIN2_OPEN_PIN, PIN_INPUT);
	GPIO_setupPinDirection(BUTTON_WIN1_CLOSE_PORT, BUTTON_WIN1_CLOSE_PIN, PIN_INPUT);
	GPIO_setupPinDirection(BUTTON_WIN2_CLOSE_PORT, BUTTON_WIN2_CLOSE_PIN, PIN_INPUT);

	GPIO_writePin(BUTTON_WIN1_OPEN_PORT, BUTTON_WIN1_OPEN_PIN, LOGIC_LOW);
	GPIO_writePin(BUTTON_WIN2_OPEN_PORT, BUTTON_WIN2_OPEN_PIN, LOGIC_LOW);
	GPIO_writePin(BUTTON_WIN1_CLOSE_PORT, BUTTON_WIN1_CLOSE_PIN, LOGIC_LOW);
	GPIO_writePin(BUTTON_WIN2_CLOSE_PORT, BUTTON_WIN2_CLOSE_PIN, LOGIC_LOW);


	while(1)
	{
		/* Checking if the Byte is recieved or not to avoid
		 * to avoid freezing inside the recieveByte function and not going
		 * into the whole code
		 * */
		if (UART_isByteRecieved())
		{
			recievedByte = UART_recieveByte();
			switch(recievedByte){
			case COMMAND_START_OPERATION:
				/* Activating all sensors and actuators (Ultrasonic, LM35 and Windows).
				* Fault detection and error logging begin.
				* Real-time values (Temp, Distance, Window states) are continuously
				* updated and sent to HMI ECU for display.
				* */
				DcMotor_Init();
				Ultrasonic_init();

				monitoring_enable = 1;
				break;
			case COMMAND_DISPLAY_VALUES:
				/*Sending Real-Time Values to the HMI to display them*/
				UART_sendByte(REAL_VALUES);
				_delay_ms(10);
				UART_sendByte(temp);
				_delay_ms(10);
				UART_sendByte(dist);
				_delay_ms(10);
				UART_sendByte(win1);
				_delay_ms(10);
				UART_sendByte(win2);
				break;
			case COMMAND_RETRIEVE_FAULTS:
			{
				uint16 i;
			    uint16 storedCode;
				uint8 sent = 0;
			        /* Only send valid DTC codes */
			    while (i < faultCount)
				{
					/* Try reading one byte */
					if (EEPROM_readByte(FAULT_EEPROM_BASE_ADDR + i, &storedCode) == SUCCESS)
					{
						/* Only send valid fault codes */
						if (storedCode == DTC_P001)
						{
							UART_sendByte(DTC_CODE);
							UART_sendByte(DTC_P001);
							sent = 1;
						}
						else if(storedCode == DTC_P002)
						{
							UART_sendByte(DTC_CODE);
							UART_sendByte(DTC_P001);
							sent = 1;
						}
					}

					i++;
				}
				if (!sent)
				{
					UART_sendByte(DTC_CODE);
					UART_sendByte(DTC_NO_FAULTS);
				}
				UART_sendByte(DTC_END);  // signals end of list
				break;
			}
			case COMMAND_STOP_MONITORING:
				/* Disabling monitoring Flag */
				monitoring_enable = 0;
				break;
			default:
				break;
			}
		}
		if(monitoring_enable){
			dist = Ultrasonic_readDistance();
			temp = LM35_getTemperature();

			/* ====== Temperature Overheat Fault (P002) ====== */
			if (temp > 90 && TempOVR == 0)
			{
			    TempOVR = 1;  // mark as active

			    if (!faultLogged_P002 && faultCount < MAX_FAULTS)
			    {
			        faultLogged_P002 = 1;  // mark as logged (once per reset)
			        p002_flag = EEPROM_writeByte(FAULT_EEPROM_BASE_ADDR + faultCount, DTC_P002);
			        faultCount++;
			    }
			}
			else if (temp < 88)
			{
			    TempOVR = 0;  // allow re-arming if condition clears
			}

			/* ====== Distance Fault (Too Close, P001) ====== */
			if (dist < 10 && AccidentHappen == 0)
			{
			    AccidentHappen = 1;

			    if (!faultLogged_P001 && faultCount < MAX_FAULTS)
			    {
			        faultLogged_P001 = 1;
			        p001_flag = EEPROM_writeByte(FAULT_EEPROM_BASE_ADDR + faultCount, DTC_P001);
			        faultCount++;
			    }
			}
			else if (dist > 12)
			{
			    AccidentHappen = 0;  // re-arm when safe again
			}
			WindowsWithButtons();
		}
	}
}
void WindowsWithButtons(void)
{
	if(GPIO_readPin(BUTTON_WIN1_OPEN_PORT, BUTTON_WIN1_OPEN_PIN) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR1, CW, 100);
		win1 = WINDOW_OPEN;
		_delay_ms(1000);
		DcMotor_Rotate(MOTOR1, STOP, 0);
	}
	else if(GPIO_readPin(BUTTON_WIN1_CLOSE_PORT, BUTTON_WIN1_CLOSE_PIN) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR1, A_CW, 100);
		win1 = WINDOW_CLOSED;
		_delay_ms(1000);
		DcMotor_Rotate(MOTOR1, STOP, 0);
	}


	if(GPIO_readPin(BUTTON_WIN2_OPEN_PORT, BUTTON_WIN2_OPEN_PIN) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR2, CW, 100);
		win2 = WINDOW_OPEN;
		_delay_ms(1000);
		DcMotor_Rotate(MOTOR2, STOP, 0);
	}

	else if(GPIO_readPin(BUTTON_WIN2_CLOSE_PORT, BUTTON_WIN2_CLOSE_PIN) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR2, A_CW, 100);
		win2 = WINDOW_CLOSED;
		_delay_ms(1000);
		DcMotor_Rotate(MOTOR2, STOP, 0);
	}
}
