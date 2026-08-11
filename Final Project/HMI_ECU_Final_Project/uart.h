 /******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.h
 *
 * Description: Header file for the UART AVR driver
 *
 * Author: Mohamed Tarek
 *
 *******************************************************************************/

#ifndef UART_H_
#define UART_H_

#include "std_types.h"

#define ACK_BYTE  0xAA   // Acknowledge
#define NACK_BYTE 0x55   // (optional) Negative acknowledge

typedef enum{
	BIT_DATA_5,
	BIT_DATA_6,
	BIT_DATA_7,
	BIT_DATA_8
}UART_BitDataType;

typedef enum{
	NO_PARITY,
	EVEN_PARITY = 0b10,
	ODD_PARITY = 0b11
}UART_ParityType;

typedef enum{
	ONE_BIT,
	TWO_BIT
}UART_StopBitType;

typedef uint32 UART_BaudRateType;

typedef struct {
	UART_BitDataType bit_data;
	UART_ParityType parity;
	UART_StopBitType stop_bit;
	UART_BaudRateType baud_rate;
}UART_ConfigType;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 */
void UART_init(const UART_ConfigType * Config_Ptr);

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 */
void UART_sendByte(const uint8 data);

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 */
uint8 UART_recieveByte(void);

uint8 UART_isByteRecieved(void);
//
//void UART_sendWithAck(uint8 data);
//uint8 UART_recieveWithAck(void);

/*
 * Description :
 * Send the required string through UART to the other UART device.
 */
void UART_sendString(const uint8 *Str);

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 */
void UART_receiveString(uint8 *Str); // Receive until #

#endif /* UART_H_ */
