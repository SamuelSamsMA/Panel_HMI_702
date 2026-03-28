#include "mcc_generated_files/system.h"
#include "mcc_generated_files/pin_manager.h"
#include "keyboard_5x4.h"

#ifndef FCY
#define FCY _XTAL_FREQ/2
#endif
#include <libpic30.h>


static const key_t keyboard[5][4] = {
	{KEY_ESC,	KEY_SET,	KEY_0,	KEY_7},
	{KEY_ALM,	KEY_RIGHT,	KEY_3,	KEY_8},
	{KEY_DOWN,	KEY_ENT,	KEY_2,	KEY_9},
	{KEY_UP,	KEY_CLR,	KEY_1,	KEY_4},
	{KEY_LEFT,	KEY_SIGN,	KEY_6,	KEY_5}
};


key_t KEYBOARD_scan(void)
{
	__delay_us(25);
	int row;
	
	switch(PORTB & 0x001F)
	{
	case 0x01E:
		row = 0;	break;
	case 0x01D:
		row = 1;	break;
	case 0x01B:
		row = 2;	break;
	case 0x017:
		row = 3;	break;
	case 0x00F:
		row = 4;	break;
	default:
		return ERROR_KEY;
	}
	
	// Disable the external negative interrupts
	IOCNB = IOCNB & 0xFFE0;
	
	key_t key = ERROR_KEY;
	for (int col = 0; col < 4; col++)
	{
		switch (col)
		{
		case 0:
			KB_COL1_SetHigh(); break;
		case 1:
			KB_COL2_SetHigh(); break;
		case 2:
			KB_COL3_SetHigh(); break;
		case 3:
			KB_COL4_SetHigh(); break;
		}
		__delay_us(20);
		
		if ((PORTB | 0xFFE0) == 0xFFFF)
		{ /* Column found */
			key = keyboard[row][col];
			break;
		}
	}
	KB_COL1_SetLow();
	KB_COL2_SetLow();
	KB_COL3_SetLow();
	KB_COL4_SetLow();
	
	// Enable the external negative interrupts
	IOCNB = IOCNB | 0x01F;
	
	return key;
}
