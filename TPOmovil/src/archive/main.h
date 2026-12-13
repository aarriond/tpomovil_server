/*
 * main.h
 *
 *  Created on: 26 may. 2026
 *      Author: alesc
 */

#ifndef APLICACION_MAIN_H_
#define APLICACION_MAIN_H_

#include "inicializacion.h"
#include "tipos.h"
#include "LPC845.h"
#include "oscilador.h"
#include "systick.h"
#include "Inputs.h"
#include "Outputs.h"
#include "Gpio.h"
#include "IntExt.h"
#include "PerifericoTemporizado.h"
#include "Timer.h"
#include "MultiplesTimers.h"
#include "DigitalOutputs.h"
#include "DigitalInputs.h"
#include "inicializacion.h"
#include "LedCilindros.h"
#include "CTimer.h"
#include "DRV8825.h"
#include "Adc2025.h"
#include "Uart.h"
#include "swm.h"

#include "ComunicacionQT.h"
extern DRV8825 motorX;
extern DRV8825 motorY;

extern Gpio pinStepY;
extern Gpio pinDirY;
extern Gpio pinEnable;
extern Gpio pinStepX;
extern Gpio pinDirX;

// Botón USR
extern Gpio btnUsr;

#endif /* APLICACION_MAIN_H_ */
