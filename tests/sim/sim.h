/*
 * sim.h
 *
 * API del simulador del LPC845 para los tests.
 *
 * Tiempo: se mide en ciclos del reloj (30 MHz). El tiempo solo avanza cuando el test llama a
 * AvanzarUs/AvanzarMs (y un poco con cada acceso a un registro, ver SetCiclosPorAcceso). En cada
 * avance se procesan, en orden, los eventos de hardware (recargas del SysTick, matches del
 * CTIMER, fin de conversión del ADC, bytes de la UART, cambios programados en los pines) y se
 * atienden las interrupciones pendientes y habilitadas en el NVIC, de a una, por número de IRQ
 * (todas con la misma prioridad: ninguna interrumpe a otra). El SysTick va primero.
 *
 * Pines: cada pin tiene un nivel externo (lo que pone el "mundo": botones, sensores) y un latch
 * de salida. Si el pin es salida se ve el latch; si es entrada, el nivel externo.
 * Todo cambio de nivel queda en el log con el tiempo, salvo los pines silenciados.
 */

#ifndef SIM_H_
#define SIM_H_

#include <stdint.h>
#include <string>
#include <vector>

namespace sim
{
// ---------- Tiempo ----------
const uint32_t CICLOS_POR_US = 30;

uint64_t Ciclos(void);
double Us(void);
double Ms(void);

void AvanzarCiclos(uint64_t ciclos);
void AvanzarUs(double us);
void AvanzarMs(double ms);

// Ciclos que se suman por cada acceso a un registro simulado (por defecto 2). Hace que las
// esperas activas terminen y que pase tiempo dentro de una ISR.
void SetCiclosPorAcceso(uint32_t ciclos);

// ---------- Pines ----------
void SetPin(int port, int pin, bool nivel);                    // nivel externo, ahora
void ProgramarPin(double enUs, int port, int pin, bool nivel); // nivel externo, dentro de enUs
bool Pin(int port, int pin);                                   // nivel real del pin
bool EsSalida(int port, int pin);
uint32_t Flancos(int port, int pin); // cambios de nivel desde el inicio
uint32_t Subidas(int port, int pin);
double UltimoCambioUs(int port, int pin);

// Botón a masa con pull-up (activo bajo): rebota "rebotes" veces cada periodoUs y queda apretado
void Apretar(int port, int pin, int rebotes = 0, double periodoUs = 300);
void Soltar(int port, int pin, int rebotes = 0, double periodoUs = 300);

// ---------- ADC ----------
void SetAnalogico(int canal, uint16_t cuenta); // 0..4095
uint32_t Conversiones(int canal);

// ---------- UART ----------
void UartRx(int usart, const std::string &bytes); // llegan a la velocidad configurada
std::string UartTx(int usart);                    // todo lo transmitido hasta ahora
void LimpiarUartTx(int usart);

// ---------- Modelo del HC-SR04 (TRIG P0.21, ECHO P0.22) ----------
void Hcsr04Distancia(double mm); // ECHO = mm * 5,8 µs
void Hcsr04SinEco(void);         // ECHO de 38 ms (no recibió eco)
void Hcsr04Muerto(void);         // ECHO nunca sube
void Hcsr04RetardoUs(double us); // de la bajada de TRIG a la subida de ECHO (por defecto 450)
uint32_t Hcsr04Disparos(void);

// ---------- Modelo del LCD HD44780 (bus de 4 bits del esquemático) ----------
std::string Lcd(int linea); // 16 caracteres
uint32_t LcdComandos(void);

// ---------- Interrupciones ----------
uint32_t Atenciones(int irq); // veces que se atendió la IRQ (-1 = SysTick)
bool IrqHabilitada(int irq);

// ---------- Log ----------
void Log(const char *fmt, ...);
void SilenciarPin(int port, int pin, bool silenciar);
void NombrarPin(int port, int pin, const char *nombre);
const char *NombrePin(int port, int pin);
const std::vector<std::string> &LineasLog(void);
bool GuardarLog(const std::string &ruta);

// Errores del modelo (acceso a algo no simulado, espera activa infinita, etc.)
const std::vector<std::string> &Errores(void);
} // namespace sim

#endif /* SIM_H_ */
