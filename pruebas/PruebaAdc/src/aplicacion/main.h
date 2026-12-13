/*
 * main.h
 *
 * Prueba aislada de los potenciómetros de los pedales (ADC).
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
#include "Adc2025.h"
#include "inicializacion.h"
#include "pruebaAdc.h"

// Pedales: acelerador en el canal 1 (P0.6), freno en el canal 3 (P0.23)
extern AnalogInput adcAcelerador;
extern AnalogInput adcFreno;

// LED RGB de la BRK (se enciende con 0)
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

#endif /* APLICACION_MAIN_H_ */
