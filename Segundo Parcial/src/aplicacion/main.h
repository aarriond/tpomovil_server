/*
 * main.h
 *
 *  Created on: 7 ago. 2025
 *      Author: Gabriel
 */

#ifndef MAIN_H_
#define MAIN_H_




#include "tipos.h"
#include "LPC845.h"
#include <List>
#include <cstdlib>
#include "oscilador.h"
#include "systick.h"
#include "inicializacion.h"
#include "Inputs.h"
#include "Outputs.h"
#include "Gpio.h"
#include "PerifericoTemporizado.h"
#include "Timer.h"
#include "DigitalOutputs.h"
#include "DigitalInputs.h"
#include "IntExt.h"
#include "display7Segmentos.h"
#include "Uart.h"
#include "Lcd.h"
#include "Adc2025.h"
#include "dac2025.h"
#include "aplicacion.h"

#endif /* LPC845_COCHERA_H_ */

void MdeETanque (void);
void MdeEComunicacion (void);
