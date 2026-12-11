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

/*Gpio* matrizRGBW[4][4] = {
    { &c1_R, &c1_G, &c1_B, &c1_W },
    { &c2_R, &c2_G, &c2_B, &c2_W },
    { &c3_R, &c3_G, &c3_B, &c3_W },
    { &c4_R, &c4_G, &c4_B, &c4_W }
};*/

//LedCilindros motorCilindros(matrizRGBW);
Gpio pinStepY  (Gpio::PORT0, 16, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje Y STEP
Gpio pinDirY   (Gpio::PORT0, 17, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje Y DIR
Gpio pinEnable (Gpio::PORT0, 18, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // ENABLE común
Gpio pinStepX  (Gpio::PORT0, 19, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje X STEP
Gpio pinDirX   (Gpio::PORT0, 20, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje X DIR

// Botón USR
Gpio btnUsr    (Gpio::PORT0,  4, Gpio::PULLUP,   Gpio::INPUT,  Gpio::HIGH);
DRV8825 motorX(pinStepX, pinDirX, &pinEnable);
DRV8825 motorY(pinStepY, pinDirY, &pinEnable);

Uart uartUsb(0, 0, 25, 0, 24, 9600, Uart::ocho_bits, Uart::NoParidad, 128, 128);

//Definir pines LCD
//Definir pines BT
//Definir pines ADC
//Definir pines ultrasonido
//Definir pines steppers
//Definir pines interrupción externa
