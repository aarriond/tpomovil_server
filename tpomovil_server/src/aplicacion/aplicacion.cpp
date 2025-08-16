/*
 * aplicacion.cpp
 *
 *  Created on: 16 jun. 2025
 *      Author: Gabriel
 */

#include "main.h"


void LedRojoCallback(void){
	g_out2.SetTogglePin();
	T_LEDR.TimerStart( 10, LedRojoCallback, Timer::DEC);
}

void LedVerdeCallback(void){
	g_out0.SetTogglePin();
	T_LEDV.TimerStart( 5, LedVerdeCallback, Timer::DEC);
}


void MiFuncionSysTickCallback(void){

	for (PerifericoTemporizado* q : PerifericoTemporizado::m_ListaDePerifericos )
		q->handlerDelPeriferico();

}

