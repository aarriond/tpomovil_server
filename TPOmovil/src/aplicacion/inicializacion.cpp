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

Gpio c1_R(Gpio::PORT0, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c1_G(Gpio::PORT0, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c1_B(Gpio::PORT0, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c1_W(Gpio::PORT0, 3, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

Gpio c2_R(Gpio::PORT0, 4, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c2_G(Gpio::PORT0, 5, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c2_B(Gpio::PORT0, 6, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c2_W(Gpio::PORT0, 7, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

Gpio c3_R(Gpio::PORT0, 8, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c3_G(Gpio::PORT0, 9, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c3_B(Gpio::PORT0, 10, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c3_W(Gpio::PORT0, 11, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

Gpio c4_R(Gpio::PORT0, 12, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c4_G(Gpio::PORT0, 13, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c4_B(Gpio::PORT0, 14, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
Gpio c4_W(Gpio::PORT0, 15, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

Gpio* matrizRGBW[4][4] = {
    { &c1_R, &c1_G, &c1_B, &c1_W },
    { &c2_R, &c2_G, &c2_B, &c2_W },
    { &c3_R, &c3_G, &c3_B, &c3_W },
    { &c4_R, &c4_G, &c4_B, &c4_W }
};

LedCilindros motorCilindros(matrizRGBW);
