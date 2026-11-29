/********************************************************************************************************
 * Copyright (c) 2012-2020, Departamento de Ing. Electrónica, Facultad Regional Buenos Aires,
 * Universidad Tecnológica Nacional, República Argentina
 * Todos los derechos reservados.
 *
 * La redistribución y el uso en las formas de código fuente y binario, con o sin
 * modificaciones, están permitidos siempre que se cumplan las siguientes condiciones:
 *     1. Las redistribuciones del código fuente deben conservar el aviso de copyright
 *     anterior, esta lista de condiciones y el siguiente descargo de responsabilidad.
 *     2. Las redistribuciones en formato binario deben reproducir el aviso de copyright
 *     anterior, esta lista de condiciones y el siguiente descargo de responsabilidad en la
 *    documentación y/u otros materiales suministrados con la distribución.
 *
 * ESTE SOFTWARE SE SUMINISTRA POR LOS TITULARES “COMO ESTÁ” Y CUALQUIER GARANTÍAS EXPRESA
 * O IMPLÍCITA, INCLUYENDO, PERO NO LIMITADO A, LAS GARANTÍAS IMPLÍCITAS DE COMERCIALIZACIÓN Y
 * APTITUD PARA UN PROPÓSITO PARTICULAR SON RECHAZADAS. EN NINGÚN CASO LOS TITULARES O
 * COLABORADORES SERÁN RESPONSABLES POR NINGÚN DAÑO DIRECTO, INDIRECTO, INCIDENTAL, ESPECIAL,
 * EJEMPLAR O COSECUENCIAL (INCLUYENDO, PERO NO LIMITADO A, LA ADQUISICIÓN O SUSTITUCIÓN DE
 * BIENES O SERVICIOS; LA PÉRDIDA DE USO, DE DATOS O DE BENEFICIOS; O INTERRUPCIÓN DE LA
 * ACTIVIDAD EMPRESARIAL) O POR CUALQUIER TEORÍA DE RESPONSABILIDAD, YA SEA POR CONTRATO,
 * RESPONSABILIDAD ESTRICTA O AGRAVIO (INCLUYENDO NEGLIGENCIA O CUALQUIER OTRA CAUSA) QUE
 * SURJA DE CUALQUIER MANERA DEL USO DE ESTE SOFTWARE, INCLUSO SI SE HA ADVERTIDO DE LA
 * POSIBILIDAD DE TALES DAÑOS.
 ************************************************************************************************************/

/**
*	\file       main.c
*	\brief      Proyecto: TPO
*	\details    Descripcion detallada del archivo
*	\author     Grupo 2
*	\date       28-11-2026 21:18:13
*/

/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/

#include <cr_section_macros.h>
#include <Resultados_TPO/switch/FSM/AP_Depuracion.h>
#include <Resultados_TPO/switch/FSM/AP_Inicializacion.h>
#include <Resultados_TPO/switch/FSM/AP_MDE.h>
#include "main.h"

// TODO: insert other definitions and declarations here

#define F_CPU_MHZ 12

#define CANT_MARCHAS 5

void HandlerPasoMotor(void) {
	motorX.moverPasos();
	motorY.moverPasos();
}

int marchaActual = 0;
const uint32_t periodoMarcha[CANT_MARCHAS] = {
    3000,   // 1ª  -> 6 ms por paso
    2500,   // 2ª  -> 4 ms por paso
    2000,   // 3ª  -> 2,8 ms por paso
    1500,   // 4ª  -> 2 ms por paso
     1000    // 5ª  -> 1,6 ms por paso
};

extern LedCilindros* g_instanciaCilindros;
Gpio cil1(Gpio::PORT0, 15, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio cil2(Gpio::PORT0, 14, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio cil3(Gpio::PORT0, 13, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio cil4(Gpio::PORT0, 9, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);

// 2. Definir pines de Cátodos (Colores compartidos R, G, B)
Gpio pinR(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio pinG(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio pinB(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);


int main(void) {
inicializacion();
    Gpio* anodos[4]  = { &cil1, &cil2, &cil3, &cil4 };
    Gpio* catodos[3] = { &pinR, &pinG, &pinB };

    LedCilindros motorCilindros(anodos, catodos);
    g_instanciaCilindros = &motorCilindros;

    // Iniciar prueba con un tiempo de 750ms por paso
    motorCilindros.prueba(750);

    while (1) {
        // El bucle principal puede encargarse del botón o lectura del ADC/potenciómetro
        MaquinaDeEstados();
    }
}

