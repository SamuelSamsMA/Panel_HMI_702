#include "mcc_generated_files/system.h"
#include "mcc_generated_files/spi1.h"
#include "mcc_generated_files/pin_manager.h"
#include "shift_register.h"

#ifndef FCY
#define FCY _XTAL_FREQ/2
#endif
#include <libpic30.h>


static uint16_t registerOutputs;


void SHIFT_initialize(void)
{
	RCLK_SetLow();
	SHIFT_set(0);			// Clear all outputs
}


void SHIFT_setWithMask(uint16_t mask, bool value)
{
    uint16_t temp;

    if (value)
        temp = registerOutputs | mask;
    else
        temp = registerOutputs & (~mask);
    
    SHIFT_set(temp);
}


void SHIFT_set(uint16_t output)
{
	SPI1_Exchange16bit(output);
	
	RCLK_SetHigh();
	__delay_us(2);
	RCLK_SetLow();
	
	registerOutputs = output;
}


uint16_t SHIFT_get(void)
{
	return registerOutputs;
}

