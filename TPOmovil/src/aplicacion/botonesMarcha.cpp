/*
 * botonesMarcha.cpp
 *
 * MARCHA_UP:   P0.4 (BRK pin 35), pull-up de la BRK + botón USER en paralelo.
 * MARCHA_DOWN: P0.1 (BRK pin 38), pull-up interno.
 * Los dos cierran a GND: actividad LOW, así get() da 1 con el botón apretado.
 * Antirrebote: DigitalInputs cambia de estado tras MAX_BOUNCE ticks (1 ms) estables;
 * lo atiende el Scheduler del SysTick.
 */

#include "main.h"

static DigitalInputs btnSubirMarcha( Gpio::PORT0, 4, Gpio::PULLUP, Gpio::LOW );
static DigitalInputs btnBajarMarcha( Gpio::PORT0, 1, Gpio::PULLUP, Gpio::LOW );

bool BotonSubirMarchaPresionado(void)
{
	return btnSubirMarcha.get();
}

bool BotonBajarMarchaPresionado(void)
{
	return btnBajarMarcha.get();
}
