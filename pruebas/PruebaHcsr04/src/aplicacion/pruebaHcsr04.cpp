/*
 * pruebaHcsr04.cpp
 */

#include "main.h"

#define CUENTAS_POR_US_PRUEBA (FREQ_CLOCK / 1000000)
#define DIST_MIN_MM 20  // zona ciega del sensor
#define DIST_MAX_MM 220 // D_VACIO + 2 cm

volatile uint32_t g_cuentasEco = 0;
volatile uint32_t g_ecoUs = 0;
volatile uint32_t g_distanciaMm = 0;
volatile uint32_t g_lecturas = 0;
volatile uint32_t g_sinRespuesta = 0;
volatile bool g_anomalo = false;
volatile uint32_t g_cambiosMedida = 0;

// ------------------------------------------------------------------------------------------
// LED de la BRK
// ------------------------------------------------------------------------------------------
static void Led(bool r, bool g, bool b)
{
	r ? LED_R.SetPin() : LED_R.ClrPin();
	g ? LED_G.SetPin() : LED_G.ClrPin();
	b ? LED_B.SetPin() : LED_B.ClrPin();
}

static void MostrarEco(bool invalida)
{
	if (invalida)
		Led(true, false, false);
	else
		Led(false, true, false);
}

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
void PruebaHcsr04(void)
{
	static bool s_primera = true;

	if (s_primera)
	{
		Led(false, false, true); // azul: sin lectura
		s_primera = false;
	}

#if MODO_PRUEBA == MODO_ECO
	if (ultrasonido.SinRespuesta())
	{
		g_sinRespuesta++;
		MostrarEco(true);
	}

	if (ultrasonido.HayMedicion())
	{
		g_cuentasEco = ultrasonido.GetCuentasEcho();
		g_ecoUs = g_cuentasEco / CUENTAS_POR_US_PRUEBA;
		g_distanciaMm = g_ecoUs * 10 / 58;
		g_lecturas++;

		MostrarEco(g_distanciaMm < DIST_MIN_MM || g_distanciaMm > DIST_MAX_MM);
	}
#else
	static int s_medidaAnterior = -1;

	ActualizarMedidorNivel(AUTO_EN_MARCHA);
	g_anomalo = NivelAnomalo();

	if (MEDIDA != s_medidaAnterior)
	{
		s_medidaAnterior = MEDIDA;
		g_cambiosMedida++;
	}

	if (g_anomalo)
		Led(true, false, false);
	else if (MEDIDA < 0)
		Led(false, false, true);
	else
		Led(false, true, false);
#endif
}
