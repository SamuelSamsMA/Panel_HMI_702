/* 
 * File:   main.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on January 28, 2026, 2:21 PM
 */

#ifndef MAIN_H
#define	MAIN_H

#include "keyboard_5x4.h"
#include "rtc_ds3231.h"


typedef union {
	unsigned int all;
	struct {
//		unsigned controlProcess : 1;
		unsigned updateScreen	: 1;
		unsigned screenPointer	: 1;
		unsigned keyboardEvent	: 1;
		unsigned readRTC		: 1;
	};
} TASKS;


typedef struct {
	void (*screen)(key_t, int, void*);
	void (*edit)(key_t, void*);
	rtc_time_t time;
} APP_DATA;



void initApp(void);


void KEYBOARD_event(void);
void GLCD_pointerInterrupt(void);
void RTC_interrupt(void);

#endif	/* MAIN_H */

