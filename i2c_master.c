#include "mcc_generated_files/system.h"
#include "i2c_master.h"


void I2C1_init(uint8_t brgValue)
{
	I2C1STAT = 0;
	I2C1CONL = 0x8200;
	I2C1BRG = brgValue;
}


void I2C1_write1ByteRegister(i2c_address_t address, uint8_t reg, uint8_t data)
{
	I2C1CONLbits.SEN = 1;			// Start condition
	while (I2C1CONLbits.SEN);
	
	I2C1TRN = address & 0xFE;		// Send device address, write mode
	while (I2C1STATbits.TRSTAT);
	
	I2C1TRN = reg;					// Send register
	while (I2C1STATbits.TRSTAT);
	
	I2C1TRN = data;					// Send data
	while (I2C1STATbits.TRSTAT);
	
	I2C1CONLbits.PEN = 1;			// Stop condition
	while (I2C1CONLbits.PEN);
}


void I2C1_writeNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length)
{
	I2C1CONLbits.SEN = 1;			// Start condition
	while (I2C1CONLbits.SEN);
	
	I2C1TRN = address & 0xFE;		// Send device address, write mode
	while (I2C1STATbits.TRSTAT);
	
	I2C1TRN = reg;					// Send register
	while (I2C1STATbits.TRSTAT);
	
	for (size_t i = 0; i < length; i++)
	{
		I2C1TRN = buffer[i];		// Send buffer data
		while (I2C1STATbits.TRSTAT);
	}
	
	I2C1CONLbits.PEN = 1;			// Stop condition
	while (I2C1CONLbits.PEN);
}


uint8_t I2C1_read1ByteRegister(i2c_address_t address, uint8_t reg)
{
	I2C1CONLbits.SEN = 1;			// Start condition
	while (I2C1CONLbits.SEN);
	
	I2C1TRN = address & 0xFE;		// Send device address, write mode
	while (I2C1STATbits.TRSTAT);
	
	I2C1TRN = reg;					// Send register
	while (I2C1STATbits.TRSTAT);
	
	I2C1CONLbits.RSEN = 1;			// Restart condition
	while (I2C1CONLbits.RSEN);
	
	I2C1TRN = address | 0x01;		// Send device address, read mode
	while (I2C1STATbits.TRSTAT);
	
	I2C1CONLbits.RCEN = 1;			// Enables Receive mode
	while (I2C1CONLbits.RCEN);
	
	uint8_t byteReceived = 0;
	if (I2C1STATbits.RBF)
		byteReceived = I2C1RCV;		// Reads the received data
	
	I2C1CONLbits.ACKDT = 1;			// Send NACK to slave
	I2C1CONLbits.ACKEN = 1;
	while (I2C1CONLbits.ACKEN);
	
	I2C1CONLbits.PEN = 1;			// Stop condition
	while (I2C1CONLbits.PEN);
	
	return byteReceived;
}


void I2C1_readNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length)
{
	I2C1CONLbits.SEN = 1;			// Start condition
	while (I2C1CONLbits.SEN);
	
	I2C1TRN = address & 0xFE;		// Send device address, write mode
	while (I2C1STATbits.TRSTAT);
	
	I2C1TRN = reg;					// Send register
	while (I2C1STATbits.TRSTAT);
	
	I2C1CONLbits.RSEN = 1;			// Restart condition
	while (I2C1CONLbits.RSEN);
	
	I2C1TRN = address | 0x01;		// Send device address, read mode
	while (I2C1STATbits.TRSTAT);
	
	for (size_t i = 0; i < length; i++)
	{
		I2C1CONLbits.RCEN = 1;		// Enables Receive mode
		while (I2C1CONLbits.RCEN);
		
		if (I2C1STATbits.RBF)
			buffer[i] = I2C1RCV;	// Reads the received data
		
		if (i < (length - 1))
			I2C1CONLbits.ACKDT = 0; // Send ACK to slave
		else
			I2C1CONLbits.ACKDT = 1; // Send NACK to slave on last byte read
		
		I2C1CONLbits.ACKEN = 1;
		while (I2C1CONLbits.ACKEN);
	}
	
	I2C1CONLbits.PEN = 1;			// Stop condition
	while (I2C1CONLbits.PEN);
}


void I2C2_init(uint8_t brgValue)
{
	I2C2STAT = 0;
	I2C2CONL = 0x8200;
	I2C2BRG = brgValue;
}


void I2C2_write1ByteRegister(i2c_address_t address, uint8_t reg, uint8_t data)
{
	I2C2CONLbits.SEN = 1;			// Start condition
	while (I2C2CONLbits.SEN);
	
	I2C2TRN = address & 0xFE;		// Send device address, write mode
	while (I2C2STATbits.TRSTAT);
	
	I2C2TRN = reg;					// Send register
	while (I2C2STATbits.TRSTAT);
	
	I2C2TRN = data;					// Send data
	while (I2C2STATbits.TRSTAT);
	
	I2C2CONLbits.PEN = 1;			// Stop condition
	while (I2C2CONLbits.PEN);
}


void I2C2_writeNBytes(i2c_address_t address, uint8_t reg,  uint8_t *buffer, size_t length)
{
	I2C2CONLbits.SEN = 1;			// Start condition
	while (I2C2CONLbits.SEN);
	
	I2C2TRN = address & 0xFE;		// Send device address, write mode
	while (I2C2STATbits.TRSTAT);
	
	I2C2TRN = reg;					// Send register
	while (I2C2STATbits.TRSTAT);
	
	for (size_t i = 0; i < length; i++)
	{
		I2C2TRN = buffer[i];		// Send buffer data
		while (I2C2STATbits.TRSTAT);
	}
	
	I2C2CONLbits.PEN = 1;			// Stop condition
	while (I2C2CONLbits.PEN);
}


uint8_t I2C2_read1ByteRegister(i2c_address_t address, uint8_t reg)
{
	I2C2CONLbits.SEN = 1;			// Start condition
	while (I2C2CONLbits.SEN);
	
	I2C2TRN = address & 0xFE;		// Send device address, write mode
	while (I2C2STATbits.TRSTAT);
	
	I2C2TRN = reg;					// Send register
	while (I2C2STATbits.TRSTAT);
	
	I2C2CONLbits.RSEN = 1;			// Restart condition
	while (I2C2CONLbits.RSEN);
	
	I2C2TRN = address | 0x01;		// Send device address, read mode
	while (I2C2STATbits.TRSTAT);
	
	I2C2CONLbits.RCEN = 1;			// Enables Receive mode
	while (I2C2CONLbits.RCEN);
	
	uint8_t byteReceived = 0;
	if (I2C2STATbits.RBF)
		byteReceived = I2C2RCV;		// Reads the received data
	
	I2C2CONLbits.ACKDT = 1;			// Send NACK to slave
	I2C2CONLbits.ACKEN = 1;
	while (I2C2CONLbits.ACKEN);
	
	I2C2CONLbits.PEN = 1;			// Stop condition
	while (I2C2CONLbits.PEN);
	
	return byteReceived;
}


void I2C2_readNBytes(i2c_address_t address, uint8_t reg, uint8_t *buffer, size_t length)
{
	I2C2CONLbits.SEN = 1;			// Start condition
	while (I2C2CONLbits.SEN);
	
	I2C2TRN = address & 0xFE;		// Send device address, write mode
	while (I2C2STATbits.TRSTAT);
	
	I2C2TRN = reg;					// Send register
	while (I2C2STATbits.TRSTAT);
	
	I2C2CONLbits.RSEN = 1;			// Restart condition
	while (I2C2CONLbits.RSEN);
	
	I2C2TRN = address | 0x01;		// Send device address, read mode
	while (I2C2STATbits.TRSTAT);
	
	for (size_t i = 0; i < length; i++)
	{
		I2C2CONLbits.RCEN = 1;		// Enables Receive mode
		while (I2C2CONLbits.RCEN);
		
		if (I2C2STATbits.RBF)
			buffer[i] = I2C2RCV;	// Reads the received data
		
		if (i < (length - 1))
			I2C2CONLbits.ACKDT = 0; // Send ACK to slave
		else
			I2C2CONLbits.ACKDT = 1; // Send NACK to slave on last byte read
		
		I2C2CONLbits.ACKEN = 1;
		while (I2C2CONLbits.ACKEN);
	}
	
	I2C2CONLbits.PEN = 1;			// Stop condition
	while (I2C2CONLbits.PEN);
}
