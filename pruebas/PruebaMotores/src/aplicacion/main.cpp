/**
*	\file       main.cpp
*	\brief      Prueba aislada de los motores PAP
*	\details    Los dos DRV8825 suben de 15 a 150 rpm con rampa, se mantienen, bajan,
*	            se detienen e invierten el sentido. Ver pruebaMotores.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaMotores();
	}
}
