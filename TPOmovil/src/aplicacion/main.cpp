/*
 * Copyright 2022 NXP
 * NXP confidential.
 * This software is owned or controlled by NXP and may only be used strictly
 * in accordance with the applicable license terms.  By expressly accepting
 * such terms or by downloading, installing, activating and/or otherwise using
 * the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to
 * be bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software.
 */

#include <cr_section_macros.h>

// TODO: insert other include files here
#include "main.h"
// TODO: insert other definitions and declarations here

Gpio pinStepY  (Gpio::PORT0, 16, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje Y STEP
Gpio pinDirY   (Gpio::PORT0, 17, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje Y DIR
Gpio pinEnable (Gpio::PORT0, 18, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // ENABLE común
Gpio pinStepX  (Gpio::PORT0, 19, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje X STEP
Gpio pinDirX   (Gpio::PORT0, 20, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH); // Eje X DIR

// Botón USR
Gpio btnUsr    (Gpio::PORT0,  4, Gpio::PULLUP,   Gpio::INPUT,  Gpio::HIGH);
DRV8825 motorX(pinStepX, pinDirX, &pinEnable);
DRV8825 motorY(pinStepY, pinDirY, &pinEnable);

int main(void) {
    // Inicializar los drivers con el método init de la clase (fija direcciones y habilita ENABLE en LOW)
    motorX.init(true);
    motorY.init(true);

    int motorActivo = 0;
    bool ultimoEstadoBoton = true;

    // Arrancamos con el motor X con una cantidad grande de pasos para simular marcha continua
    motorX.moverPasos(1000000);
    motorY.moverPasos(0);

    while (1) {
        bool estadoActualBoton = btnUsr.GetPin();

        // Detección de flanco descendente del botón
        if (ultimoEstadoBoton && !estadoActualBoton) {
            motorActivo = 1 - motorActivo; // Alterna entre 0 (X) y 1 (Y)

            // Asignar pasos según el motor que queda activo
            if (motorActivo == 0) {
                motorX.moverPasos(1000000);
                motorY.moverPasos(0);
            } else {
                motorX.moverPasos(0);
                motorY.moverPasos(1000000);
            }

            // Antirrebote por software
            for (volatile int d = 0; d < 400000; d++);
        }
        ultimoEstadoBoton = estadoActualBoton;

        // Gestionar el movimiento llamando al método de la clase
        if (motorActivo == 0) {
            motorX.atenderInterrupcion();
        } else {
            motorY.atenderInterrupcion();
        }
    }
    return 0;
}


