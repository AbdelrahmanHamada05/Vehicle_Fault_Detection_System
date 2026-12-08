/******************************************************************************
 *
 * Module: UltraSonic Sensor
 *
 * File Name: ultrasonic.c
 *
 * Description: Source file for the UltraSonic Sensor driver
 *
 * Author: Abdelrahman Hamada
 *
 ******************************************************************************/
#include "ultrasonic.h"
#include "icu.h"
#include "gpio.h"
#include <util/delay.h>
#include <util/atomic.h>
#include <avr/io.h>

static volatile uint16 timerValue = 0;
static volatile uint8 captureState = 0;
static volatile uint8 captureReady = 0;

/*
 * Initialize the ICU, edge callback, and trigger output.
 */
void Ultrasonic_init(void)
{
    ICU_ConfigType config = {F_CPU_8P, RISING};

    captureState = 0;
    captureReady = 0;
    timerValue = 0;

    ICU_init(&config);
    ICU_setCallBack(Ultrasonic_edgeProcessing);

    GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT_ID,
                           ULTRASONIC_TRIGGER_PIN_ID,
                           PIN_OUTPUT);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,
                  ULTRASONIC_TRIGGER_PIN_ID,
                  LOGIC_LOW);
}

/* Send the 10 us trigger pulse required by the HC-SR04. */
void Ultrasonic_Trigger(void)
{
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,
                  ULTRASONIC_TRIGGER_PIN_ID,
                  LOGIC_HIGH);
    _delay_us(10);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,
                  ULTRASONIC_TRIGGER_PIN_ID,
                  LOGIC_LOW);
}

/*
 * Trigger one measurement and wait for a complete echo pulse.
 * A missing or incomplete echo returns ULTRASONIC_INVALID_DISTANCE.
 */
uint16 Ultrasonic_readDistance(void)
{
    uint16 capturedTicks;
    uint8 validCapture;

    /*
     * Reset the measurement state atomically so a late/previous capture cannot
     * be mistaken for the next measurement.
     */
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        captureState = 0;
        captureReady = 0;
        timerValue = 0;
        TIFR = (1 << ICF1); /* Clear any pending capture interrupt. */
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(RISING);
    }

    Ultrasonic_Trigger();

    /* Covers the HC-SR04 measurement window, including its no-echo timeout. */
    _delay_ms(40);

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        validCapture = captureReady;
        capturedTicks = timerValue;
    }

    if (!validCapture)
    {
        return ULTRASONIC_INVALID_DISTANCE;
    }

    /* Timer1 runs at 1 MHz with the configured F_CPU/8 clock. */
    return (uint16)(((float32)capturedTicks / 58.2f) + 0.5f);
}

/* ICU callback: capture rising edge, then falling edge. */
void Ultrasonic_edgeProcessing(void)
{
    if (captureState == 0)
    {
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(FALLING);
        captureState = 1;
    }
    else
    {
        timerValue = ICU_getInputCaptureValue();
        captureReady = 1;
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(RISING);
        captureState = 0;
    }
}
