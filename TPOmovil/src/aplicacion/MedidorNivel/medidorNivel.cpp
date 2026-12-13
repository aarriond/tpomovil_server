/*
 * medidorNivel.cpp
 *
 * Cuentas del SysTick -> µs -> % del tanque, todo en enteros:
 *   µs = cuentas / CUENTAS_POR_US        (30 cuentas por µs a 30 MHz)
 *   d  = µs / 58 cm = µs * 10 / 58 mm    -> se trabaja en µs: X mm equivalen a X * 58 / 10 µs
 *   MEDIDA = (D_VACIO - d) * 100 / (D_VACIO - D_LLENO)
 */

#include "main.h"

#define CUENTAS_POR_US (FREQ_CLOCK / 1000000)
#define MM_A_US(mm) (((mm) * 58) / 10)

#define ECO_MAXIMO_US 30000     // más largo: el sensor no recibió eco
#define D_MINIMO_US MM_A_US(20) // zona ciega: 2 cm
#define D_LLENO_US MM_A_US(D_LLENO_MM)
#define D_VACIO_US MM_A_US(D_VACIO_MM)
#define D_MAXIMO_US MM_A_US(D_VACIO_MM + 20) // hasta D_VACIO + 2 cm se toma como vacío

int MEDIDA = -1;

static int s_ventana[VENTANA_MEDIANA]; // últimas lecturas válidas, en %
static uint8_t s_cantidad = 0;         // lecturas válidas cargadas (hasta VENTANA_MEDIANA)
static uint8_t s_indice = 0;           // próxima posición a escribir (buffer circular)

static int s_minimo = -1;   // MEDIDA mínima desde el arranque; -1 = sin registrar
static uint8_t s_racha = 0; // lecturas seguidas inválidas o en subida
static bool s_enMarchaAnterior = false;

static void ReiniciarAnomalia(void)
{
	s_minimo = -1;
	s_racha = 0;
}

/*
 * Convierte el ancho del ECHO en % del tanque.
 * Devuelve false si la lectura es inválida (eco muy largo o fuera de rango).
 */
static bool CalcularNivel(uint32_t cuentas, int *nivel)
{
	uint32_t us = cuentas / CUENTAS_POR_US;

	if (us > ECO_MAXIMO_US || us < D_MINIMO_US || us > D_MAXIMO_US)
		return false;

	if (us >= D_VACIO_US)
	{
		*nivel = 0; // entre el fondo y 2 cm más abajo: vacío
		return true;
	}

	*nivel = (int)(((D_VACIO_US - us) * 100) / (D_VACIO_US - D_LLENO_US));
	return true;
}

static int Mediana(void)
{
	int orden[VENTANA_MEDIANA];

	for (uint8_t i = 0; i < VENTANA_MEDIANA; i++)
		orden[i] = s_ventana[i];

	// Inserción: con 5 elementos alcanza y sobra
	for (uint8_t i = 1; i < VENTANA_MEDIANA; i++)
	{
		int valor = orden[i];
		int j = i - 1;
		while (j >= 0 && orden[j] > valor)
		{
			orden[j + 1] = orden[j];
			j--;
		}
		orden[j + 1] = valor;
	}

	return orden[VENTANA_MEDIANA / 2];
}

static void ContarAnomalia(bool sospechosa)
{
	if (!sospechosa)
		s_racha = 0;
	else if (s_racha < RACHA_ANOMALIA)
		s_racha++;
}

void ActualizarMedidorNivel(bool autoEnMarcha)
{
	// Al arrancar el auto empieza de cero la cuenta y el mínimo
	if (autoEnMarcha && !s_enMarchaAnterior)
		ReiniciarAnomalia();
	s_enMarchaAnterior = autoEnMarcha;

	bool hayLectura = false;
	bool valida = false;
	int nivel = 0;

	if (ultrasonido.SinRespuesta())
	{
		hayLectura = true; // ECHO no subió a tiempo o no terminó: inválida
	}
	else if (ultrasonido.HayMedicion())
	{
		hayLectura = true;
		valida = CalcularNivel(ultrasonido.GetCuentasEcho(), &nivel);
	}

	if (!hayLectura)
		return;

	if (valida)
	{
		s_ventana[s_indice] = nivel;
		s_indice = (s_indice + 1) % VENTANA_MEDIANA;
		if (s_cantidad < VENTANA_MEDIANA)
			s_cantidad++;

		if (s_cantidad == VENTANA_MEDIANA)
			MEDIDA = Mediana(); // hasta tener 5 lecturas válidas queda en -1
	}

	if (!autoEnMarcha)
		return; // con el auto apagado no se cuentan anomalías

	// El tanque está sellado: con el auto en marcha el nivel no puede subir
	bool enSubida = valida && s_minimo >= 0 && nivel > s_minimo + MARGEN_SUBIDA;
	ContarAnomalia(!valida || enSubida);

	if (MEDIDA >= 0 && (s_minimo < 0 || MEDIDA < s_minimo))
		s_minimo = MEDIDA;
}

bool NivelAnomalo(void)
{
	return s_racha >= RACHA_ANOMALIA;
}

void ReiniciarMedidorNivel(void)
{
	MEDIDA = -1;
	s_cantidad = 0;
	s_indice = 0;
	ReiniciarAnomalia();
}
