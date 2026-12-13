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

// Potenciómetros de los pedales (ADC, promedio de 16 muestras)
AnalogInput adcAcelerador(1, AnalogInput::PROMEDIO); // canal 1 = P0.6 (BRK pin 33)
AnalogInput adcFreno(3, AnalogInput::PROMEDIO);      // canal 3 = P0.23 (BRK pin 8)

// LED RGB de la BRK: con actividad LOW, SetPin enciende y ClrPin apaga
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
