#include "mcc_generated_files/system.h"
#include "i2c_master.h"
#include "expand_mcp23008.h"


//
// I2C physical address
//
const i2c_address_t MCP23008_ADDRESS_1 = 0x40;
#ifdef TWO_MODULE
const i2c_address_t MCP23008_ADDRESS_2 = 0x42;
#endif


#ifdef ONE_MODULE

void EXPAND_initialize(uint8_t ioDirection, uint8_t output)
{
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, IODIR, ioDirection);
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, output);
}


inline uint8_t EXPAND_readRegister(expand_register_t reg)
{
	return I2C1_read1ByteRegister(MCP23008_ADDRESS_1, reg);
}


inline void EXPAND_writeRegister(expand_register_t reg, uint8_t value)
{
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, reg, value);
}


void EXPAND_setOutput(uint8_t pin)
{
	uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
	t |= pin;
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, t);
}


void EXPAND_resetOutput(uint8_t pin)
{
	uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
	t &= ~pin;
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, t);
}


bool EXPAND_togglePin(uint8_t pin)
{
	uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
	t ^= pin;
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, t);
	return (t & pin);
}


bool EXPAND_readPin(uint8_t pin)
{
	uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
	return (bool)(t & pin);
}

#endif /* ONE_MODULE */


#ifdef TWO_MODULE

void EXPAND_initialize(uint16_t ioDirection, uint16_t output)
{
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, IODIR, (uint8_t)ioDirection);
	I2C1_write1ByteRegister(MCP23008_ADDRESS_2, IODIR, (uint8_t)(ioDirection >> 8));
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, (uint8_t)output);
	I2C1_write1ByteRegister(MCP23008_ADDRESS_2, OLAT, (uint8_t)(output >> 8));
}

uint16_t EXPAND_readRegister(expand_register_t reg)
{
	uint16_t loByte = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, reg);
	uint16_t hiByte = I2C1_read1ByteRegister(MCP23008_ADDRESS_2, reg);
	
	return ((hiByte << 8) | loByte);
}

void EXPAND_writeRegister(expand_register_t reg, uint16_t value)
{
	I2C1_write1ByteRegister(MCP23008_ADDRESS_1, reg, (uint8_t)value);
	I2C1_write1ByteRegister(MCP23008_ADDRESS_2, reg, (uint8_t)(value >> 8));
}

void EXPAND_setOutput(uint16_t pin)
{
	if (pin & 0x00FF)
	{
		uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
		t |= (uint8_t)pin;
		I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, t);
	}
	else
	{
		uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_2, GPIO);
		t |= (uint8_t)(pin >> 8);
		I2C1_write1ByteRegister(MCP23008_ADDRESS_2, OLAT, t);
	}
}

void EXPAND_resetOutput(uint16_t pin)
{
	if (pin & 0x00FF)
	{
		uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
		t &= ~((uint8_t)pin);
		I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, t);
	}
	else
	{
		uint8_t t = I2C1_read1ByteRegister(MCP23008_ADDRESS_2, GPIO);
		t &= ~((uint8_t)(pin >> 8));
		I2C1_write1ByteRegister(MCP23008_ADDRESS_2, OLAT, t);
	}
}

bool EXPAND_togglePin(uint16_t pin)
{
	uint8_t t, pin8b;
	
	if (pin & 0x00FF)
	{
		pin8b = (uint8_t)pin;
		t = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
		t ^= pin8b;
		I2C1_write1ByteRegister(MCP23008_ADDRESS_1, OLAT, t);
	}
	else
	{
		pin8b = (uint8_t)(pin >> 8);
		t = I2C1_read1ByteRegister(MCP23008_ADDRESS_2, GPIO);
		t ^= pin8b;
		I2C1_write1ByteRegister(MCP23008_ADDRESS_2, OLAT, t);
	}
	
	return (t & pin8b);
}

bool EXPAND_readPin(uint16_t pin)
{
	uint16_t loByte = I2C1_read1ByteRegister(MCP23008_ADDRESS_1, GPIO);
	uint16_t hiByte = I2C1_read1ByteRegister(MCP23008_ADDRESS_2, GPIO);
	hiByte = hiByte << 8;
	return (bool)((hiByte | loByte) & pin);
}

#endif /* TWO_MODULE */

