/*
 * inicializacion.cpp
 *
 * Mismos pines que el proyecto principal (TPOmovil/src/aplicacion/inicializacion.cpp)
 * y que la especificación (mapa de pines).
 */

#include "main.h"

void inicializacion(void)
{
	inicOScilador();
	SysTick_InstalarCallback(TickPrueba); // llama al Scheduler y cuenta ms
	InicializarSysTick(FREQ_SYSTICK);
}

// Pulsador de falla: P0.0 (PINT0), flanco descendente al apretar; IntExt pone el pull-up.
// El callback es propio de la prueba (cuenta cada interrupción); ver pruebaBotones.cpp.
IntExt interrupcionFallaIntExt(0, 0, 0, IntExt::FLANCO, IntExt::DESCENDENTE_BAJO, IsrFallaPrueba);

// Botones de marcha (MARCHA_UP P0.4, MARCHA_DOWN P0.1): DigitalInputs en botonesMarcha.cpp

// LED RGB de la BRK: con actividad LOW, SetPin enciende y ClrPin apaga
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
