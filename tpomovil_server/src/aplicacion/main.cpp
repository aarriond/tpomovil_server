/*
 * Copyright 2022 NXP
 * NXP confidential.
 * This software is owned or controlled by NXP and may only be used strictly
 * in accordance with the applicable license terms.  By expressly accepting
 * such terms or by downloading, installing, activating and/or otherwise using
 * the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to
 * be bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software.
 */

#include <cr_section_macros.h>
#include "main.h"

// TODO: insert other include files here

// TODO: insert other definitions and declarations here

int main(void) {

    // TODO: insert code here
	inicializacion();
	T_LEDR.TimerStart( 10, LedRojoCallback, Timer::DEC);
	T_LEDV.TimerStart( 5, LedVerdeCallback, Timer::DEC);
/*
	T_LEDR = 10;
	T_LEDV = 5;
*/
    // Force the counter to be placed into memory
    volatile static int i = 0 ;
    // Enter an infinite loop, just incrementing a counter
    while(1) {
        i++ ;
        // "Dummy" NOP to allow source level single
        // stepping of tight while() loop
        __asm volatile ("nop");
        T_LEDR.TmrEvent();
        T_LEDV.TmrEvent();
/*
        if(!T_LEDR){
        	T_LEDR = 10;
        	g_out2.SetTogglePin();
        }
        if(!T_LEDV){
        	T_LEDV = 5;
        	g_out0.SetTogglePin();
        }
*/
    }
    return 0 ;
}
