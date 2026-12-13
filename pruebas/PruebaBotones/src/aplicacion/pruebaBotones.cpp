/*
 * pruebaBotones.cpp
 */

#include "main.h"

#define FALLA_DURACION_MS 1000
#define FALLA_SEMIPERIODO_MS 100

volatile uint32_t g_ms = 0; // milisegundos desde el arranque (base de tiempo del parpadeo)
volatile uint32_t g_cuentaSubir = 0;
volatile uint32_t g_cuentaBajar = 0;
volatile uint32_t g_cuentaPint = 0;
volatile uint8_t g_estadoSubir = 0;
volatile uint8_t g_estadoBajar = 0;
volatile uint8_t g_ultimoBoton = BOTON_NINGUNO;

// Interrupciones de falla que la rutina todavía no atendió (la ISR suma, la rutina descuenta)
static volatile uint32_t s_pendientes = 0;

// ------------------------------------------------------------------------------------------
// SysTick (1 ms): atiende el antirrebote de DigitalInputs (Scheduler) y cuenta milisegundos
// ------------------------------------------------------------------------------------------
void TickPrueba(void)
{
	Scheduler();
	g_ms++;
}

// ------------------------------------------------------------------------------------------
// ISR de la falla: solo cuenta y avisa
// ------------------------------------------------------------------------------------------
void IsrFallaPrueba(void)
{
	g_cuentaPint++;
	s_pendientes++;
}

// ------------------------------------------------------------------------------------------
// LED de la BRK
// ------------------------------------------------------------------------------------------
static void Led(bool r, bool g, bool b)
{
	r ? LED_R.SetPin() : LED_R.ClrPin();
	g ? LED_G.SetPin() : LED_G.ClrPin();
	b ? LED_B.SetPin() : LED_B.ClrPin();
}

static void MostrarUltimoBoton(void)
{
	if (g_ultimoBoton == BOTON_SUBIR)
		Led(false, true, false);
	else if (g_ultimoBoton == BOTON_BAJAR)
		Led(false, false, true);
	else
		Led(false, false, false);
}

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
void PruebaBotones(void)
{
	static bool s_primera = true;
	static bool s_prevSubir = false, s_prevBajar = false;
	static bool s_parpadeando = false;
	static uint32_t s_inicioFalla = 0;

	if (s_primera)
	{
		MostrarUltimoBoton();
		s_primera = false;
	}

	// Botones de marcha: se cuenta el flanco de suelto a apretado del estado ya filtrado
	g_estadoSubir = BotonSubirMarchaPresionado();
	g_estadoBajar = BotonBajarMarchaPresionado();

	if (g_estadoSubir && !s_prevSubir)
	{
		g_cuentaSubir++;
		g_ultimoBoton = BOTON_SUBIR;
		if (!s_parpadeando)
			MostrarUltimoBoton();
	}
	if (g_estadoBajar && !s_prevBajar)
	{
		g_cuentaBajar++;
		g_ultimoBoton = BOTON_BAJAR;
		if (!s_parpadeando)
			MostrarUltimoBoton();
	}
	s_prevSubir = g_estadoSubir;
	s_prevBajar = g_estadoBajar;

	// Falla: cada interrupción (re)inicia el parpadeo rojo de 1 s
	if (s_pendientes)
	{
		s_pendientes = 0;
		s_inicioFalla = g_ms;
		s_parpadeando = true;
	}

	if (s_parpadeando)
	{
		uint32_t transcurrido = g_ms - s_inicioFalla;

		if (transcurrido >= FALLA_DURACION_MS)
		{
			s_parpadeando = false;
			MostrarUltimoBoton();
		}
		else if ((transcurrido / FALLA_SEMIPERIODO_MS) % 2 == 0)
			Led(true, false, false);
		else
			Led(false, false, false);
	}
}
