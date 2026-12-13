/*
 * pruebaMotores.cpp
 */

#include "main.h"

volatile uint32_t g_rpmPrueba = 0;

// ------------------------------------------------------------------------------------------
// Base de tiempo de 1 ms (corre en la ISR del SysTick, a través del Scheduler)
// ------------------------------------------------------------------------------------------
class BaseDeTiempo : public PerifericoTemporizado
{
public:
	BaseDeTiempo()
	{
		m_ms = 0;
		AddPerifericoTemporizado(this);
	}
	void HandlerDelPeriferico(void)
	{
		m_ms++;
	}
	uint32_t Ms(void) const
	{
		return m_ms;
	}

private:
	volatile uint32_t m_ms;
};

static BaseDeTiempo s_reloj;

// ------------------------------------------------------------------------------------------
// Velocidad -> período del CTIMER
// ------------------------------------------------------------------------------------------
/*
 * Medio período de STEP en us (una interrupción del CTIMER invierte STEP una vez):
 *   pasos/s       = rpm * PASOS_POR_VUELTA / 60
 *   medio período = 1e6 / (2 * pasos/s) = 30e6 / (rpm * PASOS_POR_VUELTA)
 * Con 1/16: 15 rpm -> 625 us, 150 rpm -> 62 us.
 */
static uint32_t MedioPeriodoUs(uint32_t rpm)
{
	return 30000000UL / (rpm * PASOS_POR_VUELTA);
}

/*
 * El CTIMER se reinicia cuando TC llega a MR0, así que el período es MR0 + 1 cuentas:
 * se carga el medio período menos uno.
 */
static void FijarRpm(uint32_t rpm)
{
	g_rpmPrueba = rpm;
	CTimer0_SetPeriodo(MedioPeriodoUs(rpm) - 1);
}

// Callback del CTIMER0 (dentro de la ISR): un flanco de STEP en cada motor
static void PulsoStep(void)
{
#if PROBAR_MOTOR
	motorPrincipal.toggle();
#endif
#if PROBAR_CAJA
	motorCaja.toggle();
#endif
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

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
enum FasePrueba
{
	DETENIDO,
	SUBIENDO,
	ARRIBA,
	BAJANDO,
	ABAJO
};

static FasePrueba s_fase;
static uint32_t s_tFase;  // ms en que empezó la fase
static uint32_t s_tRampa; // ms del último escalón de la rampa
static bool s_adelante;

static void Arrancar(uint32_t ahora)
{
	s_adelante = !s_adelante;

	// DIR, STEP en reposo y ENABLE activo
	motorPrincipal.init(s_adelante);
	motorCaja.init(s_adelante);

	FijarRpm(RPM_MIN);
	CTimer0_Start();

	Led(false, s_adelante, !s_adelante);
	s_fase = SUBIENDO;
	s_tRampa = ahora;
}

static void Detener(uint32_t ahora)
{
	CTimer0_Stop();
	pinEnableShield.SetPin(); // deshabilita los dos DRV8825
	g_rpmPrueba = 0;

	Led(true, false, false);
	s_fase = DETENIDO;
	s_tFase = ahora;
}

void InicializarPruebaMotores(void)
{
	s_adelante = false; // el primer Arrancar lo invierte: arranca hacia adelante
	CTimer0_Config(MedioPeriodoUs(RPM_MIN) - 1, PulsoStep);
	Detener(s_reloj.Ms());
}

void PruebaMotores(void)
{
	uint32_t ahora = s_reloj.Ms();

	switch (s_fase)
	{
		case DETENIDO:
			if (ahora - s_tFase >= T_DETENIDO_MS)
				Arrancar(ahora);
			break;

		case SUBIENDO:
			if (ahora - s_tRampa >= PASO_RAMPA_MS)
			{
				s_tRampa = ahora;
				if (g_rpmPrueba < RPM_MAX)
					FijarRpm(g_rpmPrueba + 1);
				else
				{
					s_fase = ARRIBA;
					s_tFase = ahora;
				}
			}
			break;

		case ARRIBA:
			if (ahora - s_tFase >= T_MESETA_MS)
			{
				s_fase = BAJANDO;
				s_tRampa = ahora;
			}
			break;

		case BAJANDO:
			if (ahora - s_tRampa >= PASO_RAMPA_MS)
			{
				s_tRampa = ahora;
				if (g_rpmPrueba > RPM_MIN)
					FijarRpm(g_rpmPrueba - 1);
				else
				{
					s_fase = ABAJO;
					s_tFase = ahora;
				}
			}
			break;

		case ABAJO:
			if (ahora - s_tFase >= T_MESETA_MS)
				Detener(ahora);
			break;

		default:
			Detener(ahora);
			break;
	}
}
