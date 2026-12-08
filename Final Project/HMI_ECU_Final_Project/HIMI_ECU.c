#include "lcd.h"
#include "keypad.h"
#include "uart.h"
#include "Timer.h"
#include "UART_Commands.h"
#include <util/delay.h>

#define MAX_FAULTS       30
#define FAULTS_PER_PAGE  2

volatile uint8 seconds = 0;
volatile uint8 waiting = 0;

void displayRealValues(void);
void TIMER_function(void);
void TIMER_startCounting(void);
void retrieveFaults2(void);

static void waitForAnyKey(void)
{
    while (KEYPAD_getPressedKey() == 8)
    {
        /* Wait for a key press. */
    }
}

int main(void)
{
    SREG |= (1 << 7);
    LCD_init();

    UART_ConfigType uartCfg = {BIT_DATA_8, NO_PARITY, ONE_BIT, 9600};
    UART_init(&uartCfg);

    uint8 key;

    while (1)
    {
        LCD_displayStringRowColumn(0, 0, "1-Init Operation");
        LCD_displayStringRowColumn(1, 0, "2-Display Values");
        LCD_displayStringRowColumn(2, 0, "3-Retrieve Faults");
        LCD_displayStringRowColumn(3, 0, "4-Stop Monitoring");

        key = KEYPAD_getPressedKey();
        _delay_ms(500);

        switch (key)
        {
            case 1:
                UART_sendByte(COMMAND_START_OPERATION);
                LCD_clearScreen();
                LCD_displayStringRowColumn(0, 0, "Operation Start!");
                LCD_displayStringRowColumn(1, 0, "Monitoring.....");
                TIMER_startCounting();
                break;

            case 2:
                UART_sendByte(COMMAND_DISPLAY_VALUES);
                LCD_clearScreen();
                displayRealValues();
                break;

            case 3:
                UART_sendByte(COMMAND_RETRIEVE_FAULTS);
                retrieveFaults2();
                break;

            case 4:
                UART_sendByte(COMMAND_STOP_MONITORING);
                LCD_clearScreen();
                LCD_displayString("Halting Op...!");
                break;

            default:
                break;
        }
    }
}

/* ---------- Call Back Function for TIMER-1 ---------- */
void TIMER_function(void)
{
    seconds++;

    if (seconds >= 10)
    {
        seconds = 0;
        waiting = 1;
        Timer_deInit(TIMER1_ID);
    }
}

/*------------- Start Counting Function --------------*/
void TIMER_startCounting(void)
{
    waiting = 0;
    Timer_ConfigType config = {0, 7812, TIMER1_ID, TIMER01_CLOCK_1024, TIMER_COMPARE_MODE};

    Timer_init(&config);
    Timer_setCallBack(TIMER_function, TIMER1_ID);

    while (!waiting)
    {
        /* Timer interrupt releases this wait after ten seconds. */
    }
}

/*--------- Display Real Values Function ----------*/
void displayRealValues(void)
{
    uint8 receivedByte;
    uint8 status;
    uint8 temp;
    uint8 distHigh;
    uint8 distLow;
    uint8 win1;
    uint8 win2;
    uint16 dist;

    while (1)
    {
        receivedByte = UART_recieveByte();

        if (receivedByte != REAL_VALUES)
        {
            continue;
        }

        status = UART_recieveByte();

        if (status == VALUES_READY)
        {
            temp = UART_recieveByte();
            distHigh = UART_recieveByte();
            distLow = UART_recieveByte();
            dist = ((uint16)distHigh << 8) | distLow;
            win1 = UART_recieveByte();
            win2 = UART_recieveByte();

            LCD_clearScreen();

            LCD_displayStringRowColumn(0, 0, "Temp: ");
            LCD_intgerToString(temp);
            LCD_displayString("C");

            if (dist == DISTANCE_UNAVAILABLE)
            {
                LCD_displayStringRowColumn(1, 0, "Distance: N/A");
            }
            else
            {
                LCD_displayStringRowColumn(1, 0, "Distance: ");
                LCD_intgerToString(dist);
                LCD_displayString("cm");
            }

            LCD_displayStringRowColumn(2, 0, "Win1: ");
            LCD_displayString((win1 == WINDOW_CLOSED) ? "CLOSED" : "OPEN");

            LCD_displayStringRowColumn(3, 0, "Win2: ");
            LCD_displayString((win2 == WINDOW_CLOSED) ? "CLOSED" : "OPEN");
        }
        else if (status == VALUES_NOT_READY)
        {
            LCD_clearScreen();
            LCD_displayStringRowColumn(0, 0, "No sensor data yet");
            LCD_displayStringRowColumn(1, 0, "Start monitoring");
            LCD_displayStringRowColumn(2, 0, "with option 1");
        }
        else
        {
            LCD_clearScreen();
            LCD_displayStringRowColumn(0, 0, "Invalid response");
        }

        TIMER_startCounting();

        LCD_clearScreen();
        LCD_displayStringRowColumn(0, 0, "Display Again?");
        LCD_displayStringRowColumn(1, 0, "Press 2:YES");
        LCD_displayStringRowColumn(2, 0, "Other Key:RETURN");

        uint8 key = 8;
        do
        {
            key = KEYPAD_getPressedKey();
        } while (key == 8);

        if (key == 2)
        {
            UART_sendByte(COMMAND_DISPLAY_VALUES);
        }
        else
        {
            return;
        }
    }
}

/*--------- Retrieving Function ----------*/
void retrieveFaults2(void)
{
    uint8 faultCodes[MAX_FAULTS];
    uint8 count = 0;
    uint8 receivedByte;
    uint8 code;
    uint8 storageError = 0;
    uint8 start;
    uint8 row;
    uint8 key;

    LCD_clearScreen();
    LCD_displayStringRowColumn(0, 0, "Reading DTC log...");

    /*
     * Consume the complete response before prompting the user. This prevents
     * keypad/timer waits from blocking UART reception while the Control ECU
     * is transmitting the remaining DTC records.
     */
    while (1)
    {
        receivedByte = UART_recieveByte();

        if (receivedByte == DTC_CODE)
        {
            code = UART_recieveByte();

            if (code == DTC_STORAGE_ERROR)
            {
                storageError = 1;
            }
            else if (((code == DTC_P001) || (code == DTC_P002)) &&
                     (count < MAX_FAULTS))
            {
                faultCodes[count++] = code;
            }
        }
        else if (receivedByte == DTC_END)
        {
            break;
        }
    }

    if (storageError)
    {
        LCD_clearScreen();
        LCD_displayStringRowColumn(0, 0, "EEPROM read error");
        LCD_displayStringRowColumn(1, 0, "Log may be partial");
        waitForAnyKey();
    }

    if (count == 0)
    {
        if (!storageError)
        {
            LCD_clearScreen();
            LCD_displayStringRowColumn(0, 0, "Logged Faults:");
            LCD_displayStringRowColumn(1, 0, "No Faults");
            waitForAnyKey();
        }
        return;
    }

    start = 0;

    while (start < count)
    {
        LCD_clearScreen();
        LCD_displayStringRowColumn(0, 0, "Logged Faults:");

        for (row = 1; (row <= FAULTS_PER_PAGE) && (start < count); row++)
        {
            if (faultCodes[start] == DTC_P001)
            {
                LCD_displayStringRowColumn(row, 0, "P001: Too Close");
            }
            else
            {
                LCD_displayStringRowColumn(row, 0, "P002: Overheat");
            }

            start++;
        }

        if (start < count)
        {
            LCD_displayStringRowColumn(3, 0, "3:Next Other:Exit");
        }
        else
        {
            LCD_displayStringRowColumn(3, 0, "Press any key:Exit");
        }

        key = 8;
        do
        {
            key = KEYPAD_getPressedKey();
        } while (key == 8);

        if ((key != 3) || (start >= count))
        {
            return;
        }
    }
}
