/* 
 * File:   i2c_master.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on January 13, 2026, 11:15 PM
 */

#ifndef I2C_MASTER_H
#define	I2C_MASTER_H

#include <stdint.h>
#include <stddef.h>


typedef uint8_t i2c_address_t;


/*******************************************************************
 * I2C 1 Module
 ******************************************************************/

/**
 * Enables the I2C1 module and configures the SDAx and SCLx pins as
 * serial port pins.
 * 
 * @param brgValue	Baud Rate Generator reload value.
 *					(Consult the data sheet to compute it).
 */
void I2C1_init(uint8_t brgValue);

/**
 * Write one byte to the register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * @param data		Data byte
 */
void I2C1_write1ByteRegister(i2c_address_t address, uint8_t reg, uint8_t data);

/**
 * Write N bytes to the register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * @param buffer	Pointer to the data buffer
 * @param length	Number of bytes to write
 */
void I2C1_writeNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length);

/**
 * Read a single register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * 
 * @return			Byte read
 */
uint8_t I2C1_read1ByteRegister(i2c_address_t address, uint8_t reg);

/**
 * Read N bytes from register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * @param buffer	Buffer to save data
 * @param length	Number of bytes to read
 */
void I2C1_readNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length);


/*******************************************************************
 * I2C 2 Module
 ******************************************************************/

/**
 * Enables the I2C2 module and configures the SDAx and SCLx pins as
 * serial port pins.
 * 
 * @param brgValue	Baud Rate Generator reload value.
 *					(Consult the data sheet to compute it).
 */
void I2C2_init(uint8_t brgValue);

/**
 * Write one byte to the register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * @param data		Data byte
 */
void I2C2_write1ByteRegister(i2c_address_t address, uint8_t reg, uint8_t data);

/**
 * Write N bytes to the register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * @param buffer	Pointer to the data buffer
 * @param length	Number of bytes to write
 */
void I2C2_writeNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length);

/**
 * Read a single register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * 
 * @return			Byte read
 */
uint8_t I2C2_read1ByteRegister(i2c_address_t address, uint8_t reg);

/**
 * Read N bytes from register
 * 
 * @param address	Slave's physical address
 * @param reg		Register address
 * @param buffer	Buffer to save data
 * @param length	Number of bytes to read
 */
void I2C2_readNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length);


#endif	/* I2C_MASTER_H */