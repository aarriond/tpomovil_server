/*
 * pruebaMotores.h
 *
 * Rutina de prueba de los motores PAP. Ciclo que se repite:
 *
 *   rpm
 *   150 |        ______
 *       |       /      \
 *       |      /        \
 *    15 | ____/          \____
 *     0 |_                    |____ (detenido, ENABLE en 1, invierte DIR)
 *       +---------------------------------> t
 *        1 s  2,7 s  2 s  2,7 s  2 s  1 s
 *
 *   LED de la BRK: verde = adelante, azul = atrás, rojo = detenido.
 *
 * El CTIMER0 interrumpe cada medio período de STEP y el callback invierte el pin
 * (un paso = dos interrupciones). El SysTick (1 ms) da la base de tiempo de la rampa.
 * Para ver la velocidad en el depurador: g_rpmPrueba.
 */

#ifndef PRUEBAMOTORES_H_
#define PRUEBAMOTORES_H_

#include "main.h"

#define MICROPASOS 16 // jumpers M0, M1 y M2 del CNC Shield puestos (1/16)
#define PASOS_POR_VUELTA (200 * MICROPASOS)

#define RPM_MIN 15  // ralentí
#define RPM_MAX 150 // máximo del motor según la especificación

#define PASO_RAMPA_MS 20   // +-1 rpm cada 20 ms: 15 -> 150 en 2,7 s
#define T_MESETA_MS 2000   // tiempo en 150 rpm y en 15 rpm
#define T_DETENIDO_MS 1000 // tiempo detenido antes de invertir el sentido

// Qué motores se prueban: poner en 0 para probar uno solo
#define PROBAR_MOTOR 1 // eje X: STEP P0.19, DIR P0.20
#define PROBAR_CAJA 1  // eje Y: STEP P0.16, DIR P0.17

extern volatile uint32_t g_rpmPrueba;

void InicializarPruebaMotores(void);
void PruebaMotores(void); // llamar en el loop principal

#endif /* PRUEBAMOTORES_H_ */
