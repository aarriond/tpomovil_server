/*
 * pruebaAdc.cpp
 */

#include "main.h"

volatile uint32_t g_acelerador = 0;
volatile uint32_t g_freno = 0;
volatile uint32_t g_aceleradorPct = 0;
volatile uint32_t g_frenoPct = 0;

// ------------------------------------------------------------------------------------------
// LED de la BRK
// ------------------------------------------------------------------------------------------
static void Led(bool r, bool g, bool b)
{
	r ? LED_R.SetPin() : LED_R.ClrPin();
	g ? LED_G.SetPin() : LED_G.ClrPin();
	b ? LED_B.SetPin() : LED_B.ClrPin();
}

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
void PruebaAdc(void)
{
	// Cuenta que ya supera el UMBRAL_PCT % de la escala (cuenta * 100 > UMBRAL_PCT * ADC_MAXIMO)
	const uint32_t umbral = ADC_MAXIMO * UMBRAL_PCT / 100;

	g_acelerador = adcAcelerador.Get_resultado();
	g_freno = adcFreno.Get_resultado();
	g_aceleradorPct = g_acelerador * 100 / ADC_MAXIMO;
	g_frenoPct = g_freno * 100 / ADC_MAXIMO;

	if (g_freno > umbral)
		Led(true, false, false);
	else if (g_acelerador > umbral)
		Led(false, true, false);
	else
		Led(false, false, true);
}
