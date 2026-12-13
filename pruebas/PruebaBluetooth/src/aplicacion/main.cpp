/**
*	\file       main.cpp
*	\brief      Prueba aislada del USART con el HC-05
*	\details    La UART atiende sus colas por interrupción; el loop
*	            llama a la rutina de prueba. Ver pruebaBluetooth.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaBluetooth();
	}
}
