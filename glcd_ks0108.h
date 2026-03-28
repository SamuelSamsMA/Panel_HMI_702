/* 
 * File:   glcd_ks0108.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on January 22, 2026, 1:30 PM
 */

#ifndef GLCD_KS0108_H
#define	GLCD_KS0108_H

#include "shift_register.h"


/**
 * Part of the display.
 */
typedef enum {
	GLCD_ALL_SEGMENTS = 0,	/*! All display at the same time */
	GLCD_SEGMENT1 = 0x3000,	/*! Left part, CS1 */
	GLCD_SEGMENT2 = 0x2400,	/*! Middle part, CS2 */
	GLCD_SEGMENT3 = 0x1400	/*! Right part, CS3 */
} glcd_segment; 

/**
 * Display commands.
 */
typedef enum {
	DISPLAY_ON = 0x3F,		/*! Turn on display */
	DISPLAY_OFF = 0x3E,		/*! Turn off display */
	Y_ADDRESS = 0x40,		/*! Horizontal coordinate per segment [0-63] */
	X_ADDRESS = 0xB8,		/*! Vertical coordinate per segment [0-7] */
	Z_ADDRESS = 0xC0
} glcd_command;

/**
 * Message type.
 */
typedef enum {
	GLCD_COMMAND = 0,		/*! Display command */
	GLCD_DATA = 1			/*! Printable character */
} glcd_data_type;

/**
 * Pointer action.
 */
typedef enum {
	TOGGLE,
	HIDE,
	SHOW
} glcd_pointer;

/**
 * Print mode.
 */
typedef enum {
	PRINT_TEMPORARY,		/*! The character is printed without backing */
	PRINT_PERMANENT			/*! The printed character is saved in the
							 * microcontroller's local memory */
} glcd_print_mode;


// Font definitions
#define TOTAL_COLUMNS	32						// The maximum text length is
#define TOTAL_ROWS		8						// 32 columns by 8 rows
#define TEXT_LENGTH		MAX_COLUMNS*MAX_ROWS	//
#define FONT_WIDTH  	5						// In pixels
#define FONT_HEIGHT		7						// In pixels


/**
 * Turn on the backlight
 */
#define GLCD_lightOn()		SHIFT_setWithMask(GLCD_LED,1)


/**
 * Turn off the backlight
 */
#define GLCD_lightOff()		SHIFT_setWithMask(GLCD_LED,0)


/**
 * Configures the display with 8 bit communication.
 */
void GLCD_initialize(void);


/**
 * Prints a character at the current cursor position.
 * 
 * @param c		Character code
 */
void GLCD_printChar(unsigned char c);


/**
 * Prints a status bar at the current cursor position
 * 
 * @param width		Bar size in characters, from 1 to TOTAL_COLUMNS.
 * @param value		Value of graphic from 0 to 100.
 */
void GLCD_printBar(int width, int value);


/**
 * @definition
 *	The cursor is an invisible position on the screen where
 *	characters are printed and is automatically moved one place
 *	to the right each time one is printed, this to write continuously
 *	on a single line.
 * 
 * @brief Moves the cursor to a new position.
 * 
 * @param colum		Horizontal position form 1 to 32
 * @param row		Vertical position from 1 to 8
 */
void GLCD_moveCursor(int column, int row);


/**
 * Clears all content on the screen.
 */
void GLCD_clear(void);


void GLCD_negativeColor(void);


void GLCD_resetColor(void);


/**
 * @definition
 *	The pointer is a flashing symbol that indicates a position on the screen.
 * 
 * @brief Manages the status and visibility of pointer on the screen.
 * 
 * @param operation		Hide, show or toggle pointer
 */
void GLCD_managePointer(glcd_pointer operation);


/**
 * Makes the pointer blinking
 */
void GLCD_startPointer(void);


/**
 * Hides and stops the pointer
 */
void GLCD_stopPointer(void);


/**
 * Changes the pointer position.
 * 
 * @param colum		Horizontal position form 1 to 32
 * @param row		Vertical position from 1 to 8
 */
void GLCD_movePointer(int column, int row);



#endif	/* GLCD_KS0108_H */

