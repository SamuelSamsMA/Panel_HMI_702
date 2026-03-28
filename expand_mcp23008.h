/* 
 * File:   expand_mcp23008.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on 21 de marzo de 2026, 02:41 PM
 */

#ifndef EXPAND_MCP23008_H
#define	EXPAND_MCP23008_H

#include <stdint.h>
#include <stdbool.h>


#define ONE_MODULE
#ifndef ONE_MODULE
#define TWO_MODULE
#endif

#define PIN_0	0x0001
#define PIN_1	0x0002
#define PIN_2	0x0004
#define PIN_3	0x0008
#define PIN_4	0x0010
#define PIN_5	0x0020
#define PIN_6	0x0040
#define PIN_7	0x0080
#ifdef TWO_MODULE
#define PIN_8	0x0100
#define PIN_9	0x0200
#define PIN_10	0x0400
#define PIN_11	0x0800
#define PIN_12	0x1000
#define PIN_13	0x2000
#define PIN_14	0x4000
#define PIN_15	0x8000
#endif


//
// Register addresses
//
typedef enum {
	IODIR, IPOL, GPINTEN, DEFVAL, INTCON, IOCON, GPPU, INTF, INTCAP, GPIO, OLAT
} expand_register_t;


#ifdef ONE_MODULE

void EXPAND_initialize(uint8_t ioDirection, uint8_t output);

uint8_t EXPAND_readRegister(expand_register_t reg);

void EXPAND_writeRegister(expand_register_t reg, uint8_t value);

void EXPAND_setOutput(uint8_t pin);

void EXPAND_resetOutput(uint8_t pin);

bool EXPAND_togglePin(uint8_t pin);

bool EXPAND_readPin(uint8_t pin);

#endif

#ifdef TWO_MODULE

void EXPAND_initialize(uint16_t ioDirection, uint16_t output);

uint16_t EXPAND_readRegister(expand_register_t reg);

void EXPAND_writeRegister(expand_register_t reg, uint16_t value);

void EXPAND_setOutput(uint16_t pin);

void EXPAND_resetOutput(uint16_t pin);

bool EXPAND_togglePin(uint16_t pin);

bool EXPAND_readPin(uint16_t pin);

#endif


#endif	/* EXPAND_MCP23008_H */

