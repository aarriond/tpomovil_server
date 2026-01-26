/*
 * inicializacion.cpp
 *
 *  Created on: 14 jun. 2025
 *      Author: Gabriel
 */
#include "main.h"

DigitalInputs TL (Gpio::PORT1,0,Gpio::PULLUP,Gpio::LOW,MAX_BOUNCE);
DigitalInputs TV (Gpio::PORT1,1,Gpio::PULLUP,Gpio::LOW,MAX_BOUNCE);

DigitalOutputs V_AGUA (Gpio::PORT1,2,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
DigitalOutputs V_A (Gpio::PORT1,3,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
DigitalOutputs V_B (Gpio::PORT1,4,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
DigitalOutputs V_DRAIN (Gpio::PORT1,5,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);
DigitalOutputs PUMP_EN (Gpio::PORT1,6,Gpio::PUSHPULL,Gpio::HIGH,Gpio::OFF);

Uart uart0
(	0,
	0,
	24,
	0,
	25,
	9600,
	Uart::ocho_bits,
	Uart::NoParidad,
	64,
	64
);

AnalogInput ADC_cond (0,Conductividad); //canall0
AnalogInput ADC_temp (1,Temperatura); //canal11

Timer tA;
Timer tB;
Timer tMuestreo;
Timer t_max_recirc;

IntExt EMERG (0,Gpio::PORT1,7,IntExt::FLANCO,IntExt::DESCENDENTE_BAJO,MdeE_Emergencia());

void inicializacion(void){
	inicOScilador();
	SysTick_InstalarCallback(MiFuncionSysTickCallback);
	Inicializar_SysTick(FREQ_SYSTICK);
}
