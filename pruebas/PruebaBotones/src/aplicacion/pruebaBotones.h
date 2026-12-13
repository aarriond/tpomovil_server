/*
 * pruebaBotones.h
 *
 * Rutina de prueba de los botones. Tres entradas, con los mismos pines que la especificación:
 *   - Pulsador de falla (P0.0, PINT0): interrupción por flanco descendente. La ISR propia
 *     IsrFallaPrueba solo cuenta y marca el evento.
 *   - MARCHA_UP (P0.4, BRK pin 35): sube la selectora (R -> N -> D). Comparte línea con el
 *     pulsador USER de la BRK, así que USER también cuenta como MARCHA_UP.
 *   - MARCHA_DOWN (P0.1, BRK pin 38): baja la selectora (D -> N -> R).
 * Los botones de marcha pasan por DigitalInputs (antirrebote de 10 ms estables, atendido por el
 * SysTick). El crucero no tiene botón en la placa: lo ordena el tablero, no se prueba acá.
 *
 * Variables para ver en el depurador (Live Expressions):
 *     g_cuentaSubir    pulsaciones de MARCHA_UP (una por flanco suelto -> apretado ya filtrado)
 *     g_cuentaBajar    pulsaciones de MARCHA_DOWN
 *     g_cuentaPint     interrupciones PINT0 atendidas (una por flanco descendente del pin)
 *     g_estadoSubir    1 mientras MARCHA_UP está apretado (ya filtrado)
 *     g_estadoBajar    1 mientras MARCHA_DOWN está apretado (ya filtrado)
 *     g_ultimoBoton    0 ninguno, 1 subir, 2 bajar
 *
 * LED: color según el último botón de marcha apretado: apagado = ninguno todavía,
 * verde = MARCHA_UP, azul = MARCHA_DOWN. Cada interrupción de falla hace parpadear el LED en
 * rojo durante 1 s (100 ms encendido, 100 ms apagado); después vuelve al color del último botón.
 * Una falla nueva durante el parpadeo lo reinicia.
 */

#ifndef PRUEBABOTONES_H_
#define PRUEBABOTONES_H_

#include "main.h"

#define BOTON_NINGUNO 0
#define BOTON_SUBIR 1
#define BOTON_BAJAR 2

extern volatile uint32_t g_ms;
extern volatile uint32_t g_cuentaSubir;
extern volatile uint32_t g_cuentaBajar;
extern volatile uint32_t g_cuentaPint;
extern volatile uint8_t g_estadoSubir;
extern volatile uint8_t g_estadoBajar;
extern volatile uint8_t g_ultimoBoton;

void TickPrueba(void);     // callback del SysTick: Scheduler + contador de ms
void IsrFallaPrueba(void); // callback del IntExt (corre dentro de la ISR de PINT0)
void PruebaBotones(void);  // llamar en el loop principal

#endif /* PRUEBABOTONES_H_ */
