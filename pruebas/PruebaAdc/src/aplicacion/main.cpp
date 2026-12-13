/**
*	\file       main.cpp
*	\brief      Prueba aislada de los potenciómetros de los pedales (ADC)
*	\details    Los objetos adcAcelerador y adcFreno convierten solos (interrupción del
*	            ADC); el loop llama a la rutina de prueba. Ver pruebaAdc.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaAdc();
	}
}
