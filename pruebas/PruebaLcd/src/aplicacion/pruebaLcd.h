/*
 * pruebaLcd.h
 *
 * Rutina de prueba del LCD 1602. La clase Lcd guarda lo que se le pide en una cola y el
 * SysTick la vacía de a un nibble cada 3 ms, así que Set() no bloquea.
 *
 * Pantalla normal (la que se ve casi siempre):
 *   línea 0: "TPOMovil LCD OK "  (texto fijo)
 *   línea 1: "T:     12 s     "  (segundos desde el arranque, se actualiza cada 1 s)
 *
 * Pantalla alternativa: en los segundos 5, 10, 15... (múltiplos de 5) reemplaza a la normal
 * durante 2 s, con mensajes como los de la especificación. Se van alternando:
 *   "VELOCIDAD:      " / "22 km/h         "
 *   "ERROR E01:      " / "FALLA COMBUSTION"
 * Después vuelve la pantalla normal con el contador al día.
 *
 * Variables para Live Expressions:
 *   g_segundos        segundos desde que arrancó la rutina
 *   g_pantalla        0 = normal, 1 = velocidad, 2 = falla
 *   g_cambiosPantalla veces que se cambió de pantalla
 *
 * LED: el verde late a 1 Hz (medio segundo prendido, medio apagado) para ver que el
 * programa corre aunque el LCD no muestre nada (contraste mal ajustado, por ejemplo).
 */

#ifndef PRUEBALCD_H_
#define PRUEBALCD_H_

#include "main.h"

#define PANTALLA_NORMAL 0
#define PANTALLA_VELOCIDAD 1
#define PANTALLA_FALLA 2

#define PERIODO_ALTERNATIVA_S 5  // cada cuántos segundos aparece la pantalla alternativa
#define DURACION_ALTERNATIVA_S 2 // cuántos segundos dura

extern volatile uint32_t g_segundos;
extern volatile uint8_t g_pantalla;
extern volatile uint32_t g_cambiosPantalla;

void PruebaLcd(void); // llamar en el loop principal

#endif /* PRUEBALCD_H_ */
