/*
 * main.h
 *
 * Prueba aislada del USART con el HC-05 (Uart + ColaCircular).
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
#include "cola_circular.h"
#include "Uart.h"
#include "inicializacion.h"
#include "pruebaBluetooth.h"

// USART0 hacia el HC-05 (9600 8N1). Los pines dependen de PINES_HC05 (ver pruebaBluetooth.h)
extern Uart uartUsb;

// LED RGB de la BRK (se enciende con 0)
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

#endif /* APLICACION_MAIN_H_ */
