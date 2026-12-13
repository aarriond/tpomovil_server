/*
 * inicializacion.cpp
 *
 * Mismo objeto Uart que el proyecto principal (TPOmovil/src/aplicacion/inicializacion.cpp).
 */

#include "main.h"

void inicializacion(void)
{
	inicOScilador();
	SysTick_InstalarCallback(Scheduler);
	InicializarSysTick(FREQ_SYSTICK);
}

// USART0, 9600 baudios, 8 bits, sin paridad, colas de 128 bytes.
#if PINES_HC05
// Pines del esquemático: TX = P0.24 (BRK pin 10) -> RXD del HC-05, RX = P0.11 (BRK pin 24) <- TXD del HC-05
Uart uartUsb(0, 0, 24, 0, 11, 9600, Uart::ocho_bits, Uart::NoParidad, 128, 128);
#else
// Igual que el proyecto principal: TX = P0.25, RX = P0.24 (puerto serie virtual de la BRK por USB)
Uart uartUsb(0, 0, 25, 0, 24, 9600, Uart::ocho_bits, Uart::NoParidad, 128, 128);
#endif

// LED RGB de la BRK: con actividad LOW, SetPin enciende y ClrPin apaga
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
