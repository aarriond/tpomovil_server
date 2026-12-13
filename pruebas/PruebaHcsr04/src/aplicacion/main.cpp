/**
*	\file       main.cpp
*	\brief      Prueba aislada del sensor ultrasónico HC-SR04
*	\details    El objeto ultrasonido dispara y mide solo (SysTick + PINT); el loop
*	            llama a la rutina de prueba. Ver pruebaHcsr04.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaHcsr04();
	}
}
