/*
 * inicializacion.h
 *
 *  Created on: 14 jun. 2025
 *      Author: Gabriel
 */

#ifndef INICIALIZACION_H_
#define INICIALIZACION_H_

extern PerifericoTemporizado LEDR;

extern volatile uint16_t delay;
extern Gpio g_out0;
extern Gpio g_out1;
extern Gpio g_out2;
extern Gpio g_in0;
extern Gpio g_in1;

extern Timer T_LEDR;
extern Timer T_LEDV;


void inicializacion(void);


#endif /* INICIALIZACION_H_ */
