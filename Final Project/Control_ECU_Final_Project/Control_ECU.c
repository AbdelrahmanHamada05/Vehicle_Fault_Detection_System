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
#define MAX_FAULTS              30
#define EEPROM_EMPTY_VALUE      0xFF

static uint8 faultLogNextSlot = MAX_FAULTS;
static uint8 faultLogReady = 0;

uint8 AccidentHappen = 0;
uint8 TempOVR = 0;
uint8 faultLogged_P001 = 0;
uint8 faultLogged_P002 = 0;
uint8 monitoring_enable = 0;
uint8 win1 = WINDOW_CLOSED;
uint8 win2 = WINDOW_CLOSED;

static void FaultLog_Initialize(void);
static uint8 FaultLog_Append(uint8 dtcCode);
static void FaultLog_Send(void);
void WindowsWithButtons(void);

/*
 * EEPROM stores one DTC byte per slot. On boot, locate the first erased slot
 * so records remain discoverable after a Control ECU reset. The scan examines
 * all slots because older firmware could have left gaps in the log.
 */
static void FaultLog_Initialize(void)
{
    uint8 i;
    uint8 storedCode;

    faultLogReady = 0;
    faultLogNextSlot = MAX_FAULTS;

    for (i = 0; i < MAX_FAULTS; i++)
    {
        if (EEPROM_readByte(FAULT_EEPROM_BASE_ADDR + i, &storedCode) != SUCCESS)
        {
            return;
        }

        if ((storedCode == EEPROM_EMPTY_VALUE) &&
            (faultLogNextSlot == MAX_FAULTS))
        {
            faultLogNextSlot = i;
        }
    }

    faultLogReady = 1;
}

/*
 * Append one DTC. The slot index advances only after the EEPROM write succeeds.
 * If old records contain a gap, search forward for the next erased slot rather
 * than overwriting a later record.
 */
static uint8 FaultLog_Append(uint8 dtcCode)
{
    uint8 slot;
    uint8 storedCode;

    if ((!faultLogReady) || (faultLogNextSlot >= MAX_FAULTS))
    {
        return 0;
    }

    slot = faultLogNextSlot;

    if (EEPROM_writeByte(FAULT_EEPROM_BASE_ADDR + slot, dtcCode) != SUCCESS)
    {
        return 0;
    }

    faultLogNextSlot = MAX_FAULTS;

    for (slot++; slot < MAX_FAULTS; slot++)
    {
        if (EEPROM_readByte(FAULT_EEPROM_BASE_ADDR + slot, &storedCode) != SUCCESS)
        {
            /* The current DTC was written, but further logging cannot be trusted. */
            faultLogReady = 0;
            return 1;
        }

        if (storedCode == EEPROM_EMPTY_VALUE)
        {
            faultLogNextSlot = slot;
            break;
        }
    }

    return 1;
}

/* Send all valid stored DTCs, followed by exactly one end marker. */
static void FaultLog_Send(void)
{
    uint8 i;
    uint8 storedCode;
    uint8 sentAny = 0;

    if (!faultLogReady)
    {
        UART_sendByte(DTC_CODE);
        UART_sendByte(DTC_STORAGE_ERROR);
        UART_sendByte(DTC_END);
        return;
    }

    for (i = 0; i < MAX_FAULTS; i++)
    {
        if (EEPROM_readByte(FAULT_EEPROM_BASE_ADDR + i, &storedCode) != SUCCESS)
        {
            UART_sendByte(DTC_CODE);
            UART_sendByte(DTC_STORAGE_ERROR);
            UART_sendByte(DTC_END);
            return;
        }

        if ((storedCode == DTC_P001) || (storedCode == DTC_P002))
        {
            UART_sendByte(DTC_CODE);
            UART_sendByte(storedCode);
            sentAny = 1;
        }
    }

    if (!sentAny)
    {
        UART_sendByte(DTC_CODE);
        UART_sendByte(DTC_NO_FAULTS);
    }

    UART_sendByte(DTC_END);
}

int main(void)
{
    SREG |= (1 << 7);

    UART_ConfigType uartConfig = {BIT_DATA_8, NO_PARITY, ONE_BIT, 9600};
    UART_init(&uartConfig);

    TWI_ConfigType twiConfig = {0x01, TWI_100KBPS};
    TWI_init(&twiConfig);

    /* Recover the append position from the existing EEPROM contents. */
    FaultLog_Initialize();

    /* ---- ADC for LM35 ---- */
    ADC_ConfigType adcConfig = {ADC_VREF, F_CPU_8};
    ADC_init(&adcConfig);

    uint8 receivedByte;
    uint8 temp = 0;
    uint8 measurementsReady = 0;
    uint16 dist = 0;

    GPIO_setupPinDirection(BUTTON_WIN1_OPEN_PORT, BUTTON_WIN1_OPEN_PIN, PIN_INPUT);
    GPIO_setupPinDirection(BUTTON_WIN2_OPEN_PORT, BUTTON_WIN2_OPEN_PIN, PIN_INPUT);
    GPIO_setupPinDirection(BUTTON_WIN1_CLOSE_PORT, BUTTON_WIN1_CLOSE_PIN, PIN_INPUT);
    GPIO_setupPinDirection(BUTTON_WIN2_CLOSE_PORT, BUTTON_WIN2_CLOSE_PIN, PIN_INPUT);

    GPIO_writePin(BUTTON_WIN1_OPEN_PORT, BUTTON_WIN1_OPEN_PIN, LOGIC_LOW);
    GPIO_writePin(BUTTON_WIN2_OPEN_PORT, BUTTON_WIN2_OPEN_PIN, LOGIC_LOW);
    GPIO_writePin(BUTTON_WIN1_CLOSE_PORT, BUTTON_WIN1_CLOSE_PIN, LOGIC_LOW);
    GPIO_writePin(BUTTON_WIN2_CLOSE_PORT, BUTTON_WIN2_CLOSE_PIN, LOGIC_LOW);

    while (1)
    {
        /* Poll UART so the monitoring loop is not blocked waiting for a command. */
        if (UART_isByteRecieved())
        {
            receivedByte = UART_recieveByte();

            switch (receivedByte)
            {
                case COMMAND_START_OPERATION:
                    DcMotor_Init();
                    Ultrasonic_init();
                    monitoring_enable = 1;
                    break;

                case COMMAND_DISPLAY_VALUES:
                    UART_sendByte(REAL_VALUES);

                    if (!measurementsReady)
                    {
                        UART_sendByte(VALUES_NOT_READY);
                    }
                    else
                    {
                        UART_sendByte(VALUES_READY);
                        UART_sendByte(temp);
                        UART_sendByte((uint8)(dist >> 8));
                        UART_sendByte((uint8)dist);
                        UART_sendByte(win1);
                        UART_sendByte(win2);
                    }
                    break;

                case COMMAND_RETRIEVE_FAULTS:
                    FaultLog_Send();
                    break;

                case COMMAND_STOP_MONITORING:
                    monitoring_enable = 0;
                    break;

                default:
                    break;
            }
        }

        if (monitoring_enable)
        {
            dist = Ultrasonic_readDistance();
            temp = LM35_getTemperature();
            measurementsReady = 1;

            /* Temperature fault: assert above 90 C, re-arm below 88 C. */
            if ((temp > 90) && (!TempOVR))
            {
                TempOVR = 1;
                faultLogged_P002 = 0;
            }
            else if ((temp < 88) && TempOVR)
            {
                TempOVR = 0;
                faultLogged_P002 = 0;
            }

            /* Retry logging while the fault remains active if an EEPROM write failed. */
            if (TempOVR && !faultLogged_P002)
            {
                if (FaultLog_Append(DTC_P002))
                {
                    faultLogged_P002 = 1;
                }
            }

            /*
             * Ignore an invalid/no-echo sample. It must not assert or clear
             * the P001 state using a stale or unavailable distance.
             */
            if (dist != ULTRASONIC_INVALID_DISTANCE)
            {
                /* Assert below 10 cm; re-arm only above 12 cm. */
                if ((dist < 10) && (!AccidentHappen))
                {
                    AccidentHappen = 1;
                    faultLogged_P001 = 0;
                }
                else if ((dist > 12) && AccidentHappen)
                {
                    AccidentHappen = 0;
                    faultLogged_P001 = 0;
                }

                if (AccidentHappen && !faultLogged_P001)
                {
                    if (FaultLog_Append(DTC_P001))
                    {
                        faultLogged_P001 = 1;
                    }
                }
            }

            WindowsWithButtons();
        }
    }
}

void WindowsWithButtons(void)
{
    if (GPIO_readPin(BUTTON_WIN1_OPEN_PORT, BUTTON_WIN1_OPEN_PIN) == LOGIC_HIGH)
    {
        DcMotor_Rotate(MOTOR1, CW, 100);
        win1 = WINDOW_OPEN;
        _delay_ms(1000);
        DcMotor_Rotate(MOTOR1, STOP, 0);
    }
    else if (GPIO_readPin(BUTTON_WIN1_CLOSE_PORT, BUTTON_WIN1_CLOSE_PIN) == LOGIC_HIGH)
    {
        DcMotor_Rotate(MOTOR1, A_CW, 100);
        win1 = WINDOW_CLOSED;
        _delay_ms(1000);
        DcMotor_Rotate(MOTOR1, STOP, 0);
    }

    if (GPIO_readPin(BUTTON_WIN2_OPEN_PORT, BUTTON_WIN2_OPEN_PIN) == LOGIC_HIGH)
    {
        DcMotor_Rotate(MOTOR2, CW, 100);
        win2 = WINDOW_OPEN;
        _delay_ms(1000);
        DcMotor_Rotate(MOTOR2, STOP, 0);
    }
    else if (GPIO_readPin(BUTTON_WIN2_CLOSE_PORT, BUTTON_WIN2_CLOSE_PIN) == LOGIC_HIGH)
    {
        DcMotor_Rotate(MOTOR2, A_CW, 100);
        win2 = WINDOW_CLOSED;
        _delay_ms(1000);
        DcMotor_Rotate(MOTOR2, STOP, 0);
    }
}
