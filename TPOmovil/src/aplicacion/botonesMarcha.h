/*
 * botonesMarcha.h
 *
 * Botones de la selectora: subir y bajar marcha.
 * Devuelven el estado ya filtrado (antirrebote por tiempo, DigitalInputs).
 */

#ifndef APLICACION_BOTONESMARCHA_H_
#define APLICACION_BOTONESMARCHA_H_

#include "main.h"

bool BotonSubirMarchaPresionado(void);		// true mientras MARCHA_UP está apretado
bool BotonBajarMarchaPresionado(void);		// true mientras MARCHA_DOWN está apretado

#endif /* APLICACION_BOTONESMARCHA_H_ */
