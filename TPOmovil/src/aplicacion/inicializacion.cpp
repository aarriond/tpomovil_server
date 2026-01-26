/*
 * inicializacion.cpp
 *
 *  Created on: 14 jun. 2025
 *      Author: Gabriel
 */

#include "main.h"

Timer T;

Gpio CILINDRO1 (Gpio::PORT0,8,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);//error en la soldadura
Gpio CILINDRO2 (Gpio::PORT0,14,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
Gpio CILINDRO3 (Gpio::PORT0,13,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
Gpio CILINDRO4 (Gpio::PORT0,12,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
Gpio ROJO (Gpio::PORT0,15,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
Gpio VERDE (Gpio::PORT0,6,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
Gpio AZUL (Gpio::PORT0,9,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);

AnalogInput ADC (0,AnalogInput::PROMEDIO);

void inicializacion(void){
		inicOScilador();
		Inicializar_SysTick(FREQ_SYSTICK);
}
