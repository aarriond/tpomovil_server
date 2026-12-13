/*
 * pruebaHcsr04.h
 *
 * Rutina de prueba del HC-SR04. El objeto ultrasonido dispara cada 100 ms y mide el ancho
 * del ECHO solo (SysTick + PINT). Hay dos modos, elegidos con MODO_PRUEBA:
 *
 * MODO_ECO (0): la rutina lee el ECHO directamente del objeto ultrasonido, sin pasar por
 *   medidorNivel. Sirve para ver el ancho crudo y comparar con una regla.
 *     g_cuentasEco    último ancho del ECHO en cuentas del SysTick (30 por us)
 *     g_ecoUs         mismo ancho en us (cuentas / 30)
 *     g_distanciaMm   distancia equivalente en mm (us * 10 / 58)
 *     g_lecturas      mediciones completas recibidas
 *     g_sinRespuesta  veces que SinRespuesta() dio true
 *   LED: azul = todavía sin lectura, verde = distancia entre 20 mm y 220 mm,
 *   rojo = sin respuesta o distancia fuera de ese rango.
 *
 * MODO_NIVEL (1): la rutina llama a ActualizarMedidorNivel() en cada pasada del loop y
 *   muestra el resultado del módulo. medidorNivel consume las lecturas del objeto
 *   ultrasonido, así que en este modo no se ve el eco crudo.
 *     MEDIDA          nivel filtrado en % (-1 hasta tener 5 lecturas válidas)
 *     g_anomalo       NivelAnomalo()
 *     g_cambiosMedida veces que MEDIDA cambió de valor
 *   LED: azul = MEDIDA en -1 (esperando 5 lecturas), verde = nivel válido,
 *   rojo = NivelAnomalo() (5 lecturas seguidas inválidas o en subida).
 *
 * Resultados esperados: 50 mm -> 100 %, 125 mm -> 50 %, 200 mm -> 0 %.
 * Para ver las variables en el depurador: Live Expressions.
 */

#ifndef PRUEBAHCSR04_H_
#define PRUEBAHCSR04_H_

#include "main.h"

#define MODO_ECO 0
#define MODO_NIVEL 1
#define MODO_PRUEBA MODO_ECO

#define AUTO_EN_MARCHA true // parámetro de ActualizarMedidorNivel (solo MODO_NIVEL)

extern volatile uint32_t g_cuentasEco;
extern volatile uint32_t g_ecoUs;
extern volatile uint32_t g_distanciaMm;
extern volatile uint32_t g_lecturas;
extern volatile uint32_t g_sinRespuesta;
extern volatile bool g_anomalo;
extern volatile uint32_t g_cambiosMedida;

void PruebaHcsr04(void); // llamar en el loop principal

#endif /* PRUEBAHCSR04_H_ */
