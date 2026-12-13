/*
 * medidorNivel.h
 *
 * Procesamiento de la medición del HC-SR04 (no es una MDE).
 * Toma el ancho del ECHO del objeto ultrasonido, lo valida, lo pasa a % del tanque,
 * lo filtra con la mediana de las últimas 5 lecturas válidas y escribe MEDIDA.
 * También calcula el evento de nivel anómalo para MedidorCombustible.
 */

#ifndef APLICACION_MEDIDORNIVEL_H_
#define APLICACION_MEDIDORNIVEL_H_

#include "main.h"

// Calibración sobre el recipiente real, en mm desde el sensor
#define D_LLENO_MM 50  // distancia a la marca de lleno
#define D_VACIO_MM 200 // distancia al fondo

#define VENTANA_MEDIANA 5
#define RACHA_ANOMALIA 5
#define MARGEN_SUBIDA 3 // puntos de % sobre el mínimo que cuentan como subida

extern int MEDIDA; // nivel filtrado en %: -1 = sin lectura, 0 a más de 100

void ActualizarMedidorNivel(bool autoEnMarcha); // en el loop, antes de las MDE
bool NivelAnomalo(void);                        // 5 lecturas seguidas inválidas o en subida
void ReiniciarMedidorNivel(void);               // MEDIDA = -1, vacía el filtro y la racha

#endif /* APLICACION_MEDIDORNIVEL_H_ */
