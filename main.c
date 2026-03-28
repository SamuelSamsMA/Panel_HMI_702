#include "mcc_generated_files/system.h"
#include "mcc_generated_files/pin_manager.h"
#include "mcc_generated_files/interrupt_manager.h"
#include "mcc_generated_files/tmr2.h"
#include "mcc_generated_files/spi1.h"
#include "shift_register.h"
#include "glcd_ks0108.h"
#include "i2c_master.h"
#include "expand_mcp23008.h"
#include "menu.h"
#include "main.h"
#include <stdio.h>


volatile TASKS tasks;
APP_DATA appData;


int main(void)
{
	initApp();
	
	while (1)
	{
		if (tasks.updateScreen)
		{
			appData.screen(NULL_KEY, PAINT_ALL, NULL);
			
			tasks.updateScreen = 0;
		}
		else if (tasks.readRTC)
		{
			static uint8_t prevDate = 0;
			RTC_readHMS(&appData.time);
			RTC_readDMY(&appData.time);

			if (appData.screen == MENU_start)
			{
				if (prevDate != appData.time.date)
					appData.screen(NULL_KEY, PAINT_DATE | PAINT_TIME, NULL);
				else
					appData.screen(NULL_KEY, PAINT_TIME, NULL);
			}
			prevDate = appData.time.date;
			
			tasks.readRTC = 0;
		}
		else if (tasks.keyboardEvent)
		{
			key_t key = KEYBOARD_scan();
			
			if (key != ERROR_KEY)
			{
				if (appData.edit != NULL)
						appData.edit(key, NULL);
				else
					appData.screen(key, PAINT_NOTHING, NULL);
			}
			
			tasks.keyboardEvent = 0;
		}
		else if (tasks.screenPointer)
		{
			GLCD_managePointer(TOGGLE);
			
			tasks.screenPointer = 0;
		}
		else
		{
			if (tasks.all)
				continue;
			else
				Idle();
		}
	}
	return 1;
}


void initApp(void)
{
	SYSTEM_Initialize();
	SHIFT_initialize();
	GLCD_initialize();
	I2C1_init(78);
	RTC_initialize();
	EXPAND_initialize(0, 0);
	
	appData.screen = MENU_start;
	appData.edit = NULL;
	
	tasks.updateScreen = 1;
	tasks.screenPointer = 0;
	tasks.keyboardEvent = 0;
	tasks.readRTC = 1;
	
	KB_ROW1_SetInterruptHandler(KEYBOARD_event);
	KB_ROW2_SetInterruptHandler(KEYBOARD_event);
	KB_ROW3_SetInterruptHandler(KEYBOARD_event);
	KB_ROW4_SetInterruptHandler(KEYBOARD_event);
	KB_ROW5_SetInterruptHandler(KEYBOARD_event);
	
	RTC_INT_SetInterruptHandler(RTC_interrupt);
	TMR2_SetInterruptHandler(GLCD_pointerInterrupt);
	INTERRUPT_GlobalEnable();
}


void KEYBOARD_event(void)
{
	tasks.keyboardEvent = 1;
}


void GLCD_pointerInterrupt(void)
{
	tasks.screenPointer = 1;
}


void RTC_interrupt(void)
{
	tasks.readRTC = 1;
}


int write(int handle, void *buffer, unsigned int len)
{
	for (unsigned int i = 0; i < len; i++)
	{
		GLCD_printChar(*(char*) buffer++);
	}
	return (len);
}


