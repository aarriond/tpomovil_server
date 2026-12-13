/*
 * pruebaAdc.h
 *
 * Rutina de prueba de los potenciómetros de los pedales. Los objetos adcAcelerador (canal 1)
 * y adcFreno (canal 3) convierten solos por interrupción en modo PROMEDIO (16 muestras);
 * la rutina solo lee Get_resultado() en cada pasada del loop.
 *
 *   g_acelerador     cuenta cruda de la clase, 0..4095
 *   g_freno          cuenta cruda de la clase, 0..4095
 *   g_aceleradorPct  g_acelerador en % (cuenta * 100 / 4095, entero)
 *   g_frenoPct       g_freno en %
 *
 * Son las lecturas de la clase, sin EMA ni bandas muertas: la especificación pide esos
 * filtros para los pedales, pero todavía no fija alfa ni los anchos de banda, así que
 * acá no se aplican.
 *
 * LED: rojo si el freno está por encima del 50 %, si no verde si el acelerador está por
 * encima del 50 %, si no azul (el freno tiene prioridad, como en la especificación).
 * El 50 % se compara sobre la cuenta (> 2047), por eso 2048 ya cuenta como pasado el 50 %
 * aunque g_...Pct muestre 50.
 *
 * Valores esperados con el potenciómetro en cada extremo y en el medio: 0 -> 0 %,
 * 2048 -> 50 %, 4095 -> 100 %.
 * Para ver las variables en el depurador: Live Expressions.
 */

#ifndef PRUEBAADC_H_
#define PRUEBAADC_H_

#include "main.h"

#define ADC_MAXIMO 4095
#define UMBRAL_PCT 50 // el LED cambia por encima de este porcentaje

extern volatile uint32_t g_acelerador;
extern volatile uint32_t g_freno;
extern volatile uint32_t g_aceleradorPct;
extern volatile uint32_t g_frenoPct;

void PruebaAdc(void); // llamar en el loop principal

#endif /* PRUEBAADC_H_ */
