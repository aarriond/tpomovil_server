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

// LCD 1602, modo 4 bits (R/W a GND)
Gpio g_en(Gpio::PORT0, 27, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 13
Gpio g_d7(Gpio::PORT0, 8, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);  // BRK pin 19
Gpio g_d6(Gpio::PORT0, 30, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 16
Gpio g_d5(Gpio::PORT0, 29, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 15
Gpio g_d4(Gpio::PORT0, 28, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 14
Gpio g_rs(Gpio::PORT0, 26, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 12
Gpio *BusLcd[] = {&g_d4, &g_d5, &g_d6, &g_d7, &g_rs, &g_en};
Lcd LCD(BusLcd);

// LED RGB de la BRK: con actividad LOW, SetPin enciende y ClrPin apaga
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
