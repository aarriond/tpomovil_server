/*
 * Tests de los drivers de la cátedra (Modulos/) y de systick: contrato según headers,
 * comentarios y UM11029. Prefijo de nombre: drv_
 *
 * Pines libres usados (no chocan con la placa): P0.2, P0.3, P0.5, P0.7, P0.10, P0.11, P0.12,
 * P1.3..P1.9. Canales PINT 2..5.
 */
#include "test.h"
#include "placa.h"
#include "main.h"

#include <string>
#include <cstring>

namespace
{
// Avanza hasta justo después de un tick del SysTick (a lo sumo 20 us después), así los
// tiempos que se miden a continuación quedan alineados con los ticks de 1 ms.
void AlinearConTick(void)
{
	uint32_t n = sim::Atenciones(-1);
	while (sim::Atenciones(-1) == n)
		sim::AvanzarUs(20);
}

volatile uint32_t g_cuentaA;
volatile uint32_t g_cuentaB;
void cbA(void)
{
	g_cuentaA++;
}
void cbB(void)
{
	g_cuentaB++;
}

volatile uint32_t g_h1, g_h2, g_h3;
void h1(void)
{
	g_h1++;
}
void h2(void)
{
	g_h2++;
}
void h3(void)
{
	g_h3++;
}

// Periférico temporizado que cuenta las veces que el Scheduler lo llama
class Contador : public PerifericoTemporizado
{
public:
	volatile uint32_t n;
	Contador() : n(0)
	{
		AddPerifericoTemporizado(this);
	}
	void HandlerDelPeriferico(void)
	{
		n++;
	}
};
} // namespace

// =============================================================================================
// Gpio
// =============================================================================================

TEST(drv_gpio_salida_actividad_alta_y_baja)
{
	SPEC("Gpio.cpp: SetPin/ClrPin/GetPin con actividad HIGH y LOW");
	Gpio alta(Gpio::PORT0, 5, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	Gpio baja(Gpio::PORT0, 7, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);

	CHECK(sim::EsSalida(0, 5));
	CHECK(sim::EsSalida(0, 7));

	CHECK_EQ(alta.SetPin(), (uint8_t)Gpio::OK);
	CHECK(sim::Pin(0, 5));
	CHECK_EQ(alta.GetPin(), (uint8_t)1);
	CHECK_EQ(alta.ClrPin(), (uint8_t)Gpio::OK);
	CHECK(!sim::Pin(0, 5));
	CHECK_EQ(alta.GetPin(), (uint8_t)0);

	// Actividad baja: "activo" = nivel 0
	baja.SetPin();
	CHECK(!sim::Pin(0, 7));
	CHECK_EQ(baja.GetPin(), (uint8_t)1);
	baja.ClrPin();
	CHECK(sim::Pin(0, 7));
	CHECK_EQ(baja.GetPin(), (uint8_t)0);

	// Un pin no toca al vecino
	alta.SetPin();
	baja.SetPin();
	CHECK(sim::Pin(0, 5));
	CHECK(!sim::Pin(0, 7));
}

TEST(drv_gpio_toggle_operadores_y_direccion)
{
	SPEC("Gpio.h: SetTogglePin, operator=, operator bool, operator==, SetDir*");
	Gpio g(Gpio::PORT0, 10, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	Gpio h(Gpio::PORT0, 11, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);

	g.ClrPin();
	g.SetTogglePin();
	CHECK(sim::Pin(0, 10));
	g.SetTogglePin();
	CHECK(!sim::Pin(0, 10));

	g = true;
	CHECK(sim::Pin(0, 10));
	CHECK((bool)g);
	CHECK(g == true);
	g = false;
	CHECK(!sim::Pin(0, 10));
	CHECK(!(bool)g);
	CHECK(g == false);

	h = false;
	CHECK(g == h);
	h = true;
	CHECK(!(g == h));

	// Dirección
	CHECK_EQ(g.SetDirInputs(), (uint8_t)Gpio::OK);
	CHECK(!sim::EsSalida(0, 10));
	CHECK_EQ(g.SetDirOutputs(), (uint8_t)Gpio::OK);
	CHECK(sim::EsSalida(0, 10));
	g.SetToggleDir();
	CHECK(!sim::EsSalida(0, 10));
	g.SetToggleDir();
	CHECK(sim::EsSalida(0, 10));
}

TEST(drv_gpio_entrada_actividad_alta_y_baja)
{
	SPEC("Gpio.cpp: GetPin de una entrada, actividad HIGH y LOW; IOCON con el modo pedido");
	Gpio alta(Gpio::PORT0, 2, Gpio::PULLUP, Gpio::INPUT, Gpio::HIGH);
	Gpio baja(Gpio::PORT0, 3, Gpio::PULLUP, Gpio::INPUT, Gpio::LOW);

	CHECK(!sim::EsSalida(0, 2));
	CHECK(!sim::EsSalida(0, 3));

	sim::SetPin(0, 2, false);
	sim::SetPin(0, 3, false);
	CHECK_EQ(alta.GetPin(), (uint8_t)0);
	CHECK_EQ(baja.GetPin(), (uint8_t)1); // nivel 0 = activo

	sim::SetPin(0, 2, true);
	sim::SetPin(0, 3, true);
	CHECK_EQ(alta.GetPin(), (uint8_t)1);
	CHECK_EQ(baja.GetPin(), (uint8_t)0);

	// UM11029 IOCON: MODE (bits 4:3) = 2 es pull-up
	CHECK_EQ((IOCON->PIO[IOCON_INDEX_PIO0[2]] >> 3) & 3u, 2u);
}

TEST(drv_gpio_parametros_invalidos)
{
	SPEC("Gpio.cpp: puerto > 1 o bit > 31 devuelve ERROR y no toca el hardware");
	Gpio mal(2, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	CHECK_EQ(mal.SetPin(), (uint8_t)Gpio::ERROR);
	CHECK_EQ(mal.ClrPin(), (uint8_t)Gpio::ERROR);
	CHECK_EQ(mal.SetTogglePin(), (uint8_t)Gpio::ERROR);
	CHECK_EQ(mal.SetDirOutputs(), (uint8_t)Gpio::ERROR);
	CHECK_EQ(mal.GetPin(), (uint8_t)Gpio::ERROR);

	Gpio mal2(Gpio::PORT0, 32, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	CHECK_EQ(mal2.SetPin(), (uint8_t)Gpio::ERROR);
	CHECK_EQ(mal2.GetPin(), (uint8_t)Gpio::ERROR);
}

TEST(drv_gpio_tabla_iocon_sin_indices_repetidos)
{
	SPEC("Gpio.h IOCON_INDEX_PIO0/1 vs UM11029 tabla de registros IOCON: un registro por pin");
	int repetidos = 0;
	int visto[64];
	for (int i = 0; i < 64; i++)
		visto[i] = -1;
	for (int port = 0; port < 2; port++)
	{
		for (int bit = 0; bit < 32; bit++)
		{
			int idx = port ? IOCON_INDEX_PIO1[bit] : IOCON_INDEX_PIO0[bit];
			if (idx == 0 && !(port == 0 && bit == 17))
				continue; // 0 = pin sin entrada en la tabla
			if (visto[idx] >= 0)
			{
				repetidos++;
				sim::Log("IOCON[%d] repetido: P%d.%d y P%d.%d", idx, visto[idx] / 32, visto[idx] % 32, port, bit);
			}
			else
				visto[idx] = port * 32 + bit;
		}
	}
	CHECK_EQ(repetidos, 0);
}

TEST(drv_gpio_entrada_p0_8_configura_su_iocon)
{
	SPEC("UM11029 IOCON: PIO0_8 es el registro 14 (0x038); el 4 es PIO0_4");
	uint32_t antes4 = IOCON->PIO[4];
	Gpio g(Gpio::PORT0, 8, Gpio::PULLUP, Gpio::INPUT, Gpio::HIGH);
	CHECK_EQ(IOCON->PIO[4], antes4); // no debe tocar el registro de P0.4
	CHECK_EQ((IOCON->PIO[14] >> 3) & 3u, 2u);
}

// =============================================================================================
// IntExt
// =============================================================================================

TEST(drv_intext_flanco_ascendente)
{
	SPEC("IntExt.h: FLANCO + ASCENDENTE_ALTO; UM11029 PINT IENR");
	g_cuentaA = 0;
	sim::SetPin(0, 5, false);
	new IntExt(2, 0, 5, IntExt::FLANCO, IntExt::ASCENDENTE_ALTO, cbA);
	sim::AvanzarMs(2);
	CHECK_EQ(g_cuentaA, 0u); // sin flancos no hay llamadas

	sim::SetPin(0, 5, true);
	sim::AvanzarMs(1);
	CHECK_EQ(g_cuentaA, 1u);
	sim::AvanzarMs(5); // el pin queda en alto: no vuelve a llamar
	CHECK_EQ(g_cuentaA, 1u);

	sim::SetPin(0, 5, false); // la bajada no cuenta
	sim::AvanzarMs(1);
	CHECK_EQ(g_cuentaA, 1u);

	sim::SetPin(0, 5, true);
	sim::AvanzarMs(1);
	CHECK_EQ(g_cuentaA, 2u);
	CHECK_EQ(sim::Atenciones(24 + 2), 2u);
}

TEST(drv_intext_flanco_descendente_con_pullup)
{
	SPEC("IntExt.cpp set_flanco: DESCENDENTE_BAJO deja el pin con pull-up (IOCON MODE = 2)");
	g_cuentaA = 0;
	sim::SetPin(0, 7, true);
	new IntExt(3, 0, 7, IntExt::FLANCO, IntExt::DESCENDENTE_BAJO, cbA);
	CHECK_EQ((IOCON->PIO[IOCON_INDEX_PIO0[7]] >> 3) & 3u, 2u);
	sim::AvanzarMs(2);
	CHECK_EQ(g_cuentaA, 0u);

	sim::SetPin(0, 7, false);
	sim::AvanzarMs(1);
	CHECK_EQ(g_cuentaA, 1u);
	sim::SetPin(0, 7, true); // la subida no cuenta
	sim::AvanzarMs(1);
	CHECK_EQ(g_cuentaA, 1u);
	sim::SetPin(0, 7, false);
	sim::AvanzarMs(1);
	CHECK_EQ(g_cuentaA, 2u);
}

TEST(drv_intext_ambos_flancos)
{
	SPEC("IntExt.h: AMBOS_FLANCOS llama una vez por cada flanco");
	g_cuentaA = 0;
	sim::SetPin(0, 10, false);
	new IntExt(4, 0, 10, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, cbA);
	sim::AvanzarMs(1);
	for (int i = 1; i <= 3; i++)
	{
		sim::SetPin(0, 10, true);
		sim::AvanzarMs(1);
		CHECK_EQ(g_cuentaA, (uint32_t)(2 * i - 1));
		sim::SetPin(0, 10, false);
		sim::AvanzarMs(1);
		CHECK_EQ(g_cuentaA, (uint32_t)(2 * i));
	}
}

TEST(drv_intext_nivel_alto_sin_tormenta_ni_llamadas_al_bajar)
{
	SPEC("IntExt.h: NIVEL + ASCENDENTE_ALTO interrumpe con el pin en alto; UM11029 PINT: escribir IST en modo nivel invierte el nivel activo");
	g_cuentaA = 0;
	sim::SetPin(0, 11, false);
	new IntExt(3, 0, 11, IntExt::NIVEL, IntExt::ASCENDENTE_ALTO, cbA);
	sim::AvanzarMs(5);
	CHECK_EQ(g_cuentaA, 0u); // en bajo no interrumpe

	sim::SetPin(0, 11, true);
	sim::AvanzarMs(20);
	uint32_t c1 = g_cuentaA;
	CHECK(c1 >= 1u);
	CHECK(c1 <= 3u); // no debe haber tormenta mientras el nivel se mantiene

	sim::SetPin(0, 11, false);
	sim::AvanzarMs(20);
	CHECK_EQ(g_cuentaA, c1); // al bajar ya no hay nivel alto: no debe llamar

	sim::SetPin(0, 11, true); // y al volver a subir tiene que volver a avisar
	sim::AvanzarMs(20);
	CHECK(g_cuentaA > c1);
}

TEST(drv_intext_nivel_bajo_sin_tormenta_ni_llamadas_al_subir)
{
	SPEC("IntExt.h: NIVEL + DESCENDENTE_BAJO interrumpe con el pin en bajo");
	g_cuentaA = 0;
	sim::SetPin(0, 12, true);
	new IntExt(4, 0, 12, IntExt::NIVEL, IntExt::DESCENDENTE_BAJO, cbA);
	sim::AvanzarMs(5);
	CHECK_EQ(g_cuentaA, 0u); // en alto no interrumpe

	sim::SetPin(0, 12, false);
	sim::AvanzarMs(20);
	uint32_t c1 = g_cuentaA;
	CHECK(c1 >= 1u);
	CHECK(c1 <= 3u);

	sim::SetPin(0, 12, true);
	sim::AvanzarMs(20);
	CHECK_EQ(g_cuentaA, c1); // al subir ya no hay nivel bajo: no debe llamar

	sim::SetPin(0, 12, false);
	sim::AvanzarMs(20);
	CHECK(g_cuentaA > c1);
}

TEST(drv_intext_puerto1_y_canales_independientes)
{
	SPEC("IntExt.cpp: PINTSEL = puerto*32 + pin (UM11029 SYSCON PINTSEL); cada canal llama a su callback");
	g_cuentaA = 0;
	g_cuentaB = 0;
	sim::SetPin(1, 5, false);
	sim::SetPin(0, 5, false);
	sim::SetPin(1, 6, false);
	new IntExt(5, 1, 5, IntExt::FLANCO, IntExt::ASCENDENTE_ALTO, cbA);
	new IntExt(2, 1, 6, IntExt::FLANCO, IntExt::ASCENDENTE_ALTO, cbB);
	CHECK_EQ((uint32_t)SYSCON->PINTSEL[5], 37u);
	CHECK_EQ((uint32_t)SYSCON->PINTSEL[2], 38u);

	sim::SetPin(0, 5, true); // mismo bit, otro puerto: no debe disparar
	sim::AvanzarMs(2);
	CHECK_EQ(g_cuentaA, 0u);

	sim::SetPin(1, 5, true);
	sim::AvanzarMs(2);
	CHECK_EQ(g_cuentaA, 1u);
	CHECK_EQ(g_cuentaB, 0u);

	sim::SetPin(1, 6, true);
	sim::AvanzarMs(2);
	CHECK_EQ(g_cuentaA, 1u);
	CHECK_EQ(g_cuentaB, 1u);
}

TEST(drv_intext_parametros_invalidos_no_habilitan_la_irq)
{
	SPEC("LPC845: puertos 0 y 1, P0.0..P0.31, P1.0..P1.9 en el BRK; IntExt.cpp m_error");
	// P1.10 no existe en el BRK de 48 pines (el firmware lo rechaza)
	new IntExt(5, 1, 10, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, cbA);
	CHECK(!sim::IrqHabilitada(24 + 5));

	// Puerto 2 no existe en el LPC845
	new IntExt(4, 2, 0, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, cbA);
	CHECK(!sim::IrqHabilitada(24 + 4));

	// Bit 40 del puerto 0 no existe: PINTSEL = 40 terminaría en P1.8
	new IntExt(3, 0, 40, IntExt::FLANCO, IntExt::AMBOS_FLANCOS, cbA);
	CHECK(!sim::IrqHabilitada(24 + 3));
}

// =============================================================================================
// SysTick, Scheduler y PerifericoTemporizado
// =============================================================================================

TEST(drv_systick_inicializar_limites_y_periodo)
{
	SPEC("systick.cpp InicializarSysTick: 1 si ms = 0 o fuera de rango (24 bits), 0 si ok");
	CHECK_EQ(InicializarSysTick(0), 1u);
	CHECK_EQ((uint32_t)SysTick->RELOAD, 29999u); // sin cambios
	CHECK_EQ(InicializarSysTick(560), 1u);       // 560 * 30000 > 0xFFFFFF
	CHECK_EQ((uint32_t)SysTick->RELOAD, 29999u);
	CHECK_EQ(InicializarSysTick(0xFFFFFFFF), 1u);

	CHECK_EQ(InicializarSysTick(559), 0u); // 16 770 000 <= 0xFFFFFF
	CHECK_EQ((uint32_t)SysTick->RELOAD, 559u * 30000u - 1u);

	CHECK_EQ(InicializarSysTick(2), 0u);
	CHECK_EQ((uint32_t)SysTick->RELOAD, 59999u);
	uint32_t antes = sim::Atenciones(-1);
	sim::AvanzarMs(21);
	CHECK_EQ(sim::Atenciones(-1) - antes, 10u); // un tick cada 2 ms
}

TEST(drv_scheduler_llama_a_cada_periferico_en_cada_tick)
{
	SPEC("systick.cpp Scheduler / SysTick_InstalarCallback: handler en cada tick");
	Contador *a = new Contador();
	Contador *b = new Contador();
	AlinearConTick();
	uint32_t t0 = sim::Atenciones(-1);
	uint32_t a0 = a->n, b0 = b->n;
	sim::AvanzarMs(10);
	uint32_t ticks = sim::Atenciones(-1) - t0;
	CHECK_EQ(ticks, 10u);
	CHECK_EQ(a->n - a0, ticks);
	CHECK_EQ(b->n - b0, ticks);
	uint32_t an = a->n;

	// Un callback propio reemplaza al Scheduler; nullptr no rompe nada
	g_cuentaA = 0;
	SysTick_InstalarCallback(cbA);
	sim::AvanzarMs(5);
	CHECK(g_cuentaA >= 4u && g_cuentaA <= 6u);
	CHECK_EQ(a->n, an); // el Scheduler ya no corre
	SysTick_InstalarCallback(nullptr);
	uint32_t c = g_cuentaA;
	sim::AvanzarMs(3);
	CHECK_EQ(g_cuentaA, c);
}

TEST(drv_perifericos_temporizados_lista_llena)
{
	SPEC("PerifericoTemporizado.h: N_PERIF_TEMPORIZADOS = 50; la lista no puede crecer más allá del arreglo");
	while (PerifericoTemporizado::m_countPerifericosTemporizados < N_PERIF_TEMPORIZADOS)
		new Contador();
	CHECK_EQ((uint32_t)PerifericoTemporizado::m_countPerifericosTemporizados, (uint32_t)N_PERIF_TEMPORIZADOS);
	new Contador(); // el 51: se tiene que rechazar, no escribir fuera del arreglo
	CHECK_EQ((uint32_t)PerifericoTemporizado::m_countPerifericosTemporizados, (uint32_t)N_PERIF_TEMPORIZADOS);
}

// =============================================================================================
// Timer y MultiplesTimers
// =============================================================================================

TEST(drv_timer_bases_dec_seg_min)
{
	SPEC("Timer.h: DEC = 100 ms, SEG = 1 s, MIN = 60 s (ticks de 1 ms)");
	g_h1 = g_h2 = g_h3 = 0;
	Timer *d = new Timer(h1, Timer::DEC);
	Timer *s = new Timer(h2, Timer::SEG);
	Timer *m = new Timer(h3, Timer::MIN);
	AlinearConTick();
	d->TimerStart(3);
	s->TimerStart(2);
	m->TimerStart(1);

	sim::AvanzarMs(299.5);
	d->TmrEvent();
	CHECK_EQ(g_h1, 0u); // 3 décimas = 300 ms: todavía no
	sim::AvanzarMs(1);
	d->TmrEvent();
	CHECK_EQ(g_h1, 1u);

	sim::AvanzarMs(1698.5); // t = 1999 ms
	s->TmrEvent();
	CHECK_EQ(g_h2, 0u);
	sim::AvanzarMs(1.5);
	s->TmrEvent();
	CHECK_EQ(g_h2, 1u);

	sim::AvanzarMs(57998); // t = 59 998.5 ms
	m->TmrEvent();
	CHECK_EQ(g_h3, 0u);
	sim::AvanzarMs(1);
	m->TmrEvent();
	CHECK_EQ(g_h3, 0u); // 59 999,5 ms: falta un tick
	sim::AvanzarMs(1);
	m->TmrEvent();
	CHECK_EQ(g_h3, 1u);
}

TEST(drv_timer_un_solo_disparo_y_handler_solo_con_tmrevent)
{
	SPEC("Timer.cpp: el vencimiento levanta un flag; el handler corre solo en TmrEvent() y una vez; TimerStart(0) vence ya");
	g_h1 = 0;
	Timer *t = new Timer(h1, Timer::DEC);
	AlinearConTick();
	t->TimerStart(2);
	sim::AvanzarMs(500);
	CHECK_EQ(g_h1, 0u); // venció, pero nadie llamó a TmrEvent
	t->TmrEvent();
	CHECK_EQ(g_h1, 1u);
	t->TmrEvent();
	CHECK_EQ(g_h1, 1u); // el evento se consume
	sim::AvanzarMs(500);
	t->TmrEvent();
	CHECK_EQ(g_h1, 1u); // no se recarga solo

	// Tiempo 0: vence enseguida
	t->TimerStart(0);
	t->TmrEvent();
	CHECK_EQ(g_h1, 2u);

	// Re-armar desde el handler/aplicación vuelve a disparar
	t->TimerStart(1);
	sim::AvanzarMs(150);
	t->TmrEvent();
	CHECK_EQ(g_h1, 3u);
}

TEST(drv_timer_stop_cancela_el_vencimiento)
{
	SPEC("Timer.h TimerStop: detiene la cuenta y descarta el evento pendiente");
	g_h1 = 0;
	Timer *t = new Timer(h1, Timer::SEG);
	AlinearConTick();
	t->TimerStart(2);
	sim::AvanzarMs(500);
	t->TimerStop();
	sim::AvanzarMs(5000);
	t->TmrEvent();
	CHECK_EQ(g_h1, 0u);
	uint32_t resto = 99;
	t->GetTimer(resto);
	CHECK_EQ(resto, 0u);

	// Parado con el evento ya vencido: también se descarta
	t->TimerStart(1);
	sim::AvanzarMs(1100);
	t->TimerStop();
	t->TmrEvent();
	CHECK_EQ(g_h1, 0u);
}

TEST(drv_timer_stop_conserva_el_handler_del_constructor)
{
	SPEC("Timer.h: Timer(handler, base) + TimerStart(time) usa ese handler; TimerStop solo detiene (no debería olvidarlo)");
	g_h1 = 0;
	Timer *t = new Timer(h1, Timer::SEG);
	AlinearConTick();
	t->TimerStart(1);
	t->TimerStop();
	t->TimerStart(1); // reinicio con el mismo handler y la misma base
	sim::AvanzarMs(1500);
	t->TmrEvent();
	CHECK_EQ(g_h1, 1u);
}

TEST(drv_timer_pausa_y_gettimer)
{
	SPEC("Timer.h TimerPause(PAUSE/RUN), GetTimer devuelve lo que falta en unidades de la base");
	g_h1 = 0;
	Timer *t = new Timer(h1, Timer::SEG);
	AlinearConTick();
	t->TimerStart(10);
	uint32_t resto = 0;
	t->GetTimer(resto);
	CHECK_EQ(resto, 10u);

	sim::AvanzarMs(3200);
	t->GetTimer(resto);
	CHECK(resto == 6u || resto == 7u); // quedan 6,8 s

	t->TimerPause(Timer::PAUSE);
	uint32_t en_pausa = 0;
	t->GetTimer(en_pausa);
	sim::AvanzarMs(20000);
	uint32_t despues = 0;
	t->GetTimer(despues);
	CHECK_EQ(despues, en_pausa); // congelado
	t->TmrEvent();
	CHECK_EQ(g_h1, 0u);

	t->TimerPause(Timer::RUN);
	sim::AvanzarMs(6000);
	t->TmrEvent();
	CHECK_EQ(g_h1, 0u); // faltan unos 800 ms
	sim::AvanzarMs(1500);
	t->TmrEvent();
	CHECK_EQ(g_h1, 1u);
}

TEST(drv_multiples_timers_solo_llama_a_los_vencidos)
{
	SPEC("MultiplesTimers.h: TmrEventosVencidos() llama a TmrEvent() de cada Timer cargado; MAX_TIMERS = 20");
	g_h1 = g_h2 = g_h3 = 0;
	Timer *a = new Timer(h1, Timer::DEC);
	Timer *b = new Timer(h2, Timer::DEC);
	Timer *c = new Timer(h3, Timer::DEC);
	MultiplesTimers mt;
	mt << a << *b << c; // las dos formas del operador
	AlinearConTick();
	a->TimerStart(1);
	b->TimerStart(2);
	c->TimerStart(3);

	sim::AvanzarMs(150);
	mt.TmrEventosVencidos();
	CHECK_EQ(g_h1, 1u);
	CHECK_EQ(g_h2, 0u);
	CHECK_EQ(g_h3, 0u);
	mt.TmrEventosVencidos();
	CHECK_EQ(g_h1, 1u); // no repite

	sim::AvanzarMs(200);
	mt.TmrEventosVencidos();
	CHECK_EQ(g_h1, 1u);
	CHECK_EQ(g_h2, 1u);
	CHECK_EQ(g_h3, 1u);

	// Más timers que MAX_TIMERS: se ignoran los que sobran, sin pisar memoria
	MultiplesTimers lleno;
	g_cuentaA = 0;
	for (int i = 0; i < MAX_TIMERS + 1; i++)
	{
		Timer *t = new Timer(cbA, Timer::DEC);
		lleno << t;
		t->TimerStart(0); // vence ya
	}
	lleno.TmrEventosVencidos();
	CHECK_EQ(g_cuentaA, (uint32_t)MAX_TIMERS);
}

// =============================================================================================
// DigitalInputs
// =============================================================================================

TEST(drv_digitalinputs_antirrebote_activo_bajo_con_rebotes)
{
	SPEC("DigitalInputs.h: MAX_BOUNCE = 10 muestras de 1 ms iguales para cambiar de estado; rebotes cortos no lo cambian");
	sim::SetPin(0, 12, true); // pull-up, suelto
	DigitalInputs *b = new DigitalInputs(Gpio::PORT0, 12, Gpio::PULLUP, Gpio::LOW);
	CHECK_EQ(b->get(), (uint8_t)0);
	AlinearConTick();

	// 4 rebotes de 0,75 ms (6 ms en total) y queda apretado
	sim::Apretar(0, 12, 4, 1500);
	for (int i = 0; i < 12; i++) // 6 ms
	{
		sim::AvanzarUs(500);
		CHECK_EQ(b->get(), (uint8_t)0);
	}
	sim::AvanzarMs(2); // apretado desde hace ~2 ms: todavía falta
	CHECK_EQ(b->get(), (uint8_t)0);
	sim::AvanzarMs(15);
	CHECK_EQ(b->get(), (uint8_t)1);

	// Al soltar, lo mismo en sentido contrario
	sim::Soltar(0, 12, 4, 1500);
	sim::AvanzarMs(8);
	CHECK_EQ(b->get(), (uint8_t)1);
	sim::AvanzarMs(25);
	CHECK_EQ(b->get(), (uint8_t)0);
}

TEST(drv_digitalinputs_estado_estable_y_actividad_alta)
{
	SPEC("DigitalInputs.cpp: estado estable cambia tras MaxBounce ms; estado inicial sin demora; actividad HIGH y LOW");
	sim::SetPin(0, 11, false);
	sim::SetPin(0, 10, false); // activo bajo y ya apretado al crear
	DigitalInputs *alta = new DigitalInputs(Gpio::PORT0, 11, Gpio::PULLDOWN, Gpio::HIGH);
	DigitalInputs *baja = new DigitalInputs(Gpio::PORT0, 10, Gpio::PULLUP, Gpio::LOW);
	CHECK_EQ(alta->get(), (uint8_t)0);
	CHECK_EQ(baja->get(), (uint8_t)1); // lee el estado inicial al construirse

	AlinearConTick();
	sim::SetPin(0, 11, true);
	sim::AvanzarMs(9.5); // 9 muestras
	CHECK_EQ(alta->get(), (uint8_t)0);
	sim::AvanzarMs(1.5); // 10 muestras
	CHECK_EQ(alta->get(), (uint8_t)1);

	// Antirrebote propio: 3 muestras
	DigitalInputs *rapida = new DigitalInputs(Gpio::PORT0, 2, Gpio::PULLDOWN, Gpio::HIGH, 3);
	AlinearConTick();
	sim::SetPin(0, 2, true);
	sim::AvanzarMs(2.5);
	CHECK_EQ(rapida->get(), (uint8_t)0);
	sim::AvanzarMs(1);
	CHECK_EQ(rapida->get(), (uint8_t)1);
}

// =============================================================================================
// CTimer y DRV8825
// =============================================================================================

namespace
{
double g_instantes[512];
volatile uint32_t g_nInst;
void cbCt(void)
{
	if (g_nInst < 512)
		g_instantes[g_nInst] = sim::Us();
	g_nInst++;
}
DRV8825 *g_motor;
void cbAtender(void)
{
	g_motor->atenderInterrupcion();
}
void cbToggle(void)
{
	g_motor->toggle();
}
} // namespace

TEST(drv_ctimer_periodo_en_microsegundos)
{
	SPEC("CTimer.h: Config(periodo_us) interrumpe cada periodo_us (cuenta en us); UM11029 CTIMER MR0 con reset en el match");
	g_nInst = 0;
	uint32_t iser_antes = NVIC->ISER[0];
	CTimer0_Init(30);
	CHECK((NVIC->ISER[0] & iser_antes) == iser_antes); // no pisa las otras IRQ habilitadas
	CHECK(sim::IrqHabilitada(23));
	CTimer0_Config(100, cbCt);
	sim::AvanzarMs(2);
	CHECK_EQ(g_nInst, 0u); // sin Start no cuenta
	CTimer0_Start();
	sim::AvanzarMs(10);
	CHECK(g_nInst >= 90u && g_nInst <= 101u);
	CHECK(g_nInst > 10u);
	double t = (g_instantes[g_nInst - 1] - g_instantes[0]) / (g_nInst - 1);
	sim::Log("intervalo medio = %.3f us", t);
	CHECK(t > 99.5 && t < 100.5);

	// Callback nulo: no debe romper
	CTimer0_Config(100, nullptr);
	sim::AvanzarMs(1);
}

TEST(drv_ctimer_stop_start_y_cambio_de_periodo_en_caliente)
{
	SPEC("CTimer.h: Stop detiene, Start reanuda, SetPeriodo cambia la velocidad en caliente (sin esperar el desborde de 32 bits)");
	g_nInst = 0;
	CTimer0_Init(30);
	CTimer0_Config(1000, cbCt);
	CTimer0_Start();
	sim::AvanzarMs(10.5);
	CHECK(g_nInst >= 9u && g_nInst <= 11u);

	CTimer0_Stop();
	uint32_t n = g_nInst;
	sim::AvanzarMs(10);
	CHECK_EQ(g_nInst, n);

	CTimer0_Start();
	sim::AvanzarMs(5);
	CHECK(g_nInst - n >= 4u && g_nInst - n <= 6u);

	// Más rápido
	CTimer0_SetPeriodo(200);
	n = g_nInst;
	sim::AvanzarMs(10);
	CHECK(g_nInst - n >= 48u && g_nInst - n <= 51u);

	// Período largo con la cuenta avanzada y después uno corto: tiene que cambiar enseguida
	CTimer0_SetPeriodo(50000);
	sim::AvanzarMs(30);
	n = g_nInst;
	CTimer0_SetPeriodo(1000);
	sim::AvanzarMs(1.5);
	CHECK(g_nInst - n >= 1u);
}

TEST(drv_drv8825_init_direccion_enable_y_toggle)
{
	SPEC("DRV8825.h init(): DIR según el sentido, STEP en reposo, ENABLE (nENABLE activo bajo del DRV8825) habilitado; toggle() cambia STEP");
	Gpio step(Gpio::PORT0, 5, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	Gpio dir(Gpio::PORT0, 7, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	Gpio en(Gpio::PORT0, 10, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	DRV8825 m(step, dir, &en);

	step.SetPin();
	en.SetPin(); // deshabilitado
	m.init(true);
	CHECK(sim::Pin(0, 7));   // sentido positivo
	CHECK(!sim::Pin(0, 5));  // STEP en reposo
	CHECK(!sim::Pin(0, 10)); // nENABLE en bajo = driver habilitado
	CHECK(!m.estaMoviendose());

	m.init(false);
	CHECK(!sim::Pin(0, 7));

	// Sin pin de enable
	DRV8825 sin(step, dir);
	sin.init(true);
	CHECK(sim::Pin(0, 7));

	uint32_t f0 = sim::Flancos(0, 5);
	uint32_t s0 = sim::Subidas(0, 5);
	for (int i = 0; i < 6; i++)
		m.toggle();
	CHECK_EQ(sim::Flancos(0, 5) - f0, 6u);
	CHECK_EQ(sim::Subidas(0, 5) - s0, 3u);

	// Con el CTimer: un toggle por interrupción
	g_motor = &m;
	m.init(true);
	CTimer0_Init(30);
	CTimer0_Config(200, cbToggle);
	CTimer0_Start();
	f0 = sim::Flancos(0, 5);
	uint32_t at0 = sim::Atenciones(23);
	sim::AvanzarMs(5);
	CTimer0_Stop();
	CHECK(sim::Atenciones(23) - at0 >= 24u);
	CHECK_EQ(sim::Flancos(0, 5) - f0, sim::Atenciones(23) - at0);
}

TEST(drv_drv8825_atender_interrupcion_da_un_pulso_de_step_por_llamada)
{
	SPEC("DRV8825.h: atenderInterrupcion() 'a llamar dentro de la interrupción del CTimer'; el DRV8825 da un paso por flanco ascendente de STEP");
	Gpio step(Gpio::PORT0, 5, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	Gpio dir(Gpio::PORT0, 7, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::HIGH);
	DRV8825 m(step, dir);
	m.init(true);
	g_motor = &m;

	CTimer0_Init(30);
	CTimer0_Config(200, cbAtender);
	CTimer0_Start();
	uint32_t s0 = sim::Subidas(0, 5);
	uint32_t at0 = sim::Atenciones(23);
	sim::AvanzarMs(5);
	CTimer0_Stop();
	uint32_t irqs = sim::Atenciones(23) - at0;
	CHECK(irqs >= 24u);
	CHECK_EQ(sim::Subidas(0, 5) - s0, irqs); // un flanco ascendente por interrupción
}

// =============================================================================================
// Uart y ColaCircular
// =============================================================================================

TEST(drv_uart_tx_texto_largo_en_orden_y_a_9600)
{
	SPEC("Uart.h Transmit(const char*): llega completo y en orden a 9600 baud (10 bits por byte); mensajes encadenados");
	sim::LimpiarUartTx(0);
	std::string m1, m2;
	for (int i = 0; i < 100; i++)
		m1 += (char)('A' + i % 26);
	for (int i = 0; i < 60; i++)
		m2 += (char)('a' + i % 26);

	uartUsb.Transmit(m1.c_str());
	sim::AvanzarMs(80);
	size_t parcial = sim::UartTx(0).size();
	CHECK(parcial >= 70u && parcial <= 80u); // 80 ms / 1,04 ms por byte
	CHECK(m1.compare(0, parcial, sim::UartTx(0)) == 0);

	uartUsb.Transmit(m2.c_str()); // mientras todavía transmite (más de 128 bytes en total)
	sim::AvanzarMs(300);
	CHECK_EQ(sim::UartTx(0), m1 + m2);

	// Otra tanda después de que la cola quedó vacía
	sim::LimpiarUartTx(0);
	uartUsb.Transmit("HOLA\r\n");
	sim::AvanzarMs(20);
	CHECK_EQ(sim::UartTx(0), std::string("HOLA\r\n"));
}

TEST(drv_uart_tx_binario_y_argumentos_nulos)
{
	SPEC("Uart.h Transmit(void*, n): bytes tal cual (incluye 0x00 y 0xFF); nullptr / n = 0 no transmiten");
	sim::LimpiarUartTx(0);
	uint8_t datos[] = {0x00, 0xFF, 0x80, 0x0A, 0x7F, 0x00, 0x41};
	uartUsb.Transmit(datos, sizeof(datos));
	uartUsb.Transmit((void *)nullptr, 5);
	uartUsb.Transmit(datos, 0);
	uartUsb.Transmit((const char *)nullptr);
	uartUsb.Transmit("");
	sim::AvanzarMs(30);
	CHECK_EQ(sim::UartTx(0), std::string((char *)datos, sizeof(datos)));
}

TEST(drv_uart_rx_llega_a_la_cola_y_rxmensaje_arma_la_linea)
{
	SPEC("Uart.h RxMensaje: devuelve el buffer al recibir '\\n' o n bytes; la ISR encola lo que llega");
	char buf[32];
	memset(buf, 0, sizeof(buf));
	sim::UartRx(0, "hola\n");
	sim::AvanzarMs(10);

	void *r = nullptr;
	for (int i = 0; i < 10 && !r; i++)
		r = uartUsb.RxMensaje(buf, sizeof(buf));
	CHECK(r == (void *)buf);
	CHECK_EQ(std::string(buf), std::string("hola\n"));

	// Corte por tamaño: n = 4 antes del '\n'
	memset(buf, 0, sizeof(buf));
	sim::UartRx(0, "abcdefgh\n");
	sim::AvanzarMs(15);
	r = nullptr;
	for (int i = 0; i < 20 && !r; i++)
		r = uartUsb.RxMensaje(buf, 4);
	CHECK(r == (void *)buf);
	CHECK_EQ(std::string(buf, 4), std::string("abcd"));
	memset(buf, 0, sizeof(buf));
	r = nullptr;
	for (int i = 0; i < 20 && !r; i++)
		r = uartUsb.RxMensaje(buf, 4);
	CHECK(r == (void *)buf);
	CHECK_EQ(std::string(buf, 4), std::string("efgh"));
}

TEST(drv_uart_tx_llena_exactamente_la_cola_no_pierde_datos)
{
	SPEC("Uart.h / cola_circular.h: la cola de TX se crea de 128; encolar 128 bytes seguidos tiene que transmitir los 128");
	sim::LimpiarUartTx(0);
	std::string m;
	for (int i = 0; i < 128; i++)
		m += (char)('!' + i % 90);
	uartUsb.Transmit(m.c_str());
	sim::AvanzarMs(250);
	CHECK_EQ(sim::UartTx(0).size(), (size_t)128);
	CHECK_EQ(sim::UartTx(0), m);
}

// =============================================================================================
// Lcd
// =============================================================================================

TEST(drv_lcd_set_escribe_en_linea_y_posicion)
{
	SPEC("Lcd.h Set(texto, linea, pos): escribe en la línea (RENGLON0/1) desde la columna pos");
	LCD.Set("HOLA", RENGLON0, 0);
	LCD.Set("MUNDO", RENGLON1, 5);
	sim::AvanzarMs(600);
	CHECK_EQ(sim::Lcd(0), std::string("HOLA            "));
	CHECK_EQ(sim::Lcd(1), std::string("     MUNDO      "));

	LCD.Set("ZZ", RENGLON0, 2);               // pisa parte
	LCD.Set("1234567890123456", RENGLON1, 0); // línea completa
	sim::AvanzarMs(600);
	CHECK_EQ(sim::Lcd(0), std::string("HOZZ            "));
	CHECK_EQ(sim::Lcd(1), std::string("1234567890123456"));
}

TEST(drv_lcd_linea_invalida_no_escribe)
{
	SPEC("Lcd.h: LCD_LINES = 2; una línea fuera de rango no debe escribir en la posición del cursor");
	LCD.Set("HOLA", RENGLON0, 0);
	sim::AvanzarMs(600);
	LCD.Set("QQ", 2, 0);
	sim::AvanzarMs(300);
	CHECK_EQ(sim::Lcd(0), std::string("HOLA            "));
	CHECK_EQ(sim::Lcd(1), std::string("                "));
}

TEST(drv_lcd_desborde_del_buffer_no_corrompe_la_pantalla)
{
	SPEC("Lcd.h: LCD_BUFFER_SIZE = 340 (170 caracteres/comandos); al encolar más, la pantalla no debe mostrar basura ni quedar sin las últimas escrituras");
	// 20 pares de líneas de 16 caracteres, sin dejar pasar el tiempo: 20 * 2 * 34 = 1360 bytes
	char l0[17], l1[17];
	for (int i = 0; i < 20; i++)
	{
		snprintf(l0, sizeof(l0), "UNO-%02d----------", i);
		snprintf(l1, sizeof(l1), "DOS-%02d----------", i);
		LCD.Set(l0, RENGLON0, 0);
		LCD.Set(l1, RENGLON1, 0);
	}
	sim::AvanzarMs(5000);
	std::string a = sim::Lcd(0), b = sim::Lcd(1);
	sim::Log("L0=[%s] L1=[%s]", a.c_str(), b.c_str());
	// Cada línea tiene que ser uno de los textos escritos completo (no una mezcla)
	bool a_ok = a.compare(0, 4, "UNO-") == 0 && a.compare(6, 10, "----------") == 0;
	bool b_ok = b.compare(0, 4, "DOS-") == 0 && b.compare(6, 10, "----------") == 0;
	CHECK(a_ok);
	CHECK(b_ok);
	// y como todo se encoló en orden, lo último que se escribió tiene que ser lo que se ve
	CHECK_EQ(a, std::string("UNO-19----------"));
	CHECK_EQ(b, std::string("DOS-19----------"));
}
