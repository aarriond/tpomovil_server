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
    //SysTick_InstalarCallback( MiFuncionSysTickCallback );
    Inicializar_SysTick( FREQ_SYSTICK );

    // (completar con inicializaciones adicionales si fuera necesario)
}

Gpio EN_C1(Gpio::PORT0, 15, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C2(Gpio::PORT0, 14, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C3(Gpio::PORT0, 13, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio EN_C4(Gpio::PORT0, 9, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_R(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_G(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio LED_B(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

Gpio* matrizRGBW[4][4] = {
    { &c1_R, &c1_G, &c1_B, &c1_W },
    { &c2_R, &c2_G, &c2_B, &c2_W },
    { &c3_R, &c3_G, &c3_B, &c3_W },
    { &c4_R, &c4_G, &c4_B, &c4_W }
};

LedCilindros motorCilindros(matrizRGBW);

Gpio MARCHA_DOWN(Gpio::PORT0, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio MARCHA_UP(Gpio::PORT0, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

//Definir pines LCD
//Definir pines BT
//Definir pines ADC
//Definir pines ultrasonido
//Definir pines steppers
//Definir pines interrupción externa