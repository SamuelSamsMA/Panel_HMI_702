/* 
 * File:   keyboard_5x4.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on January 29, 2026, 8:36 AM
 */

#ifndef KEYBOARD_5X4_H
#define	KEYBOARD_5X4_H


// Key codes
typedef enum {
	KEY_0, KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9,
	KEY_SET, KEY_ESC, KEY_CLR, KEY_ENT, KEY_LEFT, KEY_RIGHT, KEY_UP, KEY_DOWN,
	KEY_ALM, KEY_SIGN, NULL_KEY, ERROR_KEY
} key_t;


key_t KEYBOARD_scan(void);


#endif	/* KEYBOARD_5X4_H */

