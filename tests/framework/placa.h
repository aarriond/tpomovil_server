/*
 * placa.h
 *
 * Ayudas para correr el firmware completo de TPOMovil en el simulador.
 * Pines según el esquemático (tpomovil_cad) e inicializacion.cpp.
 */

#ifndef PLACA_H_
#define PLACA_H_

#include "sim.h"
#include <string>

namespace placa
{
struct PinPlaca
{
	int port, pin;
};

const PinPlaca FALLA = {0, 0};
const PinPlaca MARCHA_DOWN = {0, 1};
const PinPlaca MARCHA_UP = {0, 4};
const PinPlaca EN_C1 = {0, 15};
const PinPlaca EN_C2 = {0, 14};
const PinPlaca EN_C3 = {0, 13};
const PinPlaca EN_C4 = {0, 9};
const PinPlaca LED_R = {1, 2};
const PinPlaca LED_G = {1, 0};
const PinPlaca LED_B = {1, 1};
const PinPlaca STEP_CAJA = {0, 16};
const PinPlaca DIR_CAJA = {0, 17};
const PinPlaca EN_DRV = {0, 18};
const PinPlaca STEP_MOTOR = {0, 19};
const PinPlaca DIR_MOTOR = {0, 20};
const PinPlaca TRIG = {0, 21};
const PinPlaca ECHO = {0, 22};

const int ADC_ACELERADOR = 1; // canal
const int ADC_FRENO = 3;
const int UART_USB = 0;

// Llama a inicializacion() del firmware (lo hace main_tests antes de cada test)
void Arrancar(void);

// Corre el programa principal: MaquinaDeEstados() cada periodoLoopUs de tiempo simulado
void Correr(double ms, double periodoLoopUs = 100.0);

// Una pasada del programa principal, sin avanzar el tiempo
void Pasada(void);

inline bool Pin(PinPlaca p)
{
	return sim::Pin(p.port, p.pin);
}
inline uint32_t Flancos(PinPlaca p)
{
	return sim::Flancos(p.port, p.pin);
}
inline void Apretar(PinPlaca p, int rebotes = 0)
{
	sim::Apretar(p.port, p.pin, rebotes);
}
inline void Soltar(PinPlaca p, int rebotes = 0)
{
	sim::Soltar(p.port, p.pin, rebotes);
}

// Trama del tablero Qt: "$<payload>*<XOR en hex>\n"
std::string Trama(const std::string &payload);
void EnviarDesdeQt(const std::string &payload);
std::string TxQt(void);
bool TxQtContiene(const std::string &texto);
} // namespace placa

#endif /* PLACA_H_ */
