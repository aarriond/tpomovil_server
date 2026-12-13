/*
 * main.h
 *
 * Prueba aislada de los motores PAP (DRV8825 en el CNC Shield).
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
#include "CTimer.h"
#include "DRV8825.h"
#include "inicializacion.h"
#include "pruebaMotores.h"

// Motores (CNC Shield: eje X = motor, eje Y = transmisión)
extern Gpio pinStepTransmision;
extern Gpio pinDirTransmision;
extern Gpio pinEnableShield;
extern Gpio pinStepMotor;
extern Gpio pinDirMotor;

extern DRV8825 motorPrincipal;
extern DRV8825 motorCaja;

// LED RGB de la BRK (se enciende con 0)
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

#endif /* APLICACION_MAIN_H_ */
