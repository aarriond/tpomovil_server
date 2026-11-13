/*
 * LedsCilindros.cpp
 *
 *  Created on: 21 ago 2026
 *      Author: sofia
 */


#include "main.h"

LedCilindros* g_instanciaCilindros = nullptr;

void LedCilindros::callbackSecuencia()
{
	if (g_instanciaCilindros)
	{
		g_instanciaCilindros->avanzarSecuencia();
	}
}

LedCilindros::LedCilindros(Gpio* ledRGBW[4][4])
{
	for(int cil=0; cil<4; cil++)
	{
		for (int canal=0; canal<4; canal++)
		{
			m_ledsRGBW[cil][canal]=ledRGBW[cil][canal];
			*m_ledsRGBW[cil][canal] = false; // Para arrancar apagado
		}
	}
}

void LedCilindros::AplicarEstadosLeds()
{
	for(int cil=0; cil<4; cil++)
	{
		uint8_t patron =m_tablaStep[m_stepSecuencia][cil];
		*m_ledsRGBW[cil][0] = (patron >> 0) & 0x01; // Bit 0 (Rojo)
		*m_ledsRGBW[cil][1] = (patron >> 1) & 0x01; // Bit 1 (Verde)
		*m_ledsRGBW[cil][2] = (patron >> 2) & 0x01; // Bit 2 (Azul)
		*m_ledsRGBW[cil][3] = (patron >> 3) & 0x01; // Bit 3 (Blanco)
	}
}

void LedCilindros::prueba(uint32_t dec)
{
	m_stepSecuencia=0;
		AplicarEstadosLeds();
		t_secuencia.TimerStart(dec, callbackSecuencia, Timer::DEC);
}


void LedCilindros::avanzarSecuencia()
{
	m_stepSecuencia=(m_stepSecuencia+1)%4;

	AplicarEstadosLeds();
	uint32_t t;
	t_secuencia.GetTimer(t);
	t_secuencia.TimerStart(t, callbackSecuencia, Timer::DEC);

}

void LedCilindros::detener()
{
	t_secuencia.TimerStop();
	for(uint8_t cil=0; cil<4; cil++)
	{
		for (uint8_t canal=0; canal<4;canal++)
		{
			*m_ledsRGBW[cil][canal]=false;
		}
	}
}
