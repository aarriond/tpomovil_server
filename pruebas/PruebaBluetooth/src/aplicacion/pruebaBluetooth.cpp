/*
 * pruebaBluetooth.cpp
 */

#include "main.h"

#define ESPERA_LED_MS 2000 // sin tráfico: vuelve el azul
#define ESPERA_LED_ECO_MS 500
#define TIMEOUT_TRAMA_MS 100 // máximo entre dos bytes de una misma trama

enum motivo_t
{
	MOTIVO_NINGUNO = 0,
	MOTIVO_CHECKSUM,
	MOTIVO_LARGO,
	MOTIVO_CAMPOS,
	MOTIVO_CORTADA,
	MOTIVO_FORMATO
};

volatile uint32_t g_bytesRx = 0;
volatile uint32_t g_bytesTx = 0;
volatile uint32_t g_tramasOk = 0;
volatile uint32_t g_tramasMal = 0;
volatile uint32_t g_motivoMal = MOTIVO_NINGUNO;
volatile char g_ultimoPayload[MAX_PAYLOAD + 1] = {0};
volatile uint32_t g_tramasEnviadas = 0;
volatile uint32_t g_encendido = 0;
volatile uint32_t g_crucero = 0;

// ------------------------------------------------------------------------------------------
// Base de tiempo: contador de ms propio, atendido por el Scheduler del SysTick
// ------------------------------------------------------------------------------------------
class RelojMs : public PerifericoTemporizado
{
public:
	volatile uint32_t ms;

	RelojMs() : ms(0)
	{
		AddPerifericoTemporizado(this);
	}
	void HandlerDelPeriferico(void)
	{
		ms++;
	}
};

static RelojMs s_reloj;

// ------------------------------------------------------------------------------------------
// LED de la BRK
// ------------------------------------------------------------------------------------------
static void Led(bool r, bool g, bool b)
{
	r ? LED_R.SetPin() : LED_R.ClrPin();
	g ? LED_G.SetPin() : LED_G.ClrPin();
	b ? LED_B.SetPin() : LED_B.ClrPin();
}

#if MODO_PRUEBA == MODO_PROTOCOLO

// ------------------------------------------------------------------------------------------
// Armado de tramas
// ------------------------------------------------------------------------------------------
static char Hex(uint8_t v)
{
	v &= 0x0F;
	return (v < 10) ? ('0' + v) : ('A' + v - 10);
}

static int ValorHex(char c) // -1 si no es un dígito hexadecimal en mayúscula
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return -1;
}

static uint8_t Xor(const char *s, uint32_t n)
{
	uint8_t chk = 0;
	for (uint32_t i = 0; i < n; i++)
		chk ^= (uint8_t)s[i];
	return chk;
}

// Agrega el número en decimal a buf[i...] y devuelve el nuevo índice
static uint32_t Decimal(char *buf, uint32_t i, uint32_t n)
{
	char tmp[10];
	uint32_t k = 0;

	do
	{
		tmp[k++] = '0' + (n % 10);
		n /= 10;
	} while (n);
	while (k)
		buf[i++] = tmp[--k];
	return i;
}

static void EnviarTrama(const char *payload, uint32_t n)
{
	char trama[MAX_PAYLOAD + 6];
	uint32_t i = 0;
	uint8_t chk = Xor(payload, n);

	trama[i++] = '$';
	for (uint32_t k = 0; k < n; k++)
		trama[i++] = payload[k];
	trama[i++] = '*';
	trama[i++] = Hex(chk >> 4);
	trama[i++] = Hex(chk);
	trama[i++] = '\n';

	uartUsb.Transmit(trama, i);
	g_bytesTx += i;
}

// Trama de telemetría de ejemplo; el contador hace cambiar los valores
static void EnviarTelemetria(uint32_t cont)
{
	char p[MAX_PAYLOAD + 1];
	uint32_t n = 0;

	switch (cont % 3)
	{
		case 0: // $VEL,<km/h> (0..22)
			p[n++] = 'V';
			p[n++] = 'E';
			p[n++] = 'L';
			p[n++] = ',';
			n = Decimal(p, n, (cont / 3) % 23);
			break;
		case 1: // $RPM,<rpm> (15..150)
			p[n++] = 'R';
			p[n++] = 'P';
			p[n++] = 'M';
			p[n++] = ',';
			n = Decimal(p, n, 15 + ((cont / 3) * 9) % 136);
			break;
		default: // $COMB,<porcentaje>,<estado> (estado 2 = CARGADO)
			p[n++] = 'C';
			p[n++] = 'O';
			p[n++] = 'M';
			p[n++] = 'B';
			p[n++] = ',';
			n = Decimal(p, n, 100 - (cont / 3) % 101);
			p[n++] = ',';
			p[n++] = '2';
			break;
	}
	EnviarTrama(p, n);
	g_tramasEnviadas++;
}

// ------------------------------------------------------------------------------------------
// Parser de tramas recibidas (máquina chica propia)
// ------------------------------------------------------------------------------------------
enum estadoRx_t
{
	RX_ESPERA_INICIO,
	RX_PAYLOAD,
	RX_CHK_ALTO,
	RX_CHK_BAJO,
	RX_FIN
};

static estadoRx_t s_estado = RX_ESPERA_INICIO;
static char s_payload[MAX_PAYLOAD + 1];
static uint32_t s_largo = 0;
static int s_chkRecibido = 0;
static uint32_t s_ultimoByteMs = 0;
static uint32_t s_ultimoEventoMs = 0;

static void Rechazar(motivo_t motivo)
{
	g_tramasMal++;
	g_motivoMal = motivo;
	s_estado = RX_ESPERA_INICIO;
	Led(true, false, false);
	s_ultimoEventoMs = s_reloj.ms;
}

// Órdenes válidas: PWR,0 PWR,1 CRU,0 CRU,1
static bool OrdenValida(void)
{
	if (s_largo != 5 || s_payload[3] != ',')
		return false;
	if (s_payload[4] != '0' && s_payload[4] != '1')
		return false;
	return (s_payload[0] == 'P' && s_payload[1] == 'W' && s_payload[2] == 'R') ||
	       (s_payload[0] == 'C' && s_payload[1] == 'R' && s_payload[2] == 'U');
}

static void TramaCompleta(void)
{
	s_estado = RX_ESPERA_INICIO;

	if (Xor(s_payload, s_largo) != s_chkRecibido)
	{
		Rechazar(MOTIVO_CHECKSUM);
		return;
	}
	if (!OrdenValida())
	{
		Rechazar(MOTIVO_CAMPOS);
		return;
	}

	g_tramasOk++;
	for (uint32_t i = 0; i <= s_largo; i++) // copia con el '\0'
		g_ultimoPayload[i] = s_payload[i];

	uint32_t valor = s_payload[4] - '0';
	if (s_payload[0] == 'P')
		g_encendido = valor;
	else
		g_crucero = valor;

	EnviarTrama(s_payload, s_largo); // confirmación: la misma trama de vuelta
	Led(false, true, false);
	s_ultimoEventoMs = s_reloj.ms;
}

static void ProcesarByte(uint8_t b)
{
	if (b == '$') // inicia una trama nueva, descartando la que estaba a medias
	{
		s_estado = RX_PAYLOAD;
		s_largo = 0;
		return;
	}

	switch (s_estado)
	{
		case RX_ESPERA_INICIO:
			break; // los bytes antes de un '$' se ignoran

		case RX_PAYLOAD:
			if (b == '*')
			{
				s_payload[s_largo] = '\0';
				s_estado = RX_CHK_ALTO;
			}
			else if (b == '\n' || b == '\r')
				Rechazar(MOTIVO_FORMATO); // sin checksum
			else if (s_largo >= MAX_PAYLOAD)
				Rechazar(MOTIVO_LARGO);
			else
				s_payload[s_largo++] = (char)b;
			break;

		case RX_CHK_ALTO:
			if (ValorHex((char)b) < 0)
				Rechazar(MOTIVO_FORMATO);
			else
			{
				s_chkRecibido = ValorHex((char)b) << 4;
				s_estado = RX_CHK_BAJO;
			}
			break;

		case RX_CHK_BAJO:
			if (ValorHex((char)b) < 0)
				Rechazar(MOTIVO_FORMATO);
			else
			{
				s_chkRecibido |= ValorHex((char)b);
				s_estado = RX_FIN;
			}
			break;

		case RX_FIN:
			if (b == '\n')
				TramaCompleta();
			else if (b != '\r')
				Rechazar(MOTIVO_FORMATO);
			break;
	}
}

#endif // MODO_PROTOCOLO

// ------------------------------------------------------------------------------------------
// Rutina de prueba
// ------------------------------------------------------------------------------------------
void PruebaBluetooth(void)
{
	static bool s_primera = true;
	uint8_t b;

	if (s_primera)
	{
		Led(false, false, true); // azul: sin tráfico
		s_primera = false;
	}

#if MODO_PRUEBA == MODO_ECO
	static uint32_t s_ultimoRxMs = 0;
	static bool s_hayRx = false;

	while (uartUsb.RxMensaje(&b, 1))
	{
		g_bytesRx++;
		uartUsb.Transmit(&b, 1);
		g_bytesTx++;
		s_ultimoRxMs = s_reloj.ms;
		s_hayRx = true;
		Led(false, true, false);
	}

	if (s_hayRx && (uint32_t)(s_reloj.ms - s_ultimoRxMs) >= ESPERA_LED_ECO_MS)
	{
		s_hayRx = false;
		Led(false, false, true);
	}
#else
	static uint32_t s_proximoEnvioMs = PERIODO_TELEMETRIA_MS;
	static uint32_t s_cont = 0;

	// una trama a medias que se queda sin bytes se descarta
	if (s_estado != RX_ESPERA_INICIO && (uint32_t)(s_reloj.ms - s_ultimoByteMs) >= TIMEOUT_TRAMA_MS)
		Rechazar(MOTIVO_CORTADA);

	while (uartUsb.RxMensaje(&b, 1))
	{
		g_bytesRx++;
		s_ultimoByteMs = s_reloj.ms;
		ProcesarByte(b);
	}

	if ((int32_t)(s_reloj.ms - s_proximoEnvioMs) >= 0)
	{
		s_proximoEnvioMs += PERIODO_TELEMETRIA_MS;
		EnviarTelemetria(s_cont++);
	}

	if ((g_tramasOk || g_tramasMal) && (uint32_t)(s_reloj.ms - s_ultimoEventoMs) >= ESPERA_LED_MS)
		Led(false, false, true); // sin tráfico
#endif
}
