/*
 * inicializacion.cpp
 *
 *  Created on: 14 jun. 2025
 *      Author: Gabriel
 */

#include "main.h"


Timer T_LEDR;
Timer T_LEDV;

//!< Leds del stick
Gpio g_out0( Gpio::PORT1 , 0 , Gpio::PUSHPULL ,  Gpio::OUTPUT , Gpio::HIGH );
Gpio g_out1( Gpio::PORT1 , 1 , Gpio::PUSHPULL ,  Gpio::OUTPUT , Gpio::HIGH );
Gpio g_out2( Gpio::PORT1 , 2 , Gpio::PUSHPULL ,  Gpio::OUTPUT , Gpio::HIGH );

//!< Botones del stick
Gpio g_in0(Gpio::PORT0,4,Gpio::PUSHPULL,Gpio::INPUT, Gpio::LOW);
Gpio g_in1(Gpio::PORT0,12,Gpio::PUSHPULL,Gpio::INPUT, Gpio::LOW);



void inicializacion(void){
	inicOScilador();
	SysTick_InstalarCallback(MiFuncionSysTickCallback);
	Inicializar_SysTick(FREQ_SYSTICK);
	g_out0.SetPin();
	g_out1.SetPin();
	g_out2.SetPin();

}
