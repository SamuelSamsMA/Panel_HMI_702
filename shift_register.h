/* 
 * File:   shift_register.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on January 22, 2026, 12:40 AM
 */

#ifndef SHIFT_REGISTER_H
#define	SHIFT_REGISTER_H

#include <stdint.h>
#include <stdbool.h>


// Pin assignment
#define GLCD_RS         (1U << 0)
#define GLCD_EN         (1U << 1)
#define GLCD_DB0        (1U << 2)
#define GLCD_DB1        (1U << 3)
#define GLCD_DB2        (1U << 4)
#define GLCD_DB3        (1U << 5)
#define GLCD_DB4        (1U << 6)
#define GLCD_DB5        (1U << 7)
#define GLCD_DB6        (1U << 8)
#define GLCD_DB7        (1U << 9)
#define GLCD_CS1        (1U << 10)
#define GLCD_RST        (1U << 11)
#define GLCD_CS2        (1U << 12)
#define GLCD_CS3        (1U << 13)
#define GLCD_LED		(1U << 14)


/**
 * @Description
 *	Initializes all shift register outputs to a low state
 */
void SHIFT_initialize(void);


/**
 * @description
 *		Changes the logic state of one or more outputs at time.
 * 
 * @param mask
 *		word whose high bits indicate the outputs to be updated.
 * 
 * @param value
 *		true: set output / false: reset output
 * 
 * @example
 *		register outputs: '0010 1101 0001 1001' (before)
 * 
 *		SHIFT_setWithMask(0x82C0, 1)
 *
 *		register outputs: '1010 1111 1101 1001' (after)
 *						   ^      ^  ^^
 */
void SHIFT_setWithMask(uint16_t mask, bool value);


/**
 * @description
 *		Change the state of all register outputs
 * 
 * @param output
 *		new value of outputs
 */
void SHIFT_set(uint16_t output);


/**
 * @description
 *		Get the state of all register outputs
 * @return
 *		the current state of digital outputs
 */
uint16_t SHIFT_get(void);


#endif	/* SHIFT_REGISTER_H */

