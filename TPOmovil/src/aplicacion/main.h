/*
 * main.h
 *
 *  Created on: 26 may. 2026
 *      Author: alesc
 */

#ifndef APLICACION_MAIN_H_
#define APLICACION_MAIN_H_

#include "stdio.h"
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
#include "Potenciometro.h"
#include "Uart.h"
#include"interrupcionSecuencia.h"
#include "hcsr04.h"
#include "swm.h"
#include "MaquinaDeEstados.h"
#include "Lcd.h"
#include "ComunicacionQt.h"

void MaquinaDeEstados();

//Motores

 extern Gpio pinStepTransmision;
extern Gpio pinDirTransmision ;
 extern Gpio pinEnableShield   ;
 extern Gpio pinStepMotor       ;
 extern Gpio pinDirMotor;

 extern DRV8825 motorPrincipal;
 extern DRV8825 motorCaja;

// Botón USR
extern Gpio btnUsr;

// Enables de cilindros
extern Gpio EN_C1;
extern Gpio EN_C2;
extern Gpio EN_C3;
extern Gpio EN_C4;

// LED RGB
extern Gpio LED_R;
extern Gpio LED_G;
extern Gpio LED_B;

// UART USB
extern Uart uartUsb;

// LCD 1602
extern Gpio g_rs;
extern Gpio g_en;
extern Gpio g_d4;
extern Gpio g_d5;
extern Gpio g_d6;
extern Gpio g_d7;

// HC-SR04
extern Gpio TRIGGERultrasonido;

//ADC
extern AnalogInput adcAcelerador;
extern AnalogInput adcFreno;

//Timer

extern Timer timerDisplayError;

//LCD
extern Lcd LCD;
//botones subir y bajar marcha
extern Gpio subirMarcha;
extern Gpio bajarMarcha;



#endif /* APLICACION_MAIN_H_ */
