/*
 * pruebaLcd.cpp
 */

#include "main.h"

volatile uint32_t g_segundos = 0;
volatile uint8_t g_pantalla = PANTALLA_NORMAL;
volatile uint32_t g_cambiosPantalla = 0;

// Los timers solo levantan un evento; el handler lo anota y la rutina lo atiende en el loop
static volatile bool s_pasoSegundo = false;
static volatile bool s_pasoMedioSegundo = false;

static void HandlerSegundo(void)
{
	s_pasoSegundo = true;
}

static void HandlerMedioSegundo(void)
{
	s_pasoMedioSegundo = true;
}

static Timer timerSegundo(HandlerSegundo, Timer::SEG);
static Timer timerMedioSegundo(HandlerMedioSegundo, Timer::DEC);

// ------------------------------------------------------------------------------------------
// Pantallas
// ------------------------------------------------------------------------------------------
static void MostrarPantalla(uint8_t pantalla)
{
	char linea1[LCD_LINE_SIZE + 1];

	switch (pantalla)
	{
		case PANTALLA_VELOCIDAD:
			LCD.Set("VELOCIDAD:      ", RENGLON0, 0);
			LCD.Set("22 km/h         ", RENGLON1, 0);
			break;
		case PANTALLA_FALLA:
			LCD.Set("ERROR E01:      ", RENGLON0, 0);
			LCD.Set("FALLA COMBUSTION", RENGLON1, 0);
			break;
		default:
			// Siempre 16 caracteres para borrar lo que había
			snprintf(linea1, sizeof(linea1), "T: %6lu s     ", (unsigned long)g_segundos);
			LCD.Set("TPOMovil LCD OK ", RENGLON0, 0);
			LCD.Set(linea1, RENGLON1, 0);
			break;
	}
}

// Qué pantalla corresponde al segundo s: la alternativa los DURACION_ALTERNATIVA_S segundos
// que siguen a cada múltiplo de PERIODO_ALTERNATIVA_S, alternando velocidad y falla
static uint8_t PantallaDelSegundo(uint32_t s)
{
	if (s == 0 || s % PERIODO_ALTERNATIVA_S >= DURACION_ALTERNATIVA_S)
		return PANTALLA_NORMAL;

	return ((s / PERIODO_ALTERNATIVA_S) % 2) ? PANTALLA_VELOCIDAD : PANTALLA_FALLA;
}

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
void PruebaLcd(void)
{
	static bool s_primera = true;

	if (s_primera)
	{
		s_primera = false;
		LED_R.ClrPin();
		LED_G.ClrPin();
		LED_B.ClrPin();
		MostrarPantalla(PANTALLA_NORMAL);
		timerSegundo.TimerStart(1);
		timerMedioSegundo.TimerStart(5);
	}

	timerSegundo.TmrEvent();
	timerMedioSegundo.TmrEvent();

	if (s_pasoMedioSegundo)
	{
		s_pasoMedioSegundo = false;
		timerMedioSegundo.TimerStart(5);
		LED_G.SetTogglePin();
	}

	if (s_pasoSegundo)
	{
		s_pasoSegundo = false;
		timerSegundo.TimerStart(1);
		g_segundos++;

		uint8_t pantalla = PantallaDelSegundo(g_segundos);
		if (pantalla != g_pantalla)
		{
			g_pantalla = pantalla;
			g_cambiosPantalla++;
		}
		MostrarPantalla(pantalla);
	}
}
