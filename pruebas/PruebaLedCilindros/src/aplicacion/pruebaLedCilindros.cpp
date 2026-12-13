/*
 * pruebaLedCilindros.cpp
 */

#include "main.h"

volatile uint32_t g_cilindroActivo = 0;
volatile uint32_t g_colorActivo = 0;
volatile uint32_t g_enablesActivos = 0;
volatile uint32_t g_maxEnablesActivos = 0;
volatile uint32_t g_cilindroExplosion = 0;
volatile uint32_t g_ordenExplosion = 0;
volatile uint32_t g_paso = 0;
volatile uint32_t g_pasosTotales = 0;
volatile uint32_t g_rpm = 0;
volatile uint32_t g_tPasoMs = 0;
volatile uint32_t g_barridos = 0;
volatile uint32_t g_pasoCableado = 0;

// ------------------------------------------------------------------------------------------
// Base de tiempo de 1 ms (el Scheduler del SysTick llama a HandlerDelPeriferico en cada tick)
// ------------------------------------------------------------------------------------------
class RelojMs : public PerifericoTemporizado
{
public:
	volatile uint32_t m_ms;

	RelojMs()
	{
		m_ms = 0;
		AddPerifericoTemporizado(this);
	}
	void HandlerDelPeriferico(void)
	{
		m_ms++;
	}
};

static RelojMs s_reloj;

// ------------------------------------------------------------------------------------------
// Lectura de los pines reales
// ------------------------------------------------------------------------------------------
static Gpio *const s_enables[4] = {&EN_C1, &EN_C2, &EN_C3, &EN_C4};

static void Observar(void)
{
	uint32_t activos = 0;
	uint32_t cilindro = 0;

	for (uint32_t i = 0; i < 4; i++)
	{
		if (s_enables[i]->GetPin())
		{
			activos++;
			cilindro = i + 1;
		}
	}

	uint32_t color = LED_R.GetPin() | (LED_G.GetPin() << 1) | (LED_B.GetPin() << 2);

	g_enablesActivos = activos;
	g_cilindroActivo = cilindro;
	g_colorActivo = color;
	if (activos > g_maxEnablesActivos)
		g_maxEnablesActivos = activos;

	// Rojo solo = el cilindro está en explosión
	if (activos == 1 && color == 1 && cilindro != g_cilindroExplosion)
	{
		g_cilindroExplosion = cilindro;
		g_ordenExplosion = (g_ordenExplosion * 10 + cilindro) % 10000;
	}
}

#if MODO_PRUEBA == MODO_CABLEADO
// ------------------------------------------------------------------------------------------
// MODO_CABLEADO: un cilindro por vez en un color fijo
// ------------------------------------------------------------------------------------------
static const uint8_t s_colores[4] = {1, 2, 4, 7}; // R, G, B, blanco (R+G+B)

static void MostrarCableado(uint32_t indice)
{
	uint32_t cilindro = indice / 4;
	uint8_t color = s_colores[indice % 4];

	for (uint32_t i = 0; i < 4; i++)
		*s_enables[i] = false; // antes de cambiar el color, así no hay destello en otro cilindro

	LED_R = color & 1;
	LED_G = (color >> 1) & 1;
	LED_B = (color >> 2) & 1;

	*s_enables[cilindro] = true;
}
#else
// ------------------------------------------------------------------------------------------
// MODO_CICLO_OTTO: la clase multiplexa, la rutina le da el ritmo
// ------------------------------------------------------------------------------------------
struct Velocidad
{
	uint32_t m_rpm;
	uint32_t m_pasos; // cuántos pasos se quedan en esa velocidad
};

static const Velocidad s_velocidades[] = {{15, 4}, {60, 8}, {150, 20}};
#define CANT_VELOCIDADES (sizeof(s_velocidades) / sizeof(s_velocidades[0]))
#endif

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
void PruebaLedCilindros(void)
{
	static bool s_primera = true;
	static uint32_t s_proximo = 0;

	uint32_t ahora = s_reloj.m_ms;

#if MODO_PRUEBA == MODO_CABLEADO
	if (s_primera)
	{
		MostrarCableado(0);
		s_proximo = ahora + PERIODO_CABLEADO_MS;
		s_primera = false;
	}

	if ((int32_t)(ahora - s_proximo) >= 0)
	{
		s_proximo += PERIODO_CABLEADO_MS;
		g_pasoCableado = (g_pasoCableado + 1) % 16;
		MostrarCableado(g_pasoCableado);
	}
#else
	static uint32_t s_proximoPaso = 0;
	static uint32_t s_indiceVelocidad = 0;
	static uint32_t s_pasosEnVelocidad = 0;

	if (s_primera)
	{
		g_rpm = VARIAR_VELOCIDAD ? s_velocidades[0].m_rpm : RPM_FIJAS;
		g_tPasoMs = 30000 / g_rpm;
		s_proximo = ahora + PERIODO_BARRIDO_MS;
		s_proximoPaso = ahora + g_tPasoMs;
		s_primera = false;
	}

	if ((int32_t)(ahora - s_proximo) >= 0)
	{
		s_proximo += PERIODO_BARRIDO_MS;
		cilindros.barridoMultiplexacion();
		g_barridos++;
	}

	if ((int32_t)(ahora - s_proximoPaso) >= 0)
	{
		cilindros.avanzarSecuencia();
		g_paso = (g_paso + 1) % 4;
		g_pasosTotales++;

#if VARIAR_VELOCIDAD
		s_pasosEnVelocidad++;
		if (s_pasosEnVelocidad >= s_velocidades[s_indiceVelocidad].m_pasos)
		{
			s_pasosEnVelocidad = 0;
			s_indiceVelocidad = (s_indiceVelocidad + 1) % CANT_VELOCIDADES;
			g_rpm = s_velocidades[s_indiceVelocidad].m_rpm;
			g_tPasoMs = 30000 / g_rpm;
		}
#endif
		s_proximoPaso += g_tPasoMs; // con la velocidad nueva, si cambió
	}
#endif

	Observar();
}
