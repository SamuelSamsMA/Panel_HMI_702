#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <limits.h>
#include "mcc_generated_files/tmr2.h"
#include "menu.h"
#include "main.h"
#include "glcd_ks0108.h"
#include "expand_mcp23008.h"


extern volatile TASKS tasks;
extern APP_DATA appData;
const char cIndicator = '~' + 7;


const char* stringsForBool[5][2] = {
	{"SI",			"NO"},
	{"ENCENDIDO",	"APAGADO"},
	{"ON",			"OFF"},
	{"AUTO",		"MANUAL"},
	{"RAPIDO",		"LENTO"}
};


void MENU_start(key_t key, int paint, void *arg)
{
	static int indicator = 0;
	int prevIndicator = indicator;
	const int identation = 10;
	
	switch (key)
	{
	case KEY_SET:
		appData.screen = MENU_options;
		GLCD_clear();
		tasks.updateScreen = 1;
		return;
		
	case KEY_1: case KEY_2: case KEY_3: case KEY_4: case KEY_5:
	case KEY_6: case KEY_7: case KEY_0:
		indicator = (int)key;
		paint |= PAINT_INDICATOR;
		break;
		
	case KEY_RIGHT:
		if (indicator < 7)
			indicator++;
		else
			indicator = 0;
		paint |= PAINT_INDICATOR;
		break;
		
	case KEY_LEFT:
		if (indicator > 0)
			indicator--;
		else
			indicator = 7;
		paint |= PAINT_INDICATOR;
		break;	
		
	case KEY_SIGN:
	{
		GLCD_moveCursor(identation + (indicator * 2), 4);
		bool activado = EXPAND_togglePin(1 << indicator);
		if (activado)
			printf("%c", '~' + 5);
		else
			printf("%c", '~' + 8);
	}	
		break;
	
	default:
		break;
	}
	
	if (paint & PAINT_OPTIONS)
	{
		int outputs = EXPAND_readRegister(GPIO);
		
		for(int i = 0; i < 8; i++)
		{
			// Imprime las casillas de acuerdo al estado lógico de cada
			// salida digital.
			// Si la salida está encendida, imprime un cuadro lleno;
			// si la salida está apagada, imprime un cuadro vació.
			GLCD_moveCursor(identation + (i * 2), 4);
			char casilla;
			if (outputs & (1 << i))
				casilla = '~' + 5;		// Casilla llena
			else
				casilla = '~' + 8;		// Casilla vacía
			printf("%c", casilla);
			
			// Imprime los números debajo de las casillas.
			GLCD_moveCursor(identation + (i * 2), 5);
			printf("%c", '0' + i);
		}
		
		PRINT_string_rightAlign("MENU:", 32, 7);
		GLCD_negativeColor();
		PRINT_string_rightAlign("(SET)", 32, 8);
		GLCD_resetColor();
	}
	
	if (paint & PAINT_INDICATOR)
	{
		GLCD_moveCursor(identation - 1 + (prevIndicator * 2), 4);
		printf("%c", ' ');
		GLCD_moveCursor(identation - 1 + (indicator * 2), 4);
		printf("%c", cIndicator);
	}
	
	if (paint & PAINT_TIME)
		PRINT_time_rightAlign(&appData.time, 12, 1);
	
	if (paint & PAINT_DATE)
		PRINT_date_rightAlign(&appData.time, 28, 1);
}


void MENU_options(key_t key, int paint, void *arg)
{
	// Indicator es la flecha que indica la opción activa para la
	// navegación en el menú.
	static int indicator = 1;
	int prevIndicator = indicator;
	const int nOptions = 3;
	const char* strOptions[3] = {
		"CONFIGURACION",
		"ACERCA DE",
		"REGRESAR"
	};
	
	switch (key)
	{
	case NULL_KEY:
		break;
		
	case KEY_ESC:
		appData.screen = MENU_start;
		tasks.updateScreen = 1;
		GLCD_clear();
		indicator = 1;
		return;
		
	case KEY_UP:
		if (indicator > 1)
		{ /* Sube al apuntador una posición */
			indicator--;
			paint |= PAINT_INDICATOR;
		}
		break;
		
	case KEY_DOWN:
		if (indicator < nOptions)
		{ /* Baja al apuntador una posición */
			indicator++;
			paint |= PAINT_INDICATOR;
		}
		break;
		
	case KEY_ENT:
		switch (indicator)
		{
//		case 1:
//			appData.screen = MENU_programas;
//			copiarPrograma(&appData.programas[num_programa], &pTemp);
//			break;
		case 1:
			appData.screen = MENU_configuration;
			break;
		case 2:
			appData.screen = MENU_about;
			break;
		case 3:
			appData.screen = MENU_start;
			indicator = 1;
			break;
		}
		tasks.updateScreen = 1;
		GLCD_clear();
		break;
	
	default:
		break;
	} /* switch (key) */
	
	if (paint & PAINT_TITLE)
	{
		GLCD_negativeColor();
		PRINT_string_centered(" MENU ", 1);
		GLCD_resetColor();
	}
	
	if (paint & PAINT_OPTIONS)
	{
		GLCD_moveCursor(2, 2);
		printf("%s", strOptions[0]);
		GLCD_moveCursor(2, 3);
		printf("%s", strOptions[1]);
		GLCD_moveCursor(2, 4);
		printf("%s", strOptions[2]);
//		GLCD_moveCursor(2, 5);
//		printf("%s", strOptions[3]);
	}
	
	if (paint & PAINT_INDICATOR)
	{
		GLCD_moveCursor(1, prevIndicator + 1);
		GLCD_printChar(' ');
		GLCD_moveCursor(1, indicator + 1);
		GLCD_printChar(cIndicator);
	}
}


void MENU_configuration(key_t key, int paint, void *arg)
{
	static int indicator = 1;
	int prevIndicator = indicator;
	const int nOptions = 3;
	const char* strOptions[3] = {
		"HORA:",
		"FECHA:",
		"REGRESAR"
	};
	
	switch (key)
	{
	case NULL_KEY:
		break;
		
	case KEY_ESC:
		appData.screen = MENU_options;
		tasks.updateScreen = 1;
		GLCD_clear();
		indicator = 1;
		return;
		
	case KEY_UP:
		if (indicator > 1)
		{ /* Sube al apuntador una posición */
			indicator--;
			paint |= PAINT_INDICATOR;
		}
		break;
		
	case KEY_DOWN:
		if (indicator < nOptions)
		{ /* Baja al apuntador una posición */
			indicator++;
			paint |= PAINT_INDICATOR;
		}
		break;
		
	case KEY_ENT:
		switch (indicator)
		{
		case 1:
		{ /* Inicia edición de la hora actual */
			EDIT_TIME_PARAMS eTime;
			eTime.cx = 32;
			eTime.cy = 2;
			eTime.saveChanges = RTC_writeHMS;
			eTime.date_nTime = false;
			eTime.initialValue.hours = appData.time.hours;
			eTime.initialValue.minutes = appData.time.minutes;
			eTime.initialValue.seconds = appData.time.seconds;
			
			appData.edit = EDIT_time;
			EDIT_time(NULL_KEY, &eTime);
		}
			break;
		case 2:
		{ /* Inicia edición de la fecha actual */
			EDIT_TIME_PARAMS eTime;
			eTime.cx = 32;
			eTime.cy = 3;
			eTime.saveChanges = RTC_writeDMY;
			eTime.date_nTime = true;
			eTime.initialValue.date = appData.time.date;
			eTime.initialValue.month = appData.time.month;
			eTime.initialValue.year = appData.time.year;
			
			appData.edit = EDIT_time;
			EDIT_time(NULL_KEY, &eTime);
		}
			break;
		case 3:
			appData.screen = MENU_options;
			tasks.updateScreen = 1;
			GLCD_clear();
			indicator = 1;
			break;
		}
		break;
		
	default:
		break;
	} /* switch (key) */
	
	if (paint & PAINT_TITLE)
	{
		GLCD_negativeColor();
		PRINT_string_centered(" CONFIGURACION ", 1);
		GLCD_resetColor();
	}
	
	if (paint & PAINT_OPTIONS)
	{
		GLCD_moveCursor(2, 2);
		printf("%s", strOptions[0]);
		PRINT_time_rightAlign(&appData.time, 32, 2);
		
		GLCD_moveCursor(2, 3);
		printf("%s", strOptions[1]);
		PRINT_date_rightAlign(&appData.time, 32, 3);
		
		GLCD_moveCursor(2, 4);
		printf("%s", strOptions[2]);
	}
	
	if (paint & PAINT_INDICATOR)
	{
		GLCD_moveCursor(1, prevIndicator + 1);
		GLCD_printChar(' ');
		GLCD_moveCursor(1, indicator + 1);
		GLCD_printChar(cIndicator);
	}
}


void MENU_about(key_t key, int paint, void *arg)
{
	switch (key)
	{
	case KEY_ESC:
		appData.screen = MENU_options;
		tasks.updateScreen = 1;
		GLCD_clear();
		return;
		
	default:
		break;
	}
	
	if (paint & PAINT_TITLE)
	{
		GLCD_negativeColor();
		PRINT_string_centered(" ACERCA DE ", 1);
		GLCD_resetColor();
		
		GLCD_moveCursor(2, 3);
		printf("FIRMWARE: 1.0.0");
		GLCD_moveCursor(2, 4);
		printf("FECHA DE FABRICACION: 19/02/26");
		GLCD_moveCursor(2, 5);
		printf("DISE%cADO EN TOCHTEPEC, PUEBLA.", '~' + 6);
		GLCD_moveCursor(2, 7);
		printf("CONTACTO: ING. SAMUEL MU%cOZ A.", '~' + 6);
		GLCD_moveCursor(2, 8);
		printf("TEL. CELULAR: xxx xxx xxxx");
	}
}


////////////////////////////////////////////////////////////////////////////
//
//								EDIT functions
//
////////////////////////////////////////////////////////////////////////////


void EDIT_integer(key_t key, void* p)
{
	EDIT_INT_PARAMS* eip = (EDIT_INT_PARAMS*)p;
	static int valorTemporal;
	static EDIT_INT_PARAMS ini;
	const int nDigitosMax = 5;		// Valor máximo permitido: 32767
	
	if (eip != NULL)
	{ /* Configuración de una nueva edición */
		valorTemporal = 0;
		
		ini.cx = eip->cx;
		ini.cy = eip->cy;
		ini.saveChanges = eip->saveChanges;
		ini.initialValue = eip->initialValue;
		ini.vmax = eip->vmax;
		ini.vmin = eip->vmin;
		
		// Deja al puntero en la posición de las unidades para inidicar que se
		// está ejecutando una edición de valor.
		GLCD_movePointer(ini.cx, ini.cy);
		GLCD_startPointer();
	} /* Configuración de una nueva edición */
	
	switch (key)
	{
	case NULL_KEY:
		break;
		
	case KEY_ESC:
		appData.edit = NULL;
		GLCD_stopPointer();
		valorTemporal = ini.initialValue;
		break;
		
	case KEY_ENT:
		appData.edit = NULL;
		GLCD_stopPointer();
		ini.saveChanges(&valorTemporal);
		break;
		
	case KEY_LEFT:	// Borrar el último dígito
		valorTemporal /= 10;
		break;
		
	case KEY_1: case KEY_2: case KEY_3: case KEY_4: case KEY_5:
	case KEY_6: case KEY_7: case KEY_8: case KEY_9: case KEY_0:
	{
		long vProximo = (valorTemporal * 10L) + (long)key;
		
		if ((vProximo <= (long)ini.vmax) && (vProximo >= (long)ini.vmin))
			valorTemporal = (int)vProximo;
	}
		break;
	default:
		break;
	} /* switch (key) */
	
	// Limpia el espacio para escribir una nueva cifra
	GLCD_moveCursor(ini.cx - nDigitosMax + 1, ini.cy);
	printf("     ");

	PRINT_int_rightAlign(valorTemporal, ini.cx, ini.cy);
}


void EDIT_time(key_t key, void* p)
{
	EDIT_TIME_PARAMS* etp = (EDIT_TIME_PARAMS*)p;
    static uint8_t temp[3], vmax[3];
	static EDIT_TIME_PARAMS ini;
	static uint8_t iCursor;
	
	if (etp != NULL)
	{ /* Configuración de una nueva edición */
		ini.cx = etp->cx;
		ini.cy = etp->cy;
		ini.saveChanges = etp->saveChanges;
        ini.date_nTime = etp->date_nTime;
        
        if(ini.date_nTime)
        {
			temp[0] = ini.initialValue.date = etp->initialValue.date;
			temp[1] = ini.initialValue.month = etp->initialValue.month;
			temp[2] = ini.initialValue.year = etp->initialValue.year;
			// Valores máximos para fecha, mes y año respectivamente
			vmax[0] = 31;
			vmax[1] = 12;
			vmax[2] = 99;
        }
		else
		{
			temp[0] = ini.initialValue.hours = etp->initialValue.hours;
			temp[1] = ini.initialValue.minutes = etp->initialValue.minutes;
			temp[2] = ini.initialValue.seconds = etp->initialValue.seconds;
			// Valores máximos para horas, minutos y segundos respectivamente
			vmax[0] = 23;
			vmax[1] = 59;
			vmax[2] = 59;
		}
		iCursor = 0;
		GLCD_movePointer(ini.cx - 7, ini.cy);
		GLCD_startPointer();
	} /* Configuración de una nueva edición */
	
	switch(key)
	{
	case NULL_KEY:
		break;
			
	case KEY_ESC:
		appData.edit = NULL;
		GLCD_stopPointer();
		if (ini.date_nTime)
		{	/* Restaura la fecha inicial */
			temp[0] = ini.initialValue.date;
			temp[1] = ini.initialValue.month;
			temp[2] = ini.initialValue.year;
		}	/* Restaura la fecha inicial */
		else
		{	/* Restaura la hora inicial */
			temp[0] = ini.initialValue.hours;
			temp[1] = ini.initialValue.minutes;
			temp[2] = ini.initialValue.seconds;
		}	/* Restaura la hora inicial */
		break;
		
	case KEY_ENT:
		appData.edit = NULL;
		GLCD_stopPointer();
		if (ini.date_nTime)
		{
			rtc_time_t t;
			t.date = temp[0];
			t.month = temp[1];
			t.year = temp[2];
			ini.saveChanges(&t);
		}
		else
		{
			rtc_time_t t;
			t.hours = temp[0];
			t.minutes = temp[1];
			t.seconds = temp[2];
			ini.saveChanges(&t);
		}
		break;
		
	case KEY_LEFT:
		(iCursor > 0) ? (iCursor--) : (iCursor = 5);
		break;
		
	case KEY_RIGHT:
		(iCursor < 5) ? (iCursor++) : (iCursor = 0);
		break;
		
	case KEY_0: case KEY_1: case KEY_2: case KEY_3: case KEY_4:
	case KEY_5: case KEY_6: case KEY_7: case KEY_8: case KEY_9:
	{
		int vProximo;
		int indice = iCursor / 2;
		int unidades = temp[indice] % 10;
		int decenas = temp[indice] / 10;
		
		if ((iCursor % 2) == 0)
		{
			int decenasMax = vmax[indice] / 10;
			if (key == decenasMax)
				vProximo = (10 * key);
			else
				vProximo = (10 * key) + unidades;
		}
		else
		{
			vProximo = (decenas * 10) + key;
		}
		
		if (vProximo <= vmax[indice])
		{
			temp[indice] = vProximo;
			(iCursor < 5) ? (iCursor++) : (iCursor = 0);
		}
	}
		break;
	default:
		break;
	} // switch(key)
	
	const int sizeOfStr = 8;
	char separador;
	(ini.date_nTime == true) ? (separador = '/') : (separador = ':');

	GLCD_moveCursor(ini.cx - sizeOfStr + 1, ini.cy);

	printf("%02d%c%02d%c%02d", temp[0], separador,
							   temp[1], separador,
							   temp[2]);
	
	// Mueve el apuntador en la posición que le corresponde
	int offset;
	switch(iCursor)
	{
		case 0: offset = 7; break; 
		case 1: offset = 6; break; 
		case 2: offset = 4; break;
		case 3: offset = 3; break;
		case 4: offset = 1; break;
		case 5: offset = 0; break;
	}
	GLCD_movePointer(ini.cx - offset, ini.cy);
}


void EDIT_bool(key_t key, void* p)
{
	EDIT_BOOL_PARAMS* ebp = (EDIT_BOOL_PARAMS*)p;
	
	// Guarda el valor mientras se edita el dato, si se presiona ENTER,
	// este valor se guardará en memoria definitivamente
	static bool valorTemporal;
	// Guarda los datos necesarios para llevar a cabo la edición
	static EDIT_BOOL_PARAMS ini;
	
	if (ebp != NULL)
	{ /* Configuración de una nueva edición */
		ini.cx = ebp->cx;
		ini.cy = ebp->cy;
		ini.saveChanges = ebp->saveChanges;
		ini.initialValue = ebp->initialValue;
		ini.text = ebp->text;
		
		valorTemporal = ini.initialValue;
		
		GLCD_movePointer(ini.cx, ini.cy);
		GLCD_startPointer();
	} /* Configuración de una nueva edición */
	
	bool limpiarFlechas = false;
	
	switch (key)
	{
	case NULL_KEY:
		break;
			
	case KEY_ESC:
		appData.edit = NULL;
		GLCD_stopPointer();
		valorTemporal = ini.initialValue;
		limpiarFlechas = true;
		break;
		
	case KEY_ENT:
		appData.edit = NULL;
		GLCD_stopPointer();
		ini.saveChanges(valorTemporal);
		limpiarFlechas = true;
		break;
		
	case KEY_LEFT: case KEY_RIGHT:
		valorTemporal = !valorTemporal;
		break;
		
	default:
		break;
	} /* switch (key) */
	
	static int longerStr;
	
	if (ebp != NULL)
	{ /* Imprimir las flechas < > */
		int lenTrue = strlen(stringsForBool[ini.text][0]);
		int lenFalse = strlen(stringsForBool[ini.text][1]);
		longerStr = ((lenTrue > lenFalse) ? lenTrue : lenFalse);
		GLCD_moveCursor(ini.cx - longerStr - 1, ini.cy);
		GLCD_printChar('<');
		GLCD_moveCursor(ini.cx, ini.cy);
		GLCD_printChar('>');
	}
	
	if (!limpiarFlechas)
		PRINT_bool_rightAlign(valorTemporal, ini.text, ini.cx - 1, ini.cy);
	else
	{
		GLCD_moveCursor(ini.cx - longerStr - 1, ini.cy);
		GLCD_printChar(' ');
		GLCD_printChar(' ');
		PRINT_bool_rightAlign(valorTemporal, ini.text, ini.cx, ini.cy);
	}
}


////////////////////////////////////////////////////////////////////////////
//
//								PRINT functions
//
////////////////////////////////////////////////////////////////////////////


void PRINT_bool_rightAlign(bool logicValue, bool_string text,
		int cx, int cy)
{
	char* stringToPrint = NULL;
	int prevStringLenght, currentStringLenght;
	
	if (logicValue)
	{
		stringToPrint = (char*)stringsForBool[text][0];
		currentStringLenght = strlen(stringsForBool[text][0]);
		prevStringLenght = strlen(stringsForBool[text][1]);
	}
	else
	{
		stringToPrint = (char*)stringsForBool[text][1];
		currentStringLenght = strlen(stringsForBool[text][1]);
		prevStringLenght = strlen(stringsForBool[text][0]);
	}
	
	// Limpia el texto anterior para escribir uno nuevo
	GLCD_moveCursor(cx - prevStringLenght + 1, cy);
	for (int i = 0; i < prevStringLenght; i++)
		GLCD_printChar(' ');
	
	// Escribe el texto correspondiente al valor booleano actual
	GLCD_moveCursor(cx - currentStringLenght + 1, cy);
	printf("%s", stringToPrint);
}

void PRINT_int_rightAlign(int value, int cx, int cy)
{
	char str[7];
	int bytesWritten = sprintf(str, "%d", value);
	GLCD_moveCursor(cx - bytesWritten + 1, cy);
	printf("%s", str);
}

void PRINT_string_centered(char* str, int cy)
{
	int cx = ((TOTAL_COLUMNS - strlen(str)) / 2) + 1;
	GLCD_moveCursor(cx, cy);
	printf("%s", str);
}

void PRINT_string_rightAlign(char* str, int cx, int cy)
{
	int x = cx - strlen(str) + 1;
	GLCD_moveCursor(x, cy);
	printf("%s", str);
}

void PRINT_date_rightAlign(rtc_time_t* t, int cx, int cy)
{
	const int strLen = 8;
	GLCD_moveCursor(cx - strLen + 1, cy);
	printf("%02d/%02d/%02d", t->date, t->month, t->year);
}

void PRINT_time_rightAlign(rtc_time_t* t, int cx, int cy)
{
	const int strLen = 8;
	GLCD_moveCursor(cx - strLen + 1, cy);
	printf("%02d:%02d:%02d", t->hours, t->minutes, t->seconds);
}

void PRINT_HHMM_rightAlign(rtc_time_t* t, int cx, int cy)
{
	const int strLen = 5;
	GLCD_moveCursor(cx - strLen + 1, cy);
	printf("%02d:%02d", t->hours, t->minutes);
}

