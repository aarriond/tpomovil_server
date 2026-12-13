/**
*	\file       main.cpp
*	\brief      Prueba aislada de la matriz de LEDs RGB de los cilindros
*	\details    El loop llama a la rutina de prueba, que arma el multiplexado con la clase
*	            LedCilindros. Ver pruebaLedCilindros.h.
*/

#include "main.h"

int main(void)
{
	inicializacion();

	while (1)
	{
		PruebaLedCilindros();
	}
}
