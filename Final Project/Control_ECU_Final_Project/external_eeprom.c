/******************************************************************************
 *
 * Module: External EEPROM
 *
 * File Name: external_eeprom.c
 *
 * Description: Source file for the External EEPROM Memory
 *
 * Author: Mohamed Tarek
 *
 ******************************************************************************/
#include "external_eeprom.h"
#include "twi.h"
#include <util/delay.h>

#define EEPROM_DEVICE_WRITE_ADDRESS(address) \
    ((uint8)(0xA0 | (((address) & 0x0700) >> 7)))

uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data)
{
    /* The address mapping in this driver supports the 11-bit 24C16 layout. */
    if (u16addr > 0x07FF)
    {
        return ERROR;
    }

    TWI_start();
    if (TWI_getStatus() != TWI_START)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_writeByte(EEPROM_DEVICE_WRITE_ADDRESS(u16addr));
    if (TWI_getStatus() != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_writeByte((uint8)u16addr);
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_writeByte(u8data);
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_stop();

    /* Allow the EEPROM's internal byte-write cycle to finish before the next access. */
    _delay_ms(5);

    return SUCCESS;
}

uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data)
{
    if ((u16addr > 0x07FF) || (u8data == NULL_PTR))
    {
        return ERROR;
    }

    TWI_start();
    if (TWI_getStatus() != TWI_START)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_writeByte(EEPROM_DEVICE_WRITE_ADDRESS(u16addr));
    if (TWI_getStatus() != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_writeByte((uint8)u16addr);
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_start();
    if (TWI_getStatus() != TWI_REP_START)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_writeByte((uint8)(EEPROM_DEVICE_WRITE_ADDRESS(u16addr) | 0x01));
    if (TWI_getStatus() != TWI_MT_SLA_R_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    *u8data = TWI_readByteWithNACK();
    if (TWI_getStatus() != TWI_MR_DATA_NACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_stop();
    return SUCCESS;
}
