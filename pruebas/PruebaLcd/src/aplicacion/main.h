/*
 * main.h
 *
 * Prueba aislada del display LCD 1602 (HD44780, modo 4 bits).
 * Solo incluye los módulos que usa la prueba.
 */

#ifndef APLICACION_MAIN_H_
#define APLICACION_MAIN_H_

#include "stdio.h"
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
#include "Lcd.h"
#include "inicializacion.h"
#include "pruebaLcd.h"

// LCD 1602: D4 P0.28, D5 P0.29, D6 P0.30, D7 P0.8, RS P0.26, EN P0.27 (R/W a GND)
extern Lcd LCD;

// LED RGB de la BRK (se enciende con 0)
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

#endif /* APLICACION_MAIN_H_ */
