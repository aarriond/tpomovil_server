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

	CTimer0_Init(FREQ_CLOCK / 1000000); // 1 cuenta = 1 us

	InicializarPruebaMotores();
}

// Motores: STEP y DIR por eje, ENABLE compartido (activo en bajo)
Gpio pinStepTransmision(Gpio::PORT0, 16, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW); // eje Y
Gpio pinDirTransmision(Gpio::PORT0, 17, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // eje Y
Gpio pinEnableShield(Gpio::PORT0, 18, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);   // EN
Gpio pinStepMotor(Gpio::PORT0, 19, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);       // eje X
Gpio pinDirMotor(Gpio::PORT0, 20, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);       // eje X

DRV8825 motorPrincipal(pinStepMotor, pinDirMotor, &pinEnableShield);
DRV8825 motorCaja(pinStepTransmision, pinDirTransmision, &pinEnableShield);

// LED RGB de la BRK: con actividad LOW, SetPin enciende y ClrPin apaga
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
