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
	SysTick_InstalarCallback(Scheduler);
	InicializarSysTick(FREQ_SYSTICK);
}

// HC-SR04 ultrasonido
hcsr04 ultrasonido(Gpio::PORT0, 21, 1, Gpio::PORT0, 22); // TRIGGER P0.21 (BRK pin 6), ECHO P0.22 (BRK pin 7) en PINT1

// LED RGB de la BRK: con actividad LOW, SetPin enciende y ClrPin apaga
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
