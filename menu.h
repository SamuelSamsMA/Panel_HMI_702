/* 
 * File:   menu.h
 * Author: Samuel Muñoz Alguilar
 *
 * Created on 15 de febrero de 2026, 03:19 PM
 */

#ifndef MENU_H
#define	MENU_H

#include <stdbool.h>
#include "keyboard_5x4.h"
#include "rtc_ds3231.h"


#define PAINT_NOTHING			0
#define PAINT_TIME				(1<<0)
#define PAINT_DATE				(1<<1)
#define PAINT_TITLE				(1<<2)
#define PAINT_OPTIONS			(1<<3)
#define PAINT_INDICATOR			(1<<4)
#define PAINT_DIGITAL_OUTPUTS	(1<<5)
#define PAINT_ALL				0xFFFF

//
// Types of text strings to show when editing a boolean value
//
typedef enum {
	SI_NO, ENCENDIDO_APAGADO, ON_OFF, AUTO_MANUAL, RAPIDO_LENTO
} bool_string;


/****************************************************************************
 *							 EDIT_TIME_PARAMS
 * Descripción:
 *		Datos necesarios para iniciar una edición de fecha u hora en el menú
 * Variables:
 *		rtc_time_t initialValue:
 *			Valor inicial de la fecha u hora a editar.
 *		int cx, cy:
 *			Coordenadas en pantalla del extremo derecho del texto a mostrar.
 *		void (*saveChanges)(rtc_time_t*):
 *			Puntero a la función que guarde el nuevo valor en memoria.
 *		bool date_nTime:
 *			Tipo de dato a editar -> true: fecha / false: hora.
 ***************************************************************************/
typedef struct {
	rtc_time_t initialValue;
    int cx, cy;
	void (*saveChanges)(rtc_time_t*);
	bool date_nTime;
} EDIT_TIME_PARAMS;


/****************************************************************************
 *							 EDIT_INT_PARAMS
 * Descripción:
 *		Datos necesarios para iniciar una edición de número entero en el menú
 * Variables:
 *		int initialValue:
 *			Valor inicial del número a editar.
 *		int cx, cy:
 *			Coordenadas en pantalla del extremo derecho del texto a mostrar.
 *		void (*saveChanges)(int*):
 *			Puntero a la función que guarde el nuevo valor en memoria.
 *		int vmax:
 *			Valor máximo que se podrá ingresar.
 *		int vmin:
 *			Valor mínimo que se podrá ingresar.
 ***************************************************************************/
typedef struct {
	int initialValue;
	int cx, cy;
	void (*saveChanges)(int*);
	int vmax, vmin;
} EDIT_INT_PARAMS;


/****************************************************************************
 *							 EDIT_BOOL_PARAMS
 * Descripción:
 *		Datos necesarios para iniciar una edición de dato booleano en el menú
 * Variables:
 *		bool initialValue:
 *			Valor lógico inicial.
 *		int cx, cy:
 *			Coordenadas en pantalla del extremo derecho del texto a mostrar.
 *		void (*saveChanges)(bool):
 *			Puntero a la función que guarde el nuevo valor en memoria.
 *		bool_string text:
 *			Este valor indica a la función las cadenas de texto
 *			predeterminadas que deberá imprimir en pantalla para indicar
 *			el estado lógico de la variable.
 ***************************************************************************/
typedef struct {
	bool initialValue;
	int cx, cy;
	void (*saveChanges)(bool);
	bool_string text;
} EDIT_BOOL_PARAMS;


//
// Cada una de estas funciones representa un submenú por el cual se
// puede navegar.
//
void MENU_start(key_t key, int paint, void *arg);

	void MENU_options(key_t key, int paint, void *arg);

		void MENU_configuration(key_t key, int paint, void *arg);

		void MENU_about(key_t key, int paint, void *arg);


//
// Funciones dedicadas a la edición de distintos tipos de datos
//
void EDIT_integer(key_t key, void* p);

void EDIT_time(key_t key, void* p);

//void EDIT_time_HHMM(key_t key, void* p);
//
void EDIT_bool(key_t key, void* p);


//
// Funciones para imprimir tipos de datos especiales o formatos que
// la función 'printf' no soporta.
//
void PRINT_bool_rightAlign(bool logicValue, bool_string text,
		int cx, int cy);

void PRINT_int_rightAlign(int value, int cx, int cy);

void PRINT_string_centered(char* str, int cy);

void PRINT_string_rightAlign(char* str, int cx, int cy);

void PRINT_date_rightAlign(rtc_time_t* t, int cx, int cy);

void PRINT_time_rightAlign(rtc_time_t* t, int cx, int cy);

void PRINT_HHMM_rightAlign(rtc_time_t* t, int cx, int cy);


#endif	/* MENU_H */

