/*
 * UART_Commands.h
 *
 *  Created on: Oct 31, 2025
 *      Author: Hp
 */

#ifndef UART_COMMANDS_H_
#define UART_COMMANDS_H_

#define COMMAND_START_OPERATION 0x01
#define COMMAND_DISPLAY_VALUES 0x02
#define COMMAND_RETRIEVE_FAULTS 0x03
#define COMMAND_STOP_MONITORING 0x04

#define REAL_VALUES 0x05
#define DTC_CODE 0x06
#define END_OF_LIST 0x07

#define WINDOW_CLOSED 0x10
#define WINDOW_OPEN 0x11

#define DTC_P001 0x40
#define DTC_P002 0x41

#define ACK_BYTE  0xAA   // Acknowledge
#define NACK_BYTE 0x55   // (optional) Negative acknowledge
#define DTC_END 0x45
#define DTC_NO_FAULTS 0x55

#endif /* UART_COMMANDS_H_ */
