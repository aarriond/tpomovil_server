/*
 * main.h
 *
 * Prueba aislada del sensor ultrasónico HC-SR04.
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
#include "IntExt.h"
#include "PerifericoTemporizado.h"
#include "hcsr04.h"
#include "medidorNivel.h"
#include "inicializacion.h"
#include "pruebaHcsr04.h"

// HC-SR04: TRIGGER P0.21, ECHO P0.22 (PINT1)
extern hcsr04 ultrasonido;

// LED RGB de la BRK (se enciende con 0)
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

#endif /* APLICACION_MAIN_H_ */
