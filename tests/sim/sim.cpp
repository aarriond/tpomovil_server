/*
 * sim.cpp
 *
 * Modelo del LPC845 (solo lo que usa el firmware) y de los dispositivos externos de la placa.
 * Referencia: UM11029 (LPC84x User manual).
 */

#include "sim.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <map>

// ---------------------------------------------------------------------------------------------
// Rutinas de interrupción del firmware (mismas declaraciones que en sus headers)
// ---------------------------------------------------------------------------------------------
extern "C" void SysTick_Handler(void);
extern "C" void UART0_IRQHandler(void);
extern "C" void UART1_IRQHandler(void);
extern "C" void UART2_IRQHandler(void);
extern "C" void UART3_IRQHandler(void);
extern "C" void UART4_IRQHandler(void);
extern "C" void CTIMER0_IRQHandler(void);
extern "C" void ADC_SEQA_IRQHandler(void);
extern "C" void ADC_SEQB_IRQHandler(void);
extern "C" void PININT0_IRQHandler();
extern "C" void PININT1_IRQHandler();
extern "C" void PININT2_IRQHandler();
extern "C" void PININT3_IRQHandler();
extern "C" void PININT4_IRQHandler();
extern "C" void PININT5_IRQHandler();
extern "C" void PININT6_IRQHandler();
extern "C" void PININT7_IRQHandler();

// Reemplazo de inicOScilador(): el original llama a una rutina de la ROM en una dirección fija.
void inicOScilador(void)
{
	sim::Log("inicOScilador(): FRO a 30 MHz (simulado)");
}

// ---------------------------------------------------------------------------------------------
// Periféricos simulados (en cero antes de cualquier constructor: no tienen constructor)
// ---------------------------------------------------------------------------------------------
SimGpioBank sim_GPIO;
SimPint sim_PINT;
SimSysTick sim_SysTick;
SimNvic sim_NVIC;
SimCtimer sim_CTIMER0;
SimAdc sim_ADC0;
SimUsart sim_USART[5];
SYSCON_Type sim_SYSCON = {};
IOCON_Type sim_IOCON = {};

// swm.h escribe en la dirección real del SWM (PIN_ASSIGN = 0x4000C000) sin pasar por SWM0.
// Se reserva memoria en esa dirección antes de cualquier constructor global (prioridad 101),
// y SWM0 queda apuntando ahí también.
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *, size_t, unsigned long, unsigned long);
namespace
{
struct ReservaMemoriaFija
{
	ReservaMemoriaFija()
	{
		void *p = VirtualAlloc((void *)0x40000000, 0x10000, 0x3000 /* MEM_RESERVE | MEM_COMMIT */, 0x04 /* PAGE_READWRITE */);
		if (p != (void *)0x40000000)
		{
			fprintf(stderr, "sim: no se pudo reservar la memoria del SWM en 0x40000000\n");
			exit(3);
		}
	}
};
ReservaMemoriaFija g_reserva __attribute__((init_priority(101)));
} // namespace

namespace
{
const uint64_t NUNCA = ~0ULL;
const uint64_t CICLOS_POR_US_ = sim::CICLOS_POR_US;
bool EsSalidaPin(int port, int pin);

enum
{
	IRQ_UART0 = 3,
	IRQ_UART1 = 4,
	IRQ_UART2 = 5,
	IRQ_ADC_SEQA = 16,
	IRQ_ADC_SEQB = 17,
	IRQ_CTIMER0 = 23,
	IRQ_PININT0 = 24,
	IRQ_UART3 = 30, // compartida con PININT6
	IRQ_UART4 = 31, // compartida con PININT7
};

// Estado global. Todo con inicialización constante (ceros) o dentro de funciones.
uint64_t g_ahora = 0;
uint32_t g_ciclosPorAcceso = 2;
bool g_dentroDeIsr = false;
uint64_t g_accesosSinAvanzar = 0;

// ---- GPIO ----
uint32_t g_latch[2];
uint32_t g_dir[2];
uint32_t g_ext[2] = {(1u << 0) | (1u << 1) | (1u << 4), 0}; // botones sueltos (pull-up)
uint32_t g_flancos[2][32];
uint32_t g_subidas[2][32];
uint64_t g_ultimoCambio[2][32];
uint32_t g_silenciados[2] = {(1u << 8) | (1u << 16) | (1u << 19) | (1u << 26) | (1u << 27) | (1u << 28) | (1u << 29) | (1u << 30), 0};

// ---- PINT ----
uint32_t g_isel, g_ienr, g_ienf, g_rise, g_fall;

// ---- SysTick ----
uint32_t g_stCtrl; // ENABLE, TICKINT, CLKSOURCE (sin COUNTFLAG)
uint32_t g_stReload;
uint64_t g_stBase;           // ciclo en que el contador se cargó con RELOAD
uint64_t g_stRecargasVistas; // recargas ya convertidas en interrupción
uint64_t g_stRecargasFlag;   // recargas al último borrado de COUNTFLAG
bool g_stPendiente;

// ---- NVIC ----
uint32_t g_iser;
uint32_t g_ispr;
uint32_t g_atenciones[33]; // [32] = SysTick

// ---- CTIMER0 ----
uint32_t g_ctIr, g_ctTcr, g_ctPr, g_ctMcr, g_ctMr[4];
uint64_t g_ctBase; // ciclo en que TC valía 0 (si está corriendo)
uint32_t g_ctTcCongelado;

// ---- ADC ----
uint32_t g_adcCtrl;
uint32_t g_adcSeqCtrl[2];
uint32_t g_adcGdat[2];
uint32_t g_adcDat[12];
uint32_t g_adcInten;
uint16_t g_analogico[12];
uint32_t g_conversiones[12];
uint64_t g_adcFin[2] = {NUNCA, NUNCA};
int g_adcCanalEnCurso[2];
int g_adcUltimoCanal[2] = {-1, -1};
bool g_adcFlagSeq[2];

// ---- USART ----
struct Usart
{
	uint32_t cfg, intenset, brg, osr;
	bool rxListo;
	uint8_t rxDato;
	bool txOcupado;
	uint64_t txFin;
};
Usart g_usart[5] = {{0, 0, 0, 0xF, false, 0, false, NUNCA}, {0, 0, 0, 0xF, false, 0, false, NUNCA}, {0, 0, 0, 0xF, false, 0, false, NUNCA}, {0, 0, 0, 0xF, false, 0, false, NUNCA}, {0, 0, 0, 0xF, false, 0, false, NUNCA}};

// ---- Estado con constructor: dentro de funciones (se crean en el primer uso) ----
struct EventoPin
{
	int port, pin;
	bool nivel;
};
std::multimap<uint64_t, EventoPin> &EventosPin()
{
	static std::multimap<uint64_t, EventoPin> e;
	return e;
}
struct ByteRx
{
	int usart;
	uint8_t dato;
};
std::multimap<uint64_t, ByteRx> &EventosRx()
{
	static std::multimap<uint64_t, ByteRx> e;
	return e;
}
std::string &TxUart(int u)
{
	static std::string tx[5];
	return tx[u];
}
std::vector<std::string> &LogLineas()
{
	static std::vector<std::string> l;
	return l;
}
std::vector<std::string> &ErroresSim()
{
	static std::vector<std::string> e;
	return e;
}
std::string &NombreDe(int port, int pin)
{
	static std::string nombres[2][32];
	static bool iniciado = false;
	if (!iniciado)
	{
		iniciado = true;
		const struct
		{
			int port, pin;
			const char *nombre;
		} tabla[] = {
		    {0, 0, "FALLA"},
		    {0, 1, "MARCHA_DOWN"},
		    {0, 4, "MARCHA_UP"},
		    {0, 6, "ADC1_ACEL"},
		    {0, 23, "ADC3_FRENO"},
		    {0, 8, "LCD_D7"},
		    {0, 9, "EN_C4"},
		    {0, 13, "EN_C3"},
		    {0, 14, "EN_C2"},
		    {0, 15, "EN_C1"},
		    {0, 16, "STEP_CAJA"},
		    {0, 17, "DIR_CAJA"},
		    {0, 18, "EN_DRV"},
		    {0, 19, "STEP_MOTOR"},
		    {0, 20, "DIR_MOTOR"},
		    {0, 21, "TRIG"},
		    {0, 22, "ECHO"},
		    {0, 24, "UART_RX"},
		    {0, 25, "UART_TX"},
		    {0, 26, "LCD_RS"},
		    {0, 27, "LCD_EN"},
		    {0, 28, "LCD_D4"},
		    {0, 29, "LCD_D5"},
		    {0, 30, "LCD_D6"},
		    {1, 0, "LED_G"},
		    {1, 1, "LED_B"},
		    {1, 2, "LED_R"},
		};
		for (const auto &t : tabla)
			nombres[t.port][t.pin] = t.nombre;
	}
	return nombres[port][pin];
}

void Error(const char *fmt, ...)
{
	char buf[512];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
	ErroresSim().push_back(buf);
	sim::Log("ERROR DEL MODELO: %s", buf);
}

// ---- HC-SR04 ----
enum ModoHcsr04
{
	HC_DISTANCIA,
	HC_SIN_ECO,
	HC_MUERTO
};
ModoHcsr04 g_hcModo = HC_DISTANCIA;
double g_hcMm = 1000.0;
double g_hcRetardoUs = 450.0;
uint64_t g_hcSubidaTrig = NUNCA;
bool g_hcOcupado = false;
uint32_t g_hcDisparos;

// ---- HD44780 ----
bool g_lcd4bits = false;
bool g_lcdMitadAlta = true;
uint8_t g_lcdAlta;
uint8_t g_lcdDir;
char g_lcdDdram[0x80];
uint32_t g_lcdComandos;
char g_lcdLogueado[2][17];

// ------------------------------------------------------------------------------------------
// Pines
// ------------------------------------------------------------------------------------------
bool NivelPin(int port, int pin)
{
	uint32_t m = 1u << pin;
	return (g_dir[port] & m) ? (g_latch[port] & m) : (g_ext[port] & m);
}

void PintPorCambio(int port, int pin, bool nivel);
void Hcsr04PorCambio(int port, int pin, bool nivel);
void LcdPorCambio(int port, int pin, bool nivel);

// Llamar después de cambiar latch, dir o nivel externo, con el nivel que tenía el pin antes
void RevisarCambio(int port, int pin, bool antes, const char *causa)
{
	bool despues = NivelPin(port, pin);
	if (antes == despues)
		return;
	g_flancos[port][pin]++;
	if (despues)
		g_subidas[port][pin]++;
	g_ultimoCambio[port][pin] = g_ahora;
	if (!(g_silenciados[port] & (1u << pin)))
	{
		const std::string &n = NombreDe(port, pin);
		sim::Log("P%d.%-2d %-11s %d -> %d  (%s)", port, pin, n.empty() ? "?" : n.c_str(), antes, despues, causa);
	}
	PintPorCambio(port, pin, despues);
	Hcsr04PorCambio(port, pin, despues);
	LcdPorCambio(port, pin, despues);
}

void EscribirLatch(int port, uint32_t nuevo)
{
	uint32_t viejo = g_latch[port];
	if (viejo == nuevo)
		return;
	uint32_t niveles[32];
	for (int b = 0; b < 32; b++)
		niveles[b] = NivelPin(port, b);
	g_latch[port] = nuevo;
	for (int b = 0; b < 32; b++)
		if ((viejo ^ nuevo) & (1u << b))
			RevisarCambio(port, b, niveles[b], "salida");
}

void EscribirDir(int port, uint32_t nuevo)
{
	uint32_t viejo = g_dir[port];
	if (viejo == nuevo)
		return;
	for (int b = 0; b < 32; b++)
	{
		uint32_t m = 1u << b;
		if ((viejo ^ nuevo) & m)
		{
			bool antes = NivelPin(port, b);
			g_dir[port] = (g_dir[port] & ~m) | (nuevo & m);
			const std::string &n = NombreDe(port, b);
			if (!(g_silenciados[port] & m))
				sim::Log("P%d.%-2d %-11s DIR -> %s", port, b, n.empty() ? "?" : n.c_str(), (nuevo & m) ? "salida" : "entrada");
			RevisarCambio(port, b, antes, "cambio de dirección");
		}
	}
}

void EscribirExterno(int port, int pin, bool nivel)
{
	bool antes = NivelPin(port, pin);
	if (nivel)
		g_ext[port] |= 1u << pin;
	else
		g_ext[port] &= ~(1u << pin);
	RevisarCambio(port, pin, antes, "externo");
}

// ------------------------------------------------------------------------------------------
// PINT
// ------------------------------------------------------------------------------------------
int PinDeCanal(int canal)
{
	return (int)(sim_SYSCON.PINTSEL[canal] & 0x3F);
}

uint32_t IstActual(void)
{
	uint32_t ist = 0;
	for (int i = 0; i < 8; i++)
	{
		uint32_t m = 1u << i;
		if (g_isel & m)
		{
			int p = PinDeCanal(i);
			bool nivel = NivelPin(p / 32, p % 32);
			bool activoAlto = g_ienf & m;
			if ((g_ienr & m) && nivel == activoAlto)
				ist |= m;
		}
		else if (((g_rise & g_ienr) | (g_fall & g_ienf)) & m)
			ist |= m;
	}
	return ist;
}

void PintPorCambio(int port, int pin, bool nivel)
{
	for (int i = 0; i < 8; i++)
	{
		if (PinDeCanal(i) != port * 32 + pin)
			continue;
		if (!(sim_SYSCON.SYSAHBCLKCTRL0 & (1u << 28)))
			continue; // PINT sin reloj (GPIO_INT)
		if (nivel)
			g_rise |= 1u << i;
		else
			g_fall |= 1u << i;
	}
}

// ------------------------------------------------------------------------------------------
// SysTick
// ------------------------------------------------------------------------------------------
uint64_t StPeriodo(void)
{
	return (uint64_t)g_stReload + 1;
}
bool StCorriendo(void)
{
	return (g_stCtrl & 1) && g_stReload != 0;
}
uint64_t StRecargas(uint64_t t)
{
	if (!StCorriendo() || t < g_stBase)
		return 0;
	return (t - g_stBase) / StPeriodo();
}
uint64_t StProxima(void)
{
	if (!StCorriendo())
		return NUNCA;
	return g_stBase + (g_stRecargasVistas + 1) * StPeriodo();
}

// ------------------------------------------------------------------------------------------
// CTIMER0
// ------------------------------------------------------------------------------------------
uint64_t CtCiclosPorCuenta(void)
{
	return (uint64_t)g_ctPr + 1;
}
bool CtCorriendo(void)
{
	return g_ctTcr & 1;
}
uint32_t CtTc(void)
{
	if (!CtCorriendo())
		return g_ctTcCongelado;
	return (uint32_t)((g_ahora - g_ctBase) / CtCiclosPorCuenta());
}
uint64_t CtProximoMatch(void)
{
	if (!CtCorriendo() || !(g_ctMcr & 0x7))
		return NUNCA;
	uint64_t t = g_ctBase + (uint64_t)g_ctMr[0] * CtCiclosPorCuenta();
	if (t < g_ahora)
		return NUNCA; // TC ya pasó MR0: hasta el desborde de 32 bits
	return t;
}

// ------------------------------------------------------------------------------------------
// HC-SR04
// ------------------------------------------------------------------------------------------
void Hcsr04PorCambio(int port, int pin, bool nivel)
{
	if (port != 0 || pin != 21 || !EsSalidaPin(0, 21))
		return;
	if (nivel)
	{
		g_hcSubidaTrig = g_ahora;
		return;
	}
	if (g_hcSubidaTrig == NUNCA)
		return;
	double anchoUs = (g_ahora - g_hcSubidaTrig) / (double)CICLOS_POR_US_;
	g_hcSubidaTrig = NUNCA;
	if (anchoUs < 10.0)
	{
		sim::Log("HC-SR04: pulso de TRIG de %.2f us (< 10 us): ignorado", anchoUs);
		return;
	}
	if (g_hcOcupado)
	{
		sim::Log("HC-SR04: TRIG con una medición en curso: ignorado");
		return;
	}
	g_hcDisparos++;
	if (g_hcModo == HC_MUERTO)
		return;
	double ecoUs = (g_hcModo == HC_SIN_ECO) ? 38000.0 : g_hcMm * 5.8;
	g_hcOcupado = true;
	uint64_t subida = g_ahora + (uint64_t)(g_hcRetardoUs * CICLOS_POR_US_);
	EventosPin().insert({subida, {0, 22, true}});
	EventosPin().insert({subida + (uint64_t)(ecoUs * CICLOS_POR_US_), {0, 22, false}});
}

// ------------------------------------------------------------------------------------------
// HD44780: EN P0.27, RS P0.26, D4..D7 = P0.28, P0.29, P0.30, P0.8. Se lee al bajar EN.
// ------------------------------------------------------------------------------------------
void LcdByte(uint8_t b, bool rs)
{
	if (rs)
	{
		g_lcdDdram[g_lcdDir & 0x7F] = (char)b;
		g_lcdDir = (g_lcdDir + 1) & 0x7F;
		return;
	}
	g_lcdComandos++;
	if (b == 0x01)
	{
		memset(g_lcdDdram, ' ', sizeof(g_lcdDdram));
		g_lcdDir = 0;
	}
	else if ((b & 0xFE) == 0x02)
		g_lcdDir = 0;
	else if (b & 0x80)
		g_lcdDir = b & 0x7F;
}

void LcdPorCambio(int port, int pin, bool nivel)
{
	if (port != 0 || pin != 27 || nivel)
		return;
	uint8_t nib = (NivelPin(0, 28) ? 1 : 0) | (NivelPin(0, 29) ? 2 : 0) | (NivelPin(0, 30) ? 4 : 0) | (NivelPin(0, 8) ? 8 : 0);
	bool rs = NivelPin(0, 26);
	if (!g_lcd4bits)
	{
		// Modo 8 bits: D0..D3 a masa, solo cuenta la parte alta
		uint8_t b = nib << 4;
		if (!rs && (b & 0xF0) == 0x20)
		{
			g_lcd4bits = true;
			g_lcdMitadAlta = true;
		}
		if (!rs)
			g_lcdComandos++;
		return;
	}
	if (g_lcdMitadAlta)
	{
		g_lcdAlta = nib;
		g_lcdMitadAlta = false;
		return;
	}
	g_lcdMitadAlta = true;
	LcdByte((uint8_t)((g_lcdAlta << 4) | nib), rs);
}

std::string LcdLinea(int linea)
{
	std::string s(g_lcdDdram + (linea ? 0x40 : 0), 16);
	for (auto &c : s)
		if (c == 0)
			c = ' ';
	return s;
}

void LoguearLcdSiCambio(void)
{
	for (int l = 0; l < 2; l++)
	{
		std::string s = LcdLinea(l);
		if (s != g_lcdLogueado[l])
		{
			memcpy(g_lcdLogueado[l], s.c_str(), 17);
			sim::Log("LCD[%d] = \"%s\"", l, s.c_str());
		}
	}
}

// ------------------------------------------------------------------------------------------
// ADC
// ------------------------------------------------------------------------------------------
void AdcIniciar(int seq)
{
	uint32_t canales = g_adcSeqCtrl[seq] & 0xFFF;
	if (!(g_adcSeqCtrl[seq] & (1u << 31)) || !canales)
		return;
	if (g_adcFin[seq] != NUNCA)
		return; // ya hay una conversión en curso
	// Paso a paso: el canal siguiente al último convertido dentro de la secuencia
	int c = g_adcUltimoCanal[seq];
	for (int k = 0; k < 12; k++)
	{
		c = (c + 1) % 12;
		if (canales & (1u << c))
			break;
	}
	g_adcCanalEnCurso[seq] = c;
	g_adcFin[seq] = g_ahora + 10 * CICLOS_POR_US_; // ~10 us por conversión
}

void AdcTerminar(int seq)
{
	int c = g_adcCanalEnCurso[seq];
	g_adcFin[seq] = NUNCA;
	g_adcUltimoCanal[seq] = c;
	uint32_t dato = (1u << 31) | ((uint32_t)c << 26) | ((uint32_t)(g_analogico[c] & 0xFFF) << 4);
	g_adcDat[c] = dato;
	g_adcGdat[seq] = dato;
	g_conversiones[c]++;
	if (!(g_adcSeqCtrl[seq] & (1u << 18))) // sin SINGLESTEP: sigue con el resto de la secuencia
	{
		uint32_t resto = (g_adcSeqCtrl[seq] & 0xFFF) & ~((2u << c) - 1);
		if (resto)
			AdcIniciar(seq);
	}
	g_adcFlagSeq[seq] = true;
}

// ------------------------------------------------------------------------------------------
// USART
// ------------------------------------------------------------------------------------------
uint64_t UsartCiclosPorByte(int u)
{
	uint64_t c = 10ULL * (g_usart[u].brg + 1) * (g_usart[u].osr + 1);
	return c ? c : 1;
}
uint32_t UsartStat(int u)
{
	uint32_t s = 0;
	if (g_usart[u].rxListo)
		s |= 1u << 0;
	if (!g_usart[u].txOcupado)
		s |= (1u << 2) | (1u << 3);
	return s;
}

// ------------------------------------------------------------------------------------------
// Eventos de hardware e interrupciones
// ------------------------------------------------------------------------------------------
void ProcesarHardwareHasta(uint64_t t);

// Cada acceso a un registro: pasa un poco de tiempo y se procesa el hardware hasta ahí
void Acceso(void)
{
	g_ahora += g_ciclosPorAcceso;
	ProcesarHardwareHasta(g_ahora);
	if (++g_accesosSinAvanzar == 200000000ULL)
		Error("el firmware hizo 200 millones de accesos sin volver al test: ¿espera activa infinita?");
}

uint64_t ProximoEvento(void)
{
	uint64_t t = NUNCA;
	if (!EventosPin().empty())
		t = std::min(t, EventosPin().begin()->first);
	if (!EventosRx().empty())
		t = std::min(t, EventosRx().begin()->first);
	t = std::min(t, StProxima());
	t = std::min(t, CtProximoMatch());
	t = std::min(t, std::min(g_adcFin[0], g_adcFin[1]));
	for (int u = 0; u < 5; u++)
		if (g_usart[u].txOcupado)
			t = std::min(t, g_usart[u].txFin);
	return t;
}

// Procesa un evento de hardware con tiempo <= t. Devuelve false si no había ninguno.
bool ProcesarUnEvento(uint64_t t)
{
	uint64_t prox = ProximoEvento();
	if (prox == NUNCA || prox > t)
		return false;
	uint64_t guardado = g_ahora;
	if (prox > g_ahora)
		g_ahora = prox;

	if (!EventosPin().empty() && EventosPin().begin()->first == prox)
	{
		EventoPin e = EventosPin().begin()->second;
		EventosPin().erase(EventosPin().begin());
		if (e.port == 0 && e.pin == 22 && !e.nivel)
			g_hcOcupado = false;
		EscribirExterno(e.port, e.pin, e.nivel);
	}
	else if (!EventosRx().empty() && EventosRx().begin()->first == prox)
	{
		ByteRx b = EventosRx().begin()->second;
		EventosRx().erase(EventosRx().begin());
		Usart &u = g_usart[b.usart];
		if (!(u.cfg & 1))
			sim::Log("UART%d: llegó 0x%02X con la UART deshabilitada: se pierde", b.usart, b.dato);
		else
		{
			if (u.rxListo)
				sim::Log("UART%d: overrun, se pierde 0x%02X", b.usart, u.rxDato);
			u.rxDato = b.dato;
			u.rxListo = true;
		}
	}
	else if (StProxima() == prox)
	{
		g_stRecargasVistas++;
		if (g_stCtrl & 2)
			g_stPendiente = true;
	}
	else if (CtProximoMatch() == prox)
	{
		g_ctIr |= 1;
		if (g_ctMcr & 2) // reset del TC en el match
			g_ctBase = prox + CtCiclosPorCuenta();
		if (g_ctMcr & 4) // stop
		{
			g_ctTcCongelado = g_ctMr[0];
			g_ctTcr &= ~1u;
		}
	}
	else if (g_adcFin[0] == prox)
		AdcTerminar(0);
	else if (g_adcFin[1] == prox)
		AdcTerminar(1);
	else
	{
		for (int u = 0; u < 5; u++)
			if (g_usart[u].txOcupado && g_usart[u].txFin == prox)
			{
				g_usart[u].txOcupado = false;
				g_usart[u].txFin = NUNCA;
				break;
			}
	}
	if (guardado > g_ahora)
		g_ahora = guardado;
	return true;
}

bool g_procesando = false;
void ProcesarHardwareHasta(uint64_t t)
{
	if (g_procesando)
		return;
	g_procesando = true;
	while (ProcesarUnEvento(t))
		;
	g_procesando = false;
}

// Línea de interrupción de cada IRQ (nivel), según el estado de los periféricos
bool LineaIrq(int irq)
{
	if (irq >= IRQ_PININT0 && irq <= IRQ_PININT0 + 7)
	{
		if (IstActual() & (1u << (irq - IRQ_PININT0)))
			return true;
	}
	int u = -1;
	if (irq == IRQ_UART0)
		u = 0;
	else if (irq == IRQ_UART1)
		u = 1;
	else if (irq == IRQ_UART2)
		u = 2;
	else if (irq == IRQ_UART3)
		u = 3;
	else if (irq == IRQ_UART4)
		u = 4;
	if (u >= 0 && (g_usart[u].cfg & 1) && (g_usart[u].intenset & UsartStat(u) & 0x5))
		return true;
	if (irq == IRQ_CTIMER0)
		return (g_ctIr & 1) && (g_ctMcr & 1);
	if (irq == IRQ_ADC_SEQA)
		return g_adcFlagSeq[0] && (g_adcInten & 1);
	if (irq == IRQ_ADC_SEQB)
		return g_adcFlagSeq[1] && (g_adcInten & 2);
	return false;
}

void LlamarIrq(int irq)
{
	switch (irq)
	{
		case IRQ_UART0:
			UART0_IRQHandler();
			break;
		case IRQ_UART1:
			UART1_IRQHandler();
			break;
		case IRQ_UART2:
			UART2_IRQHandler();
			break;
		case IRQ_ADC_SEQA:
			ADC_SEQA_IRQHandler();
			break;
		case IRQ_ADC_SEQB:
			ADC_SEQB_IRQHandler();
			break;
		case IRQ_CTIMER0:
			CTIMER0_IRQHandler();
			break;
		case IRQ_PININT0 + 0:
			PININT0_IRQHandler();
			break;
		case IRQ_PININT0 + 1:
			PININT1_IRQHandler();
			break;
		case IRQ_PININT0 + 2:
			PININT2_IRQHandler();
			break;
		case IRQ_PININT0 + 3:
			PININT3_IRQHandler();
			break;
		case IRQ_PININT0 + 4:
			PININT4_IRQHandler();
			break;
		case IRQ_PININT0 + 5:
			PININT5_IRQHandler();
			break;
		case IRQ_PININT0 + 6:
			if (IstActual() & (1u << 6))
				PININT6_IRQHandler();
			else
				UART3_IRQHandler();
			break;
		case IRQ_PININT0 + 7:
			if (IstActual() & (1u << 7))
				PININT7_IRQHandler();
			else
				UART4_IRQHandler();
			break;
	}
}

// Atiende de a una las interrupciones pendientes y habilitadas (todas con igual prioridad)
void AtenderInterrupciones(void)
{
	if (g_dentroDeIsr)
		return;
	for (int vueltas = 0; vueltas < 100000; vueltas++)
	{
		ProcesarHardwareHasta(g_ahora);
		// Las líneas en alto quedan pendientes en el NVIC aunque la IRQ esté deshabilitada
		for (int i = 0; i < 32; i++)
			if (LineaIrq(i))
				g_ispr |= 1u << i;

		if (g_stPendiente)
		{
			g_stPendiente = false;
			g_atenciones[32]++;
			g_dentroDeIsr = true;
			SysTick_Handler();
			g_dentroDeIsr = false;
			continue;
		}
		int irq = -1;
		for (int i = 0; i < 32; i++)
			if ((g_ispr & g_iser) & (1u << i))
			{
				irq = i;
				break;
			}
		if (irq < 0)
			return;
		g_ispr &= ~(1u << irq);
		g_atenciones[irq]++;
		g_dentroDeIsr = true;
		LlamarIrq(irq);
		g_dentroDeIsr = false;
		if (!LineaIrq(irq))
			continue;
	}
	Error("más de 100000 interrupciones seguidas sin volver al programa principal (¿una ISR que no limpia su flag?)");
}
} // namespace

// ---------------------------------------------------------------------------------------------
// Acceso a los registros simulados
// ---------------------------------------------------------------------------------------------
namespace
{
template <typename T>
int Indice(const void *self, const T *base)
{
	return (int)((const char *)self - (const char *)base) / (int)sizeof(T);
}
} // namespace

uint32_t SimRead(SimRegId reg, const void *self)
{
	Acceso();
	int i;
	switch (reg)
	{
		case R_GPIO_B:
			i = Indice(self, &sim_GPIO.B[0][0]);
			return NivelPin(i / 32, i % 32) ? 1 : 0;
		case R_GPIO_W:
			i = Indice(self, &sim_GPIO.W[0][0]);
			return NivelPin(i / 32, i % 32) ? 0xFFFFFFFFu : 0;
		case R_GPIO_DIR:
			return g_dir[Indice(self, &sim_GPIO.DIR[0])];
		case R_GPIO_PIN:
			i = Indice(self, &sim_GPIO.PIN[0]);
			return (g_latch[i] & g_dir[i]) | (g_ext[i] & ~g_dir[i]);
		case R_GPIO_SET:
			return g_latch[Indice(self, &sim_GPIO.SET[0])];
		case R_PINT_ISEL:
			return g_isel;
		case R_PINT_IENR:
			return g_ienr;
		case R_PINT_IENF:
			return g_ienf;
		case R_PINT_RISE:
			return g_rise;
		case R_PINT_FALL:
			return g_fall;
		case R_PINT_IST:
			return IstActual();
		case R_ST_CTRL:
		{
			uint64_t r = StRecargas(g_ahora);
			uint32_t v = g_stCtrl;
			if (r > g_stRecargasFlag)
				v |= 1u << 16;
			g_stRecargasFlag = r; // leer CTRL borra COUNTFLAG
			return v;
		}
		case R_ST_RELOAD:
			return g_stReload;
		case R_ST_CURR:
			if (!StCorriendo())
				return 0;
			return g_stReload - (uint32_t)((g_ahora - g_stBase) % StPeriodo());
		case R_ST_CALIB:
			return 0;
		case R_NVIC_ISER:
			return g_iser;
		case R_NVIC_ICER:
			return g_iser;
		case R_NVIC_ISPR:
			return g_ispr;
		case R_CT_IR:
			return g_ctIr;
		case R_CT_TCR:
			return g_ctTcr;
		case R_CT_TC:
			return CtTc();
		case R_CT_PR:
			return g_ctPr;
		case R_CT_MCR:
			return g_ctMcr;
		case R_CT_MR:
			return g_ctMr[Indice(self, &sim_CTIMER0.MR[0])];
		case R_ADC_CTRL:
			return g_adcCtrl;
		case R_ADC_SEQ_CTRL:
			return g_adcSeqCtrl[Indice(self, &sim_ADC0.SEQ_CTRL[0])];
		case R_ADC_SEQ_GDAT:
		{
			i = Indice(self, &sim_ADC0.SEQ_GDAT[0]);
			uint32_t v = g_adcGdat[i];
			g_adcGdat[i] &= ~(1u << 31); // leer borra DATAVALID
			g_adcFlagSeq[i] = false;     // y el flag de fin de conversión
			return v;
		}
		case R_ADC_DAT:
		{
			i = Indice(self, &sim_ADC0.DAT[0]);
			uint32_t v = g_adcDat[i];
			g_adcDat[i] &= ~(1u << 31);
			return v;
		}
		case R_ADC_INTEN:
			return g_adcInten;
		default:
			break;
	}

	// Registros de USART: el índice es el número de USART
	int u = (int)(((const char *)self - (const char *)&sim_USART[0]) / (int)sizeof(SimUsart));
	switch (reg)
	{
		case R_U_CFG:
			return g_usart[u].cfg;
		case R_U_STAT:
			return UsartStat(u);
		case R_U_INTENSET:
			return g_usart[u].intenset;
		case R_U_RXDAT:
			g_usart[u].rxListo = false;
			return g_usart[u].rxDato;
		case R_U_TXDAT:
			return 0;
		case R_U_BRG:
			return g_usart[u].brg;
		case R_U_OSR:
			return g_usart[u].osr;
		default:
			break;
	}
	Error("lectura de un registro de solo escritura o no modelado (id %d)", (int)reg);
	return 0;
}

void SimWrite(SimRegId reg, const void *self, uint32_t v)
{
	Acceso();
	int i;
	switch (reg)
	{
		case R_GPIO_B:
		{
			i = Indice(self, &sim_GPIO.B[0][0]);
			int port = i / 32, b = i % 32;
			uint32_t m = 1u << b;
			EscribirLatch(port, (v & 0xFF) ? (g_latch[port] | m) : (g_latch[port] & ~m));
			return;
		}
		case R_GPIO_W:
		{
			i = Indice(self, &sim_GPIO.W[0][0]);
			int port = i / 32, b = i % 32;
			uint32_t m = 1u << b;
			EscribirLatch(port, v ? (g_latch[port] | m) : (g_latch[port] & ~m));
			return;
		}
		case R_GPIO_DIR:
			EscribirDir(Indice(self, &sim_GPIO.DIR[0]), v);
			return;
		case R_GPIO_PIN:
			i = Indice(self, &sim_GPIO.PIN[0]);
			EscribirLatch(i, v);
			return;
		case R_GPIO_SET:
			i = Indice(self, &sim_GPIO.SET[0]);
			EscribirLatch(i, g_latch[i] | v);
			return;
		case R_GPIO_CLR:
			i = Indice(self, &sim_GPIO.CLR[0]);
			EscribirLatch(i, g_latch[i] & ~v);
			return;
		case R_GPIO_NOT:
			i = Indice(self, &sim_GPIO.NOT[0]);
			EscribirLatch(i, g_latch[i] ^ v);
			return;
		case R_GPIO_DIRSET:
			i = Indice(self, &sim_GPIO.DIRSET[0]);
			EscribirDir(i, g_dir[i] | v);
			return;
		case R_GPIO_DIRCLR:
			i = Indice(self, &sim_GPIO.DIRCLR[0]);
			EscribirDir(i, g_dir[i] & ~v);
			return;
		case R_GPIO_DIRNOT:
			i = Indice(self, &sim_GPIO.DIRNOT[0]);
			EscribirDir(i, g_dir[i] ^ v);
			return;

		case R_PINT_ISEL:
			g_isel = v & 0xFF;
			return;
		case R_PINT_IENR:
			g_ienr = v & 0xFF;
			return;
		case R_PINT_SIENR:
			g_ienr |= v & 0xFF;
			return;
		case R_PINT_CIENR:
			g_ienr &= ~v;
			return;
		case R_PINT_IENF:
			g_ienf = v & 0xFF;
			return;
		case R_PINT_SIENF:
			g_ienf |= v & 0xFF;
			return;
		case R_PINT_CIENF:
			g_ienf &= ~v;
			return;
		case R_PINT_RISE:
			g_rise &= ~v;
			return; // escribir 1 borra
		case R_PINT_FALL:
			g_fall &= ~v;
			return;
		case R_PINT_IST:
			for (int k = 0; k < 8; k++)
			{
				uint32_t m = 1u << k;
				if (!(v & m))
					continue;
				if (g_isel & m)
					g_ienf ^= m; // modo nivel: invierte el nivel activo
				else
				{
					g_rise &= ~m; // modo flanco: borra la detección
					g_fall &= ~m;
				}
			}
			return;

		case R_ST_CTRL:
		{
			bool antes = StCorriendo();
			g_stCtrl = v & 0x7;
			if (!antes && StCorriendo())
			{
				g_stBase = g_ahora;
				g_stRecargasVistas = 0;
				g_stRecargasFlag = 0;
			}
			return;
		}
		case R_ST_RELOAD:
			g_stReload = v & 0xFFFFFF;
			return;
		case R_ST_CURR: // cualquier escritura pone el contador en 0 y borra COUNTFLAG
			g_stBase = g_ahora;
			g_stRecargasVistas = 0;
			g_stRecargasFlag = 0;
			return;
		case R_ST_CALIB:
			Error("escritura en SysTick->CALIB (solo lectura)");
			return;

		case R_NVIC_ISER:
			g_iser |= v;
			return; // escribir 1 habilita; 0 no cambia nada
		case R_NVIC_ICER:
			g_iser &= ~v;
			return;
		case R_NVIC_ISPR:
			g_ispr |= v;
			return;

		case R_CT_IR:
			g_ctIr &= ~v;
			return; // escribir 1 borra
		case R_CT_TCR:
		{
			uint32_t tc = CtTc();
			bool antes = CtCorriendo();
			g_ctTcr = v & 0x3;
			if (g_ctTcr & 2) // reset del contador
				tc = 0;
			if (CtCorriendo() && !antes)
				g_ctBase = g_ahora - (uint64_t)tc * CtCiclosPorCuenta();
			else if (!CtCorriendo())
				g_ctTcCongelado = tc;
			else if (g_ctTcr & 2)
				g_ctBase = g_ahora;
			return;
		}
		case R_CT_TC:
			if (CtCorriendo())
				g_ctBase = g_ahora - (uint64_t)v * CtCiclosPorCuenta();
			else
				g_ctTcCongelado = v;
			return;
		case R_CT_PR:
		{
			uint32_t tc = CtTc();
			g_ctPr = v;
			if (CtCorriendo())
				g_ctBase = g_ahora - (uint64_t)tc * CtCiclosPorCuenta();
			return;
		}
		case R_CT_MCR:
			g_ctMcr = v;
			return;
		case R_CT_MR:
			g_ctMr[Indice(self, &sim_CTIMER0.MR[0])] = v;
			return;

		case R_ADC_CTRL:
			if (v & (1u << 30))
			{
				sim::Log("ADC: autocalibración (instantánea en la simulación)");
				v &= ~(1u << 30);
			}
			g_adcCtrl = v;
			return;
		case R_ADC_SEQ_CTRL:
		{
			i = Indice(self, &sim_ADC0.SEQ_CTRL[0]);
			bool start = v & (1u << 26);
			g_adcSeqCtrl[i] = v & ~(1u << 26); // START se lee siempre en 0
			if (start)
				AdcIniciar(i);
			return;
		}
		case R_ADC_INTEN:
			g_adcInten = v;
			return;
		default:
			break;
	}

	int u = (int)(((const char *)self - (const char *)&sim_USART[0]) / (int)sizeof(SimUsart));
	switch (reg)
	{
		case R_U_CFG:
			g_usart[u].cfg = v;
			return;
		case R_U_STAT:
			return; // los bits que se borran escribiendo 1 no se modelan
		case R_U_INTENSET:
			g_usart[u].intenset |= v;
			return;
		case R_U_INTENCLR:
			g_usart[u].intenset &= ~v;
			return;
		case R_U_TXDAT:
			if (g_usart[u].txOcupado)
				Error("UART%d: escritura en TXDAT con el transmisor ocupado (se pisa un byte)", u);
			TxUart(u) += (char)(v & 0xFF);
			g_usart[u].txOcupado = true;
			g_usart[u].txFin = g_ahora + UsartCiclosPorByte(u);
			return;
		case R_U_BRG:
			g_usart[u].brg = v & 0xFFFF;
			return;
		case R_U_OSR:
			g_usart[u].osr = v & 0xF;
			return;
		default:
			break;
	}
	Error("escritura en un registro de solo lectura o no modelado (id %d)", (int)reg);
}

namespace
{
bool EsSalidaPin(int port, int pin)
{
	return g_dir[port] & (1u << pin);
}
} // namespace

// ---------------------------------------------------------------------------------------------
// API pública
// ---------------------------------------------------------------------------------------------
namespace sim
{
uint64_t Ciclos(void)
{
	return g_ahora;
}
double Us(void)
{
	return g_ahora / (double)CICLOS_POR_US;
}
double Ms(void)
{
	return g_ahora / (CICLOS_POR_US * 1000.0);
}

void AvanzarCiclos(uint64_t ciclos)
{
	uint64_t fin = g_ahora + ciclos;
	g_accesosSinAvanzar = 0;
	AtenderInterrupciones();
	while (true)
	{
		uint64_t prox = ProximoEvento();
		if (prox == NUNCA || prox > fin)
			break;
		if (prox > g_ahora)
			g_ahora = prox;
		ProcesarHardwareHasta(g_ahora);
		AtenderInterrupciones();
		LoguearLcdSiCambio();
	}
	if (g_ahora < fin)
		g_ahora = fin;
	AtenderInterrupciones();
	LoguearLcdSiCambio();
}
void AvanzarUs(double us)
{
	AvanzarCiclos((uint64_t)(us * CICLOS_POR_US));
}
void AvanzarMs(double ms)
{
	AvanzarCiclos((uint64_t)(ms * 1000.0 * CICLOS_POR_US));
}
void SetCiclosPorAcceso(uint32_t ciclos)
{
	g_ciclosPorAcceso = ciclos;
}

void SetPin(int port, int pin, bool nivel)
{
	EscribirExterno(port, pin, nivel);
}
void ProgramarPin(double enUs, int port, int pin, bool nivel)
{
	EventosPin().insert({g_ahora + (uint64_t)(enUs * CICLOS_POR_US), {port, pin, nivel}});
}
bool Pin(int port, int pin)
{
	return NivelPin(port, pin);
}
bool EsSalida(int port, int pin)
{
	return EsSalidaPin(port, pin);
}
uint32_t Flancos(int port, int pin)
{
	return g_flancos[port][pin];
}
uint32_t Subidas(int port, int pin)
{
	return g_subidas[port][pin];
}
double UltimoCambioUs(int port, int pin)
{
	return g_ultimoCambio[port][pin] / (double)CICLOS_POR_US;
}

void Apretar(int port, int pin, int rebotes, double periodoUs)
{
	double t = 0;
	for (int k = 0; k < rebotes; k++)
	{
		ProgramarPin(t, port, pin, false);
		ProgramarPin(t + periodoUs / 2, port, pin, true);
		t += periodoUs;
	}
	ProgramarPin(t, port, pin, false);
}
void Soltar(int port, int pin, int rebotes, double periodoUs)
{
	double t = 0;
	for (int k = 0; k < rebotes; k++)
	{
		ProgramarPin(t, port, pin, true);
		ProgramarPin(t + periodoUs / 2, port, pin, false);
		t += periodoUs;
	}
	ProgramarPin(t, port, pin, true);
}

void SetAnalogico(int canal, uint16_t cuenta)
{
	g_analogico[canal] = cuenta > 4095 ? 4095 : cuenta;
}
uint32_t Conversiones(int canal)
{
	return g_conversiones[canal];
}

void UartRx(int usart, const std::string &bytes)
{
	uint64_t t = g_ahora;
	for (char c : bytes)
	{
		t += UsartCiclosPorByte(usart);
		EventosRx().insert({t, {usart, (uint8_t)c}});
	}
}
std::string UartTx(int usart)
{
	return TxUart(usart);
}
void LimpiarUartTx(int usart)
{
	TxUart(usart).clear();
}

void Hcsr04Distancia(double mm)
{
	g_hcModo = HC_DISTANCIA;
	g_hcMm = mm;
}
void Hcsr04SinEco(void)
{
	g_hcModo = HC_SIN_ECO;
}
void Hcsr04Muerto(void)
{
	g_hcModo = HC_MUERTO;
}
void Hcsr04RetardoUs(double us)
{
	g_hcRetardoUs = us;
}
uint32_t Hcsr04Disparos(void)
{
	return g_hcDisparos;
}

std::string Lcd(int linea)
{
	return LcdLinea(linea);
}
uint32_t LcdComandos(void)
{
	return g_lcdComandos;
}

uint32_t Atenciones(int irq)
{
	return irq < 0 ? g_atenciones[32] : g_atenciones[irq];
}
bool IrqHabilitada(int irq)
{
	return g_iser & (1u << irq);
}

void Log(const char *fmt, ...)
{
	char buf[600];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
	char linea[700];
	snprintf(linea, sizeof(linea), "[%12.3f ms] %s", g_ahora / (CICLOS_POR_US * 1000.0), buf);
	LogLineas().push_back(linea);
}
void SilenciarPin(int port, int pin, bool silenciar)
{
	if (silenciar)
		g_silenciados[port] |= 1u << pin;
	else
		g_silenciados[port] &= ~(1u << pin);
}
void NombrarPin(int port, int pin, const char *nombre)
{
	NombreDe(port, pin) = nombre;
}
const char *NombrePin(int port, int pin)
{
	return NombreDe(port, pin).c_str();
}
const std::vector<std::string> &LineasLog(void)
{
	return LogLineas();
}
bool GuardarLog(const std::string &ruta)
{
	FILE *f = fopen(ruta.c_str(), "w");
	if (!f)
		return false;
	for (const auto &l : LogLineas())
		fprintf(f, "%s\n", l.c_str());
	fclose(f);
	return true;
}
const std::vector<std::string> &Errores(void)
{
	return ErroresSim();
}
} // namespace sim
