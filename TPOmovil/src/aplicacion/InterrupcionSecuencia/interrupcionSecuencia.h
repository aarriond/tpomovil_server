#ifndef APLICACION_INTERRUPCIONSECUENCIA_H
#define APLICACION_INTERRUPCIONSECUENCIA_H

#include "main.h"

void isrInterrupcion(void);         // callback del IntExt del pulsador de falla
bool HayFallaSecuencia(void);       // evento para la MDE (lee y consume)
bool PulsadorFallaPresionado(void); // estado para la MDE: true mientras está apretado

#endif /* APLICACION_INTERRUPCIONSECUENCIA_H */
