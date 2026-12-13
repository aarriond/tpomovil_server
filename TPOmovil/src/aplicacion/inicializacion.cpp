/*
 * inicializacion.cpp
 *
 *  Created on: 26 may. 2026
 *      Author: alesc
 */

#include "main.h"
 void inicializacion( void )
{
    inicOScilador();
    Inicializar_SysTick( FREQ_SYSTICK );
}

//LedCilindros motorCilindros(matrizRGBW);
Gpio EN_C1(Gpio::PORT0, 15, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C2(Gpio::PORT0, 14, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C3(Gpio::PORT0, 13, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C4(Gpio::PORT0, 9, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

//Asignación de pines y creación de objetos motor

 Gpio pinStepTransmision (Gpio::PORT0, 16, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
 Gpio pinDirTransmision  (Gpio::PORT0, 17, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
 Gpio pinEnableShield    (Gpio::PORT0, 18, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
 Gpio pinStepMotor       (Gpio::PORT0, 19, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
 Gpio pinDirMotor        (Gpio::PORT0, 20, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

 DRV8825 motorPrincipal(pinStepMotor, pinDirMotor, &pinEnableShield);
 DRV8825 motorCaja(pinStepTransmision, pinDirTransmision, &pinEnableShield);

//Switches - cambios e interrupción de secuencia
IntExt interrucionSecuenciaIntExt (0, 0, 0, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, isrInterrupcion);
Gpio subirMarcha (Gpio::PORT0,  4, Gpio::PULLUP,   Gpio::INPUT,  Gpio::HIGH);
Gpio bajarMarcha (Gpio::PORT0,  4, Gpio::PULLUP,   Gpio::INPUT,  Gpio::HIGH);

//USART
Uart uartUsb(0, 0, 25, 0, 24, 9600, Uart::ocho_bits, Uart::NoParidad, 128, 128);

//HC-SR04 ultrasonido
//IntExt echoUltrasonido (1, 0, 22, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, isrEcho);
Gpio triggerUltrasonido (Gpio::PORT0, 21, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 6

//Potenciometros - ADC
AnalogInput adcAcelerador(1, AnalogInput::PROMEDIO);
AnalogInput adcFreno(3, AnalogInput::PROMEDIO);

// LCD 1602, modo 4 bits (R/W a GND)
Gpio g_en (Gpio::PORT0, 27, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 13
Gpio g_d7 (Gpio::PORT0,  8, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 19
Gpio g_d6 (Gpio::PORT0, 30, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 16
Gpio g_d5 (Gpio::PORT0, 29, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 15
Gpio g_d4 (Gpio::PORT0, 28, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 14
Gpio g_rs (Gpio::PORT0, 26, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // BRK pin 12
Gpio *BusLcd[] = { &g_d4 ,&g_d5 ,&g_d6 ,&g_d7 ,&g_rs,&g_en};
Lcd LCD(BusLcd);

Timer timerDisplayError(Timer::SEG);

