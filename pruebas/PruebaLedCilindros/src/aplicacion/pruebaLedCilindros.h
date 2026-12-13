/*
 * pruebaLedCilindros.h
 *
 * Rutina de prueba de la matriz de 4 LEDs RGB de los cilindros. Los enables EN_C1..EN_C4
 * (P0.15, P0.14, P0.13, P0.9) eligen el cilindro y las líneas LED_R, LED_G y LED_B
 * (P1.2, P1.0, P1.1) dan el color, compartido por los cuatro. Todo es activo en alto.
 * Como mucho un enable puede estar activo a la vez: eso es el multiplexado.
 * Hay dos modos, elegidos con MODO_PRUEBA:
 *
 * MODO_CABLEADO (0): sin multiplexar. Se enciende un solo cilindro en un color fijo y cada
 *   1 s pasa al siguiente: cilindro 1 en rojo, verde, azul y blanco, después el 2, el 3 y el 4
 *   (16 s en total, y vuelve a empezar). Sirve para ver que cada enable y cada línea de color
 *   estén en el cilindro y el color que corresponde.
 *
 * MODO_CICLO_OTTO (1): la clase LedCilindros multiplexa los 4 cilindros (barrido cada 4 ms)
 *   y la secuencia avanza un paso por vez con el orden de encendido 1-3-4-2. El cilindro
 *   en explosión es el que está en rojo: paso 0 cilindro 1, paso 1 cilindro 3, paso 2
 *   cilindro 4 y paso 3 cilindro 2. La velocidad cambia sola, como con el acelerador:
 *   4 pasos a 15 rpm (2 s por paso), 8 pasos a 60 rpm (0,5 s) y 20 pasos a 150 rpm (0,2 s).
 *   El tiempo de cada paso es 30000 / rpm ms.
 *
 * Los temporizadores internos de LedCilindros (Timer) no se usan: la rutina llama ella misma
 * a barridoMultiplexacion() y avanzarSecuencia() con la base de 1 ms del SysTick. La tabla
 * de colores y el barrido son los de la clase.
 *
 * Variables para ver en el depurador (Live Expressions), leídas de los pines reales:
 *   g_cilindroActivo     cilindro con el enable en alto (1 a 4), 0 si ninguno
 *   g_colorActivo        máscara de las líneas de color: 1 = R, 2 = G, 4 = B, 7 = blanco
 *   g_enablesActivos     cuántos enables están en alto en este instante (tiene que ser 0 o 1)
 *   g_maxEnablesActivos  máximo de enables en alto a la vez desde el arranque (tiene que ser 1)
 *   g_cilindroExplosion  último cilindro visto en rojo (MODO_CICLO_OTTO)
 *   g_ordenExplosion     últimos 4 cilindros en explosión como número de 4 cifras: 1342 = 1-3-4-2
 *   g_paso               paso de la secuencia, 0 a 3 (MODO_CICLO_OTTO)
 *   g_pasosTotales       pasos avanzados desde el arranque
 *   g_rpm, g_tPasoMs     régimen simulado y duración de cada paso
 *   g_barridos           veces que se llamó a barridoMultiplexacion()
 *   g_pasoCableado       índice 0 a 15 de la combinación cilindro/color (MODO_CABLEADO)
 *
 * El LED de la BRK comparte pines con las líneas de color, y se enciende con 0: se ve el
 * complemento del color de la matriz, y en el ciclo Otto se ve una mezcla.
 */

#ifndef PRUEBALEDCILINDROS_H_
#define PRUEBALEDCILINDROS_H_

#include "main.h"

#define MODO_CABLEADO 0
#define MODO_CICLO_OTTO 1
#define MODO_PRUEBA MODO_CABLEADO

#define PERIODO_CABLEADO_MS 1000 // MODO_CABLEADO: tiempo en cada cilindro/color
#define PERIODO_BARRIDO_MS 4     // MODO_CICLO_OTTO: tiempo por cilindro (16 ms el barrido completo)
#define VARIAR_VELOCIDAD true    // MODO_CICLO_OTTO: recorre 15, 60 y 150 rpm; false = RPM_FIJAS
#define RPM_FIJAS 30             // MODO_CICLO_OTTO con VARIAR_VELOCIDAD en false

extern volatile uint32_t g_cilindroActivo;
extern volatile uint32_t g_colorActivo;
extern volatile uint32_t g_enablesActivos;
extern volatile uint32_t g_maxEnablesActivos;
extern volatile uint32_t g_cilindroExplosion;
extern volatile uint32_t g_ordenExplosion;
extern volatile uint32_t g_paso;
extern volatile uint32_t g_pasosTotales;
extern volatile uint32_t g_rpm;
extern volatile uint32_t g_tPasoMs;
extern volatile uint32_t g_barridos;
extern volatile uint32_t g_pasoCableado;

void PruebaLedCilindros(void); // llamar en el loop principal

#endif /* PRUEBALEDCILINDROS_H_ */
