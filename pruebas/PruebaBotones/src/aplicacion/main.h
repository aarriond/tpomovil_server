/*
 * main.h
 *
 * Prueba aislada de los botones: pulsador de falla (PINT0) y botones de marcha (DigitalInputs).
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
#include "DigitalInputs.h"
#include "botonesMarcha.h"
#include "inicializacion.h"
#include "pruebaBotones.h"

// LED RGB de la BRK (se enciende con 0)
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

#endif /* APLICACION_MAIN_H_ */
