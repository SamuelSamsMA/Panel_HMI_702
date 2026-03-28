#include "mcc_generated_files/system.h"
#include "i2c_master.h"
#include "rtc_ds3231.h"

//
// I2C physical address
//
const i2c_address_t DS3231_ADDRESS = 0xD0;



static uint8_t bcd_to_binary(uint8_t num)
{
  return ((num >> 4) * 10 + (num & 0x0F));
}

static uint8_t binary_to_bcd(uint8_t num)
{
  return (uint8_t)(((num / 10) << 4) + (num % 10));
}


void RTC_initialize(void)
{
	I2C1_write1ByteRegister(DS3231_ADDRESS, RTC_CONTROL, 0);
}


void RTC_readHMS(rtc_time_t* t)
{
	uint8_t buffer[3];
	I2C1_readNBytes(DS3231_ADDRESS, RTC_SECONDS, buffer, sizeof(buffer));
	
	t->seconds = bcd_to_binary(buffer[0]);
	t->minutes = bcd_to_binary(buffer[1]);
	t->hours = bcd_to_binary(buffer[2]);
}


void RTC_writeHMS(rtc_time_t* t)
{
	uint8_t buffer[] = {
		binary_to_bcd(t->seconds),
		binary_to_bcd(t->minutes),
		binary_to_bcd(t->hours)
	};
	
	I2C1_writeNBytes(DS3231_ADDRESS, RTC_SECONDS, buffer, sizeof(buffer));
}


void RTC_readDMY(rtc_time_t* t)
{
	uint8_t buffer[3];
	I2C1_readNBytes(DS3231_ADDRESS, RTC_DATE, buffer, sizeof(buffer));
	
	t->date = bcd_to_binary(buffer[0]);
	t->month = bcd_to_binary(buffer[1]);
	t->year = bcd_to_binary(buffer[2]);
}


void RTC_writeDMY(rtc_time_t* t)
{
	uint8_t buffer[] = {
		binary_to_bcd(t->date),
		binary_to_bcd(t->month),
		binary_to_bcd(t->year)
	};
	
	I2C1_writeNBytes(DS3231_ADDRESS, RTC_DATE, buffer, sizeof(buffer));
}


void RTC_time_to_minutes(rtc_time_t* t, int* minutes)
{
	*minutes = ((int)t->hours * 60) + (int)t->minutes;
}


void RTC_minutes_to_time(rtc_time_t* t, int* minutes)
{
	t->hours = (uint8_t)(*minutes / 60);
	t->minutes = (uint8_t)(*minutes % 60);
}
