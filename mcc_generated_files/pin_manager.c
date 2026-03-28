/**
  PIN MANAGER Generated Driver File

  @Company:
    Microchip Technology Inc.

  @File Name:
    pin_manager.c

  @Summary:
    This is the generated manager file for the PIC24 / dsPIC33 / PIC32MM MCUs device.  This manager
    configures the pins direction, initial state, analog setting.
    The peripheral pin select, PPS, configuration is also handled by this manager.

  @Description:
    This source file provides implementations for PIN MANAGER.
    Generation Information :
        Product Revision  :  PIC24 / dsPIC33 / PIC32MM MCUs - 1.171.5
        Device            :  PIC24FJ256GA702
    The generated drivers are tested against the following:
        Compiler          :  XC16 v2.10
        MPLAB 	          :  MPLAB X v6.05
*/

/*
    (c) 2020 Microchip Technology Inc. and its subsidiaries. You may use this
    software and any derivatives exclusively with Microchip products.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
    WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
    BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
    FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
    ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
    THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
    TERMS.
*/


/**
    Section: Includes
*/

#include <xc.h>
#include <stdio.h>
#include "pin_manager.h"

/**
 Section: File specific functions
*/
void (*KB_ROW1_InterruptHandler)(void) = NULL;
void (*KB_ROW3_InterruptHandler)(void) = NULL;
void (*KB_ROW2_InterruptHandler)(void) = NULL;
void (*KB_ROW5_InterruptHandler)(void) = NULL;
void (*KB_ROW4_InterruptHandler)(void) = NULL;
void (*RTC_INT_InterruptHandler)(void) = NULL;

/**
 Section: Driver Interface Function Definitions
*/
void PIN_MANAGER_Initialize (void)
{
    /****************************************************************************
     * Setting the Output Latch SFR(s)
     ***************************************************************************/
    LATA = 0x0000;
    LATB = 0x0000;

    /****************************************************************************
     * Setting the GPIO Direction SFR(s)
     ***************************************************************************/
    TRISA = 0x0010;
    TRISB = 0x1FFF;

    /****************************************************************************
     * Setting the Weak Pull Up and Weak Pull Down SFR(s)
     ***************************************************************************/
    IOCPDA = 0x0000;
    IOCPDB = 0x0000;
    IOCPUA = 0x0000;
    IOCPUB = 0x001F;

    /****************************************************************************
     * Setting the Open Drain SFR(s)
     ***************************************************************************/
    ODCA = 0x0000;
    ODCB = 0x0000;

    /****************************************************************************
     * Setting the Analog/Digital Configuration SFR(s)
     ***************************************************************************/
    ANSA = 0x0000;
    ANSB = 0x1200;
    
    /****************************************************************************
     * Set the PPS
     ***************************************************************************/
    __builtin_write_OSCCONL(OSCCON & 0xbf); // unlock PPS

    RPOR7bits.RP15R = 0x0008;    //RB15->SPI1:SCK1OUT
    RPOR7bits.RP14R = 0x0007;    //RB14->SPI1:SDO1

    __builtin_write_OSCCONL(OSCCON | 0x40); // lock PPS
    
    /****************************************************************************
     * Interrupt On Change: positive
     ***************************************************************************/
    IOCPBbits.IOCPB7 = 1;    //Pin : RB7
    /****************************************************************************
     * Interrupt On Change: negative
     ***************************************************************************/
    IOCNBbits.IOCNB0 = 1;    //Pin : RB0
    IOCNBbits.IOCNB1 = 1;    //Pin : RB1
    IOCNBbits.IOCNB2 = 1;    //Pin : RB2
    IOCNBbits.IOCNB3 = 1;    //Pin : RB3
    IOCNBbits.IOCNB4 = 1;    //Pin : RB4
    /****************************************************************************
     * Interrupt On Change: flag
     ***************************************************************************/
    IOCFBbits.IOCFB0 = 0;    //Pin : RB0
    IOCFBbits.IOCFB1 = 0;    //Pin : RB1
    IOCFBbits.IOCFB2 = 0;    //Pin : RB2
    IOCFBbits.IOCFB3 = 0;    //Pin : RB3
    IOCFBbits.IOCFB4 = 0;    //Pin : RB4
    IOCFBbits.IOCFB7 = 0;    //Pin : RB7
    /****************************************************************************
     * Interrupt On Change: config
     ***************************************************************************/
    PADCONbits.IOCON = 1;    //Config for PORTB
    
    /* Initialize IOC Interrupt Handler*/
    KB_ROW1_SetInterruptHandler(&KB_ROW1_CallBack);
    KB_ROW3_SetInterruptHandler(&KB_ROW3_CallBack);
    KB_ROW2_SetInterruptHandler(&KB_ROW2_CallBack);
    KB_ROW5_SetInterruptHandler(&KB_ROW5_CallBack);
    KB_ROW4_SetInterruptHandler(&KB_ROW4_CallBack);
    RTC_INT_SetInterruptHandler(&RTC_INT_CallBack);
    
    /****************************************************************************
     * Interrupt On Change: Interrupt Enable
     ***************************************************************************/
    IFS1bits.IOCIF = 0; //Clear IOCI interrupt flag
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void __attribute__ ((weak)) KB_ROW1_CallBack(void)
{

}

void __attribute__ ((weak)) KB_ROW3_CallBack(void)
{

}

void __attribute__ ((weak)) KB_ROW2_CallBack(void)
{

}

void __attribute__ ((weak)) KB_ROW5_CallBack(void)
{

}

void __attribute__ ((weak)) KB_ROW4_CallBack(void)
{

}

void __attribute__ ((weak)) RTC_INT_CallBack(void)
{

}

void KB_ROW1_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    KB_ROW1_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void KB_ROW1_SetIOCInterruptHandler(void *handler)
{ 
    KB_ROW1_SetInterruptHandler(handler);
}

void KB_ROW3_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    KB_ROW3_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void KB_ROW3_SetIOCInterruptHandler(void *handler)
{ 
    KB_ROW3_SetInterruptHandler(handler);
}

void KB_ROW2_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    KB_ROW2_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void KB_ROW2_SetIOCInterruptHandler(void *handler)
{ 
    KB_ROW2_SetInterruptHandler(handler);
}

void KB_ROW5_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    KB_ROW5_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void KB_ROW5_SetIOCInterruptHandler(void *handler)
{ 
    KB_ROW5_SetInterruptHandler(handler);
}

void KB_ROW4_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    KB_ROW4_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void KB_ROW4_SetIOCInterruptHandler(void *handler)
{ 
    KB_ROW4_SetInterruptHandler(handler);
}

void RTC_INT_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    RTC_INT_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void RTC_INT_SetIOCInterruptHandler(void *handler)
{ 
    RTC_INT_SetInterruptHandler(handler);
}

/* Interrupt service routine for the IOCI interrupt. */
void __attribute__ (( interrupt, no_auto_psv )) _IOCInterrupt ( void )
{
    if(IFS1bits.IOCIF == 1)
    {
        if(IOCFBbits.IOCFB0 == 1)
        {
            if(KB_ROW1_InterruptHandler) 
            { 
                KB_ROW1_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB0 = 0;  //Clear flag for Pin - RB0

        }
        
        if(IOCFBbits.IOCFB2 == 1)
        {
            if(KB_ROW3_InterruptHandler) 
            { 
                KB_ROW3_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB2 = 0;  //Clear flag for Pin - RB2

        }
        
        if(IOCFBbits.IOCFB1 == 1)
        {
            if(KB_ROW2_InterruptHandler) 
            { 
                KB_ROW2_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB1 = 0;  //Clear flag for Pin - RB1

        }
        
        if(IOCFBbits.IOCFB4 == 1)
        {
            if(KB_ROW5_InterruptHandler) 
            { 
                KB_ROW5_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB4 = 0;  //Clear flag for Pin - RB4

        }
        
        if(IOCFBbits.IOCFB3 == 1)
        {
            if(KB_ROW4_InterruptHandler) 
            { 
                KB_ROW4_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB3 = 0;  //Clear flag for Pin - RB3

        }
        
        if(IOCFBbits.IOCFB7 == 1)
        {
            if(RTC_INT_InterruptHandler) 
            { 
                RTC_INT_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB7 = 0;  //Clear flag for Pin - RB7

        }
        
        
        // Clear the flag
        IFS1bits.IOCIF = 0;
    }
}

