/**
*	\file       main.cpp
*	\brief      Prueba aislada de los botones de falla (PINT) y de marcha (antirrebote)
*	\details    Los botones de marcha se filtran solos con el SysTick; la falla entra por la
*	            interrupción PINT0. El loop llama a la rutina de prueba. Ver pruebaBotones.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaBotones();
	}
}
