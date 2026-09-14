/*
 * LedCilindros.h
 *
 *  Created on: 21 ago 2026
 *      Author: sofia
 */

#ifndef MODULOS_LEDCILINDROS_LEDCILINDROS_H_
#define MODULOS_LEDCILINDROS_LEDCILINDROS_H_

#include "main.h"


class LedCilindros
{
private:
	Gpio* m_ledsRGBW[4][4];
	Timer t_secuencia;
	uint8_t m_stepSecuencia;

	const uint8_t m_tablaStep[4][4] = {
	        {1, 8, 4, 2},  // Paso 0: Cil1=R, Cil2=W, Cil3=B, Cil4=G
	        {2, 1, 8, 4},  // Paso 1: Cil1=G, Cil2=R, Cil3=W, Cil4=B
	        {4, 2, 1, 8},  // Paso 2: Cil1=B, Cil2=G, Cil3=R, Cil4=W
	        {8, 4, 2, 1}   // Paso 3: Cil1=W, Cil2=B, Cil3=G, Cil4=R
	    };

	static void callbackSecuencia();
	void AplicarEstadosLeds();

public:
	LedCilindros(Gpio*ledsRGBW[4][4]);
	void avanzarSecuencia();
	void detener();
	void prueba(uint32_t dec);


};

extern LedCilindros* g_instanciaCilindros;




#endif /* MODULOS_LEDCILINDROS_LEDCILINDROS_H_ */
