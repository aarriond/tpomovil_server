/*
 * main.h
 *
 * Prueba aislada de la matriz de 4 LEDs RGB de los cilindros (LedCilindros).
 * Solo incluye los módulos que usa la prueba.
 */

#ifndef APLICACION_MAIN_H_
#define APLICACION_MAIN_H_

#include "tipos.h"
#include "LPC845.h"
#include "oscilador.h"
#include "systick.h"
#include "swm.h"
#include "Inputs.h"
#include "Outputs.h"
#include "Gpio.h"
#include "PerifericoTemporizado.h"
#include "Timer.h"
#include "LedCilindros.h"
#include "inicializacion.h"
#include "pruebaLedCilindros.h"

// Enables de los cilindros (activos en alto, uno por cilindro)
extern Gpio EN_C1; // P0.15
extern Gpio EN_C2; // P0.14
extern Gpio EN_C3; // P0.13
extern Gpio EN_C4; // P0.9

// Líneas de color compartidas por los 4 cilindros (activas en alto). Son los mismos pines
// del LED RGB de la BRK, que se enciende con 0: ahí se ve el color complementario.
extern Gpio LED_R; // P1.2
extern Gpio LED_G; // P1.0
extern Gpio LED_B; // P1.1

// Matriz de LEDs de los cilindros
extern LedCilindros cilindros;

#endif /* APLICACION_MAIN_H_ */
