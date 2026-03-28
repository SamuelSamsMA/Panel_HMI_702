/* 
 * File:   rtc_ds3231.h
 * Author: Samuel Muñoz Aguilar
 *
 * Created on February 13, 2026, 11:03 AM
 */

#ifndef RTC_DS3231_H
#define	RTC_DS3231_H

#include <stdint.h>
#include <stddef.h>

//
// Structure to read/write time with module
//
typedef struct {
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t date;
	uint8_t month;
	uint8_t year;
} rtc_time_t;


//
// Register addresses
//
typedef enum {
	RTC_SECONDS,
	RTC_MINUTES,
	RTC_HOURS,
	RTC_DAY,
	RTC_DATE,
	RTC_MONTH,
	RTC_YEAR,
	RTC_CONTROL = 0x0E,
	RTC_STATUS = 0x0F
} rtc_register_t;


void RTC_initialize(void);

void RTC_readHMS(rtc_time_t* t);

void RTC_writeHMS(rtc_time_t* t);

void RTC_readDMY(rtc_time_t* t);

void RTC_writeDMY(rtc_time_t* t);

void RTC_time_to_minutes(rtc_time_t* t, int* minutes);

void RTC_minutes_to_time(rtc_time_t* t, int* minutes);


#endif	/* RTC_DS3231_H */

