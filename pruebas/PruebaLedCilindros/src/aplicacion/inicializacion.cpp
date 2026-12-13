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

// Enables de los cilindros (cátodos multiplexados según la especificación)
Gpio EN_C1(Gpio::PORT0, 15, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C2(Gpio::PORT0, 14, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C3(Gpio::PORT0, 13, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C4(Gpio::PORT0, 9, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

// Líneas de color compartidas (activas en alto en la matriz)
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

// LedCilindros recibe los 4 enables (cilindros 1 a 4) y las 3 líneas de color (R, G, B)
static Gpio *s_enables[4] = {&EN_C1, &EN_C2, &EN_C3, &EN_C4};
static Gpio *s_colores[3] = {&LED_R, &LED_G, &LED_B};
LedCilindros cilindros(s_enables, s_colores);
