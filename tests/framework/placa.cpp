#include "placa.h"
#include "main.h"

#include <cstdio>

namespace placa
{
void Arrancar(void)
{
	inicializacion();
}

void Pasada(void)
{
	MaquinaDeEstados();
}

void Correr(double ms, double periodoLoopUs)
{
	double fin = sim::Us() + ms * 1000.0;
	while (sim::Us() < fin)
	{
		sim::AvanzarUs(periodoLoopUs);
		MaquinaDeEstados();
	}
}

std::string Trama(const std::string &payload)
{
	unsigned chk = 0;
	for (char c : payload)
		chk ^= (unsigned char)c;
	char cola[8];
	snprintf(cola, sizeof(cola), "*%02X\n", chk);
	return "$" + payload + cola;
}

void EnviarDesdeQt(const std::string &payload)
{
	sim::Log("Qt -> placa: %s", payload.c_str());
	sim::UartRx(UART_USB, Trama(payload));
}

std::string TxQt(void)
{
	return sim::UartTx(UART_USB);
}

bool TxQtContiene(const std::string &texto)
{
	return TxQt().find(texto) != std::string::npos;
}
} // namespace placa
