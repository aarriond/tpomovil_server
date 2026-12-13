/*
 * pruebaBluetooth.h
 *
 * Rutina de prueba del USART con el HC-05 (clases Uart y ColaCircular). La UART trabaja
 * a 9600 baudios, 8N1: la interrupción solo mueve bytes entre el registro y las colas, y
 * la rutina los saca con RxMensaje(&byte, 1) desde el loop. Hay dos modos, elegidos con
 * MODO_PRUEBA:
 *
 * MODO_ECO (0): todo byte recibido se devuelve tal cual. Sirve con una terminal Bluetooth
 *   del celular (o una terminal serie de la PC si PINES_HC05 está en 0): lo que se escribe
 *   vuelve como eco.
 *   LED: azul = sin bytes en el último medio segundo, verde = llegaron bytes.
 *
 * MODO_PROTOCOLO (1): habla el protocolo del tablero con un parser mínimo propio (no usa
 *   ComunicacionQt ni la MDE). Tramas "$payload*XX\n", con XX = XOR de los caracteres del
 *   payload en dos dígitos hexadecimales en mayúscula. Se acepta "\r\n" como fin de trama.
 *   - Cada 500 ms envía una trama de telemetría de ejemplo, rotando entre
 *     $VEL,<km/h>  $RPM,<rpm>  $COMB,<porcentaje>,<estado>  con valores que cambian.
 *   - Recibe órdenes: $PWR,1 $PWR,0 $CRU,1 $CRU,0. Si la trama es válida cuenta y
 *     responde con la confirmación ($PWR,<1/0> o $CRU,<1/0>), como hace el firmware.
 *   - Se descarta sin respuesta (y se cuenta como mal) toda trama con checksum incorrecto
 *     o ausente, de más de 32 caracteres, con cabecera o campos inválidos, o cortada (más
 *     de 100 ms entre dos bytes de la misma trama). Un '$' siempre inicia una trama nueva.
 *   LED: azul = sin tráfico en los últimos 2 s, verde = última trama recibida OK,
 *   rojo = última trama rechazada.
 *
 * Variables para Live Expressions:
 *   g_bytesRx        bytes recibidos y sacados de la cola
 *   g_bytesTx        bytes entregados a Transmit()
 *   g_tramasOk       tramas válidas recibidas (solo MODO_PROTOCOLO)
 *   g_tramasMal      tramas rechazadas (solo MODO_PROTOCOLO)
 *   g_motivoMal      último motivo de rechazo: 1 checksum, 2 largo, 3 cabecera o campos,
 *                    4 trama cortada, 5 formato
 *   g_ultimoPayload  payload de la última trama válida (texto)
 *   g_tramasEnviadas telemetría enviada
 *   g_encendido      último valor recibido en $PWR
 *   g_crucero        último valor recibido en $CRU
 *
 * Pines: ver PINES_HC05.
 */

#ifndef PRUEBABLUETOOTH_H_
#define PRUEBABLUETOOTH_H_

#include "main.h"

#define MODO_ECO 0
#define MODO_PROTOCOLO 1
#define MODO_PRUEBA MODO_ECO

// 0: mismos pines que el proyecto principal hoy (TX P0.25, RX P0.24: puerto serie virtual de la
//    BRK por USB, sirve para probar con una terminal de la PC sin el HC-05).
// 1: pines del esquemático para el HC-05 (TX P0.24 -> RXD, RX P0.11 <- TXD).
#define PINES_HC05 1

#define PERIODO_TELEMETRIA_MS 500
#define MAX_PAYLOAD 27 // $ + payload + * + XX + \n = 32 caracteres

extern volatile uint32_t g_bytesRx;
extern volatile uint32_t g_bytesTx;
extern volatile uint32_t g_tramasOk;
extern volatile uint32_t g_tramasMal;
extern volatile uint32_t g_motivoMal;
extern volatile char g_ultimoPayload[MAX_PAYLOAD + 1];
extern volatile uint32_t g_tramasEnviadas;
extern volatile uint32_t g_encendido;
extern volatile uint32_t g_crucero;

void PruebaBluetooth(void); // llamar en el loop principal

#endif /* PRUEBABLUETOOTH_H_ */
