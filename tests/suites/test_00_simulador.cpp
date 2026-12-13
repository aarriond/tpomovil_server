/*
 * Pruebas de humo del simulador: confirman que el modelo del hardware se comporta como el
 * UM11029 antes de usarlo para probar el firmware.
 */
#include "test.h"
#include "placa.h"
#include "main.h"

using namespace placa;

TEST(sim_systick_1ms)
{
	uint32_t antes = sim::Atenciones(-1);
	sim::AvanzarMs(10);
	CHECK_EQ(sim::Atenciones(-1) - antes, 10u);
	CHECK_EQ((uint32_t)SysTick->RELOAD, 29999u);
}

TEST(sim_trigger_cada_100ms)
{
	sim::AvanzarMs(1005); // el disparo se cuenta cuando TRIG baja (1 ms después de subir)
	CHECK_EQ(sim::Subidas(TRIG.port, TRIG.pin), 10u);
	CHECK_EQ(sim::Hcsr04Disparos(), 10u);
}

TEST(sim_lcd_inicializa)
{
	placa::Correr(500);
	CHECK(sim::LcdComandos() >= 5u);
}

TEST(sim_pint_flanco_descendente_falla)
{
	uint32_t antes = sim::Atenciones(24); // PININT0
	placa::Apretar(FALLA);
	sim::AvanzarMs(1);
	CHECK_EQ(sim::Atenciones(24) - antes, 1u);
	CHECK(HayFallaSecuencia());
	CHECK(!HayFallaSecuencia()); // se consume
	placa::Soltar(FALLA);
	sim::AvanzarMs(1);
	CHECK_EQ(sim::Atenciones(24) - antes, 1u); // la subida no interrumpe
}

TEST(sim_adc_convierte)
{
	sim::SetAnalogico(ADC_ACELERADOR, 2000);
	sim::AvanzarMs(10);
	CHECK(sim::Conversiones(ADC_ACELERADOR) > 10u);
	CHECK(sim::Atenciones(16) > 10u);
}

TEST(sim_uart_transmite_tramas)
{
	placa::Correr(1000);
	CHECK(placa::TxQt().find('$') != std::string::npos);
	sim::Log("TX: %s", placa::TxQt().substr(0, 200).c_str());
}

TEST(sim_ctimer_interrumpe)
{
	CTimer0_Init(30);
	CTimer0_Config(500, nullptr);
	CTimer0_Start();
	uint32_t antes = sim::Atenciones(23);
	sim::AvanzarMs(10);
	uint32_t n = sim::Atenciones(23) - antes;
	CHECK(n >= 19u && n <= 20u); // período de 501 us (MR0 + 1 cuentas de 1 us)
}
