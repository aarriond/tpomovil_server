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

int main(void) {

    //fijo dirs
    pinDirX.SetPin();
    pinDirY.SetPin();
    pinEnable.ClrPin();

    int motorActivo = 0;
    bool ultimoEstadoBoton = true;

    while (1) {
        bool estadoActualBoton = btnUsr.GetPin();

        if (ultimoEstadoBoton && !estadoActualBoton) {
            motorActivo = 1 - motorActivo;

            for (volatile int d = 0; d < 400000; d++);
        }
        ultimoEstadoBoton = estadoActualBoton;

        if (motorActivo == 0) {
            pinStepX.SetPin();
            for (volatile int i = 0; i < 2500; i++);
            pinStepX.ClrPin();
            for (volatile int i = 0; i < 2500; i++);
        } else {
            pinStepY.SetPin();
            for (volatile int i = 0; i < 2500; i++);
            pinStepY.ClrPin();
            for (volatile int i = 0; i < 2500; i++);
        }
    }
    return 0;
}



