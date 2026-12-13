#include "main.h"

// Nivel del pulsador de falla (P0.0, cierra a GND): actividad LOW, get() da 1 con el botón apretado.
// Antirrebote por tiempo (MAX_BOUNCE ticks de 1 ms). Comparte el pin con el IntExt de PINT0.
static DigitalInputs s_pulsadorFalla(Gpio::PORT0, 0, Gpio::PULLUP, Gpio::LOW);

// Evento "se apretó el pulsador de falla". Lo escribe la ISR y lo consume la MDE.
static volatile bool s_fallaSecuencia = false;

// Callback de IntExt (PINT0, P0.0, flanco descendente). Corre dentro de la ISR: solo marca el evento.
void isrInterrupcion(void)
{
	s_fallaSecuencia = true;
}

// Evento para la MDE: devuelve true una vez por cada falla marcada y la consume.
// Solo limpia si ya estaba en true: una pulsación que llega en el medio se une a la que se
// está informando, nunca se pierde.
bool HayFallaSecuencia(void)
{
	if (s_fallaSecuencia)
	{
		s_fallaSecuencia = false;
		return true;
	}
	return false;
}

// Estado para la MDE: true mientras el pulsador de falla está apretado (ya filtrado).
bool PulsadorFallaPresionado(void)
{
	return s_pulsadorFalla.get();
}
