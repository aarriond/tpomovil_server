/**
*	\file       main.cpp
*	\brief      Prueba aislada del display LCD 1602
*	\details    El objeto LCD tiene su cola de comandos y la vacía solo desde el SysTick
*	            (PerifericoTemporizado); el loop llama a la rutina de prueba. Ver pruebaLcd.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaLcd();
	}
}
