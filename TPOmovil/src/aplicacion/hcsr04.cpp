/*
 * hcsr04.cpp
 */

#include "main.h"

hcsr04 *hcsr04::s_instancia = nullptr;

hcsr04::hcsr04(uint8_t portTrig, uint8_t pinTrig,
               uint8_t pint, uint8_t portEcho, uint8_t pinEcho)
    : m_trigger(portTrig, pinTrig, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH),
      m_echoPin(portEcho, pinEcho, Gpio::INACTIVE, Gpio::INPUT, Gpio::HIGH), // lo maneja el divisor R29/R30
      m_echo(pint, portEcho, pinEcho, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, CallbackEcho)
{
	m_ms = 0;
	m_tInicio = 0;
	m_tFin = 0;
	m_armado = false;
	m_subidaVista = false;
	m_medicionLista = false;
	m_sinRespuesta = false;
	m_triggerAlto = false;
	m_cuentaTrigger = 0;

	m_trigger.ClrPin();

	// Recién ahora la callback puede usar el objeto: hasta acá ignora los flancos
	s_instancia = this;
	AddPerifericoTemporizado(this);
}

void hcsr04::HandlerDelPeriferico(void)
{
	m_ms++;

	// Leer CTRL limpia COUNTFLAG. Desde acá, COUNTFLAG = 1 significa "el SysTick recargó
	// y ese tick todavía no se atendió" (lo usa Timestamp). Ningún otro código debe leer
	// SysTick->CTRL, porque borraría la bandera.
	uint32_t ctrl = SysTick->CTRL;
	(void)ctrl;

	// Fin del pulso de TRIGGER: duró un tick
	if (m_triggerAlto)
	{
		m_trigger.ClrPin();
		m_triggerAlto = false;
	}

	m_cuentaTrigger++;

	// ECHO no subió a tiempo: se descarta este disparo
	if (m_armado && !m_subidaVista && m_cuentaTrigger >= TIMEOUT_SUBIDA_MS)
	{
		m_armado = false;
		m_sinRespuesta = true;
	}

	if (m_cuentaTrigger >= PERIODO_TRIGGER_MS)
	{
		m_cuentaTrigger = 0;

		if (m_armado)
			m_sinRespuesta = true; // el ECHO anterior no terminó

		m_subidaVista = false;
		m_armado = true;
		m_trigger.SetPin();
		m_triggerAlto = true;
	}
}

void hcsr04::CallbackEcho(void)
{
	if (s_instancia)
		s_instancia->AtenderFlanco();
}

void hcsr04::AtenderFlanco(void)
{
	uint32_t t = Timestamp(); // primero, para no sumar latencia

	if (!m_armado)
		return; // flanco sin TRIGGER previo: ruido

	if (m_echoPin.GetPin())
	{
		m_tInicio = t; // flanco ascendente: empieza el eco
		m_subidaVista = true;
	}
	else if (m_subidaVista)
	{
		m_tFin = t; // flanco descendente: termina el eco
		m_armado = false;
		m_medicionLista = true;
	}
}

/*
 * Tiempo actual en cuentas del SysTick: ms * CUENTAS_POR_MS + cuentas transcurridas del ms en curso.
 * Se llama desde la ISR del PINT: con igual prioridad el SysTick no la interrumpe, así que m_ms no
 * avanza acá adentro. Si el contador ya recargó (COUNTFLAG = 1: tick todavía no atendido),
 * se relee CURR y se suma ese ms. HandlerDelPeriferico limpia COUNTFLAG en cada tick.
 */
uint32_t hcsr04::Timestamp(void)
{
	uint32_t ms = m_ms;
	uint32_t curr = SysTick->CURR;

	if (SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)
	{
		curr = SysTick->CURR;
		ms++;
	}

	return ms * CUENTAS_POR_MS + (CUENTAS_POR_MS - 1 - curr);
}

bool hcsr04::HayMedicion(void) const
{
	return m_medicionLista;
}

uint32_t hcsr04::GetCuentasEcho(void)
{
	m_medicionLista = false;
	return m_tFin - m_tInicio; // resta unsigned: tolera la vuelta del uint32
}

bool hcsr04::SinRespuesta(void)
{
	bool sinRespuesta = m_sinRespuesta;
	m_sinRespuesta = false;
	return sinRespuesta;
}

hcsr04::~hcsr04()
{
}
