/*
 * Pruebas del motor y los LEDs de cilindros: tabla de la secuencia de combustión, multiplexado,
 * avance de paso, motor PAP y falla E01.
 *
 * Convenciones usadas (de la especificación, "Mapa de pines"):
 *  - EN_C1..EN_C4 (P0.15, P0.14, P0.13, P0.9): selector del cilindro. Un cilindro está
 *    seleccionado cuando su EN_C está en alto (base del NPN con pull-down: activo alto).
 *  - LED_R/G/B (P1.2, P1.0, P1.1): activo alto. W = R+G+B.
 *  - Motor PAP: un pulso de STEP por interrupción del CTimer, con período 18750/rpm us (el
 *    firmware calcula así el período); eso da 200 pasos x 16 microsteps = 3200 pasos por vuelta
 *    (la especificación no fija pasos por vuelta). A 15 rpm: 800 pulsos por segundo.
 */
#include "test.h"
#include "placa.h"
#include "main.h"

#include <cstring>
#include <vector>

using namespace placa;

extern int CODIGOFALLA; // MaquinasDeEstado.cpp (no está en ningún header)

// Máscaras de color (bit 0 = R, bit 1 = G, bit 2 = B)
static const int R = 1;
static const int G = 2;
static const int B = 4;
static const int W = 7; // R + G + B

// Tabla de secuencia de conmutación de la especificación: [paso][cilindro 1..4]
static const int TABLA_SPEC[4][4] = {
    {R, G, W, B}, // paso 0 (EXPLOSION del cilindro 1)
    {G, B, R, W}, // paso 1 (ESCAPE)
    {B, W, G, R}, // paso 2 (ADMISION)
    {W, R, B, G}  // paso 3 (COMPRESION)
};

/* ------------------------------------------------------------------------------------------ */
/* Ayudas                                                                                     */
/* ------------------------------------------------------------------------------------------ */

// Cilindros seleccionados como máscara de bits (bit 0 = cilindro 1)
static int Seleccion(void)
{
	return (Pin(placa::EN_C1) ? 1 : 0) | (Pin(placa::EN_C2) ? 2 : 0) | (Pin(placa::EN_C3) ? 4 : 0) | (Pin(placa::EN_C4) ? 8 : 0);
}

static int Color(void)
{
	return (Pin(placa::LED_R) ? R : 0) | (Pin(placa::LED_G) ? G : 0) | (Pin(placa::LED_B) ? B : 0);
}

static int Cuenta(int mascara)
{
	int n = 0;
	for (; mascara; mascara >>= 1)
		n += mascara & 1;
	return n;
}

struct Muestra
{
	double ms;
	int sel;
	int color;
};

// Avanza "ms" de tiempo simulado ejecutando el programa principal cada 100 us y muestrea los pines
static std::vector<Muestra> Muestrear(double ms)
{
	std::vector<Muestra> v;
	double fin = sim::Us() + ms * 1000.0;
	while (sim::Us() < fin)
	{
		sim::AvanzarUs(100);
		placa::Pasada();
		v.push_back({sim::Ms(), Seleccion(), Color()});
	}
	return v;
}

// Color que se ve en el cilindro "cil" (0..3) mientras está seleccionado, entre desde y hasta.
// -1 si nunca estuvo seleccionado en la ventana, -2 si se vio más de un color.
static int ColorVisto(const std::vector<Muestra> &v, double desde, double hasta, int cil)
{
	int visto = -1;
	for (const Muestra &m : v)
	{
		if (m.ms < desde || m.ms > hasta || m.sel != (1 << cil))
			continue;
		if (visto == -1)
			visto = m.color;
		else if (visto != m.color)
			return -2;
	}
	return visto;
}

static const char *NombreColor(int c)
{
	switch (c)
	{
		case 0:
			return "apagado";
		case R:
			return "R";
		case G:
			return "G";
		case B:
			return "B";
		case W:
			return "W";
		case -1:
			return "nunca seleccionado";
		case -2:
			return "varios colores";
		default:
			return "otro";
	}
}

// Instancia la clase con los Gpio reales de la placa (en el firmware no está instanciada).
// Se aloja con new: los Timer se registran en una lista global y no pueden destruirse.
static LedCilindros *NuevoLed(void)
{
	static Gpio *anodos[4] = {&::EN_C1, &::EN_C2, &::EN_C3, &::EN_C4};
	static Gpio *catodos[3] = {&::LED_R, &::LED_G, &::LED_B};
	return new LedCilindros(anodos, catodos);
}

// Pone el auto en marcha como lo haría el tablero. Devuelve false si no arrancó.
// t0 = instante (ms) en que se envió la orden.
static bool PonerEnMarcha(double &t0)
{
	// HALLAZGO (fuera de esta suite): AnalogInput::InicializarADC() solo configura la secuencia con el
	// primer canal construido (acelerador, canal 1); el canal 3 del freno nunca se agrega a SEQ_CTRL y
	// el freno siempre lee 0, así que s_isReadyArranque nunca es verdadero. Para poder probar el motor
	// se agrega el canal 3 a mano, igual que lo haría el código que falta.
	ADC0->SEQ_CTRL[0] |= (1u << ADC_FRENO);
	sim::Hcsr04Distancia(100);
	sim::SetAnalogico(ADC_FRENO, 2000);
	sim::SetAnalogico(ADC_ACELERADOR, 0);
	placa::Correr(1500); // el HC-SR04 mide y el LCD (lento) informa el nivel antes de la orden
	t0 = sim::Ms();
	placa::EnviarDesdeQt("PWR,1");
	placa::Correr(40);
	return placa::TxQtContiene("PWR,1");
}

// Recorre el log desde "desde" y cuenta cuántas veces cambió un LED_x con algún EN_C en alto
static int CambiosDeColorConCilindroEncendido(size_t desde)
{
	const std::vector<std::string> &log = sim::LineasLog();
	bool en[4] = {false, false, false, false};
	int fantasmas = 0;
	for (size_t i = 0; i < log.size(); i++)
	{
		const std::string &l = log[i];
		size_t pos1 = l.find(" 0 -> 1");
		size_t pos0 = l.find(" 1 -> 0");
		if (pos1 == std::string::npos && pos0 == std::string::npos)
			continue;
		bool sube = (pos1 != std::string::npos);
		for (int c = 0; c < 4; c++)
		{
			char nombre[8];
			snprintf(nombre, sizeof(nombre), "EN_C%d ", c + 1);
			if (l.find(nombre) != std::string::npos)
				en[c] = sube;
		}
		bool esLed = l.find("LED_R ") != std::string::npos || l.find("LED_G ") != std::string::npos ||
		             l.find("LED_B ") != std::string::npos;
		if (esLed && i >= desde && (en[0] || en[1] || en[2] || en[3]))
			fantasmas++;
	}
	return fantasmas;
}

// Verifica un paso de la tabla en la clase: llama al barrido 4 veces y arma cilindro -> color
static void VerificarPasoDeTabla(int paso)
{
	LedCilindros *led = NuevoLed();
	for (int i = 0; i < paso; i++)
		led->avanzarSecuencia();

	int obtenido[4] = {-1, -1, -1, -1};
	for (int k = 0; k < 4; k++)
	{
		led->barridoMultiplexacion();
		int sel = Seleccion();
		CHECK_EQ(Cuenta(sel), 1); // exactamente un cilindro encendido
		for (int c = 0; c < 4; c++)
			if (sel == (1 << c))
				obtenido[c] = Color();
	}
	for (int c = 0; c < 4; c++)
	{
		sim::Log("paso %d cilindro %d: obtenido %s, spec %s", paso, c + 1, NombreColor(obtenido[c]),
		         NombreColor(TABLA_SPEC[paso][c]));
		CHECK_EQ(obtenido[c], TABLA_SPEC[paso][c]);
	}
}

/* ------------------------------------------------------------------------------------------ */
/* Tabla de pasos (clase LedCilindros con los pines reales)                                    */
/* ------------------------------------------------------------------------------------------ */

TEST(motor_tabla_paso0_explosion_cil1)
{
	SPEC("Tabla de secuencia de conmutación, paso 0: R G W B");
	VerificarPasoDeTabla(0);
}

TEST(motor_tabla_paso1_escape_cil1)
{
	SPEC("Tabla de secuencia de conmutación, paso 1: G B R W");
	VerificarPasoDeTabla(1);
}

TEST(motor_tabla_paso2_admision_cil1)
{
	SPEC("Tabla de secuencia de conmutación, paso 2: B W G R");
	VerificarPasoDeTabla(2);
}

TEST(motor_tabla_paso3_compresion_cil1)
{
	SPEC("Tabla de secuencia de conmutación, paso 3: W R B G");
	VerificarPasoDeTabla(3);
}

TEST(motor_tabla_se_repite_cada_4_pasos)
{
	SPEC("Secuencia de combustión: el ciclo de 4 pasos es cíclico (paso 4 = paso 0)");
	LedCilindros *led = NuevoLed();
	for (int i = 0; i < 4; i++)
		led->avanzarSecuencia();
	int colores[4] = {-1, -1, -1, -1};
	for (int k = 0; k < 4; k++)
	{
		led->barridoMultiplexacion();
		for (int c = 0; c < 4; c++)
			if (Seleccion() == (1 << c))
				colores[c] = Color();
	}
	for (int c = 0; c < 4; c++)
		CHECK_EQ(colores[c], TABLA_SPEC[0][c]);
}

/* ------------------------------------------------------------------------------------------ */
/* Multiplexado                                                                                */
/* ------------------------------------------------------------------------------------------ */

TEST(motor_mux_un_solo_cilindro_por_barrido)
{
	SPEC("Multiplexado: un solo cilindro encendido a la vez");
	LedCilindros *led = NuevoLed();
	for (int i = 0; i < 16; i++)
	{
		led->barridoMultiplexacion();
		CHECK_EQ(Cuenta(Seleccion()), 1);
	}
}

TEST(motor_mux_sin_fantasma_en_el_cambio_de_color)
{
	SPEC("Multiplexado: los colores cambian con el cilindro apagado (sin fantasma)");
	LedCilindros *led = NuevoLed();
	size_t desde = sim::LineasLog().size();
	for (int i = 0; i < 16; i++)
	{
		led->barridoMultiplexacion();
		if (i % 4 == 3)
			led->avanzarSecuencia();
	}
	int cambios = CambiosDeColorConCilindroEncendido(desde);
	sim::Log("cambios de LED con un cilindro encendido: %d", cambios);
	CHECK_EQ(cambios, 0);
}

TEST(motor_detener_apaga_cilindros_y_colores)
{
	SPEC("m_detenerMotor: se apagan los LEDs (clase LedCilindros::detener)");
	LedCilindros *led = NuevoLed();
	led->barridoMultiplexacion();
	led->barridoMultiplexacion();
	CHECK(Seleccion() != 0);
	led->detener();
	CHECK_EQ(Seleccion(), 0);
	CHECK_EQ(Color(), 0);
	std::vector<Muestra> v = Muestrear(300);
	for (const Muestra &m : v)
		CHECK(m.sel == 0 && m.color == 0);
}

TEST(motor_mux_nunca_dos_cilindros_con_el_auto_en_marcha)
{
	SPEC("Multiplexado: nunca dos EN_C activos simultáneamente (muestreo cada 100 us)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> v = Muestrear(300);
	int activas = 0, dobles = 0;
	for (const Muestra &m : v)
	{
		if (m.sel)
			activas++;
		if (Cuenta(m.sel) > 1)
			dobles++;
	}
	sim::Log("muestras con cilindro seleccionado: %d de %d; con dos o más: %d", activas, (int)v.size(), dobles);
	CHECK(activas > 0); // el multiplexado tiene que estar corriendo
	CHECK_EQ(dobles, 0);
}

TEST(motor_mux_4ms_por_cilindro)
{
	SPEC("Multiplexado: base de tiempo fija de 4 ms por cilindro");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> v = Muestrear(200);

	// Duración de cada tramo con el mismo cilindro seleccionado (sin contar el primero ni el último)
	std::vector<double> tramos;
	double ini = -1;
	int selAnt = -1;
	for (const Muestra &m : v)
	{
		if (m.sel != selAnt)
		{
			if (selAnt > 0 && ini >= 0)
				tramos.push_back(m.ms - ini);
			ini = m.ms;
			selAnt = m.sel;
		}
	}
	sim::Log("tramos medidos: %d", (int)tramos.size());
	CHECK(tramos.size() >= 20); // 200 ms / 4 ms = 50 tramos
	for (double d : tramos)
		CHECK(d >= 3.8 && d <= 4.2);
}

TEST(motor_mux_barrido_completo_16ms)
{
	SPEC("Multiplexado: el barrido de los 4 LEDs dura 16 ms (≈ 62,5 Hz)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> v = Muestrear(300);

	std::vector<double> subidas; // instantes en que se selecciona el cilindro 1
	int antes = 0;
	for (const Muestra &m : v)
	{
		int ahora = m.sel & 1;
		if (ahora && !antes)
			subidas.push_back(m.ms);
		antes = ahora;
	}
	sim::Log("subidas de EN_C1: %d", (int)subidas.size());
	CHECK(subidas.size() >= 10); // 300 ms / 16 ms = 18
	for (size_t i = 1; i < subidas.size(); i++)
	{
		double periodo = subidas[i] - subidas[i - 1];
		CHECK(periodo >= 15.8 && periodo <= 16.2);
	}
}

/* ------------------------------------------------------------------------------------------ */
/* Secuencia integrada con la FSM Motor                                                        */
/* ------------------------------------------------------------------------------------------ */

TEST(motor_leds_apagados_con_el_auto_apagado)
{
	SPEC("FSM Motor: en APAGADO los LEDs están apagados");
	std::vector<Muestra> v = Muestrear(1000);
	for (const Muestra &m : v)
		CHECK(m.sel == 0 && m.color == 0);
}

TEST(motor_arranque_empieza_en_paso2_admision)
{
	SPEC("FSM Motor: m_arrancarMotor carga en los LEDs el paso 2 (ADMISION): B W G R");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> v = Muestrear(100);
	for (int c = 0; c < 4; c++)
	{
		int visto = ColorVisto(v, t0, t0 + 2000, c);
		sim::Log("cilindro %d: visto %s, spec %s", c + 1, NombreColor(visto), NombreColor(TABLA_SPEC[2][c]));
		CHECK_EQ(visto, TABLA_SPEC[2][c]);
	}
}

TEST(motor_secuencia_avanza_adm_comp_expl_esc_adm)
{
	SPEC("FSM Motor: s_finPaso avanza ADMISION -> COMPRESION -> EXPLOSION -> ESCAPE -> ADMISION");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> v = Muestrear(9500);

	// Color del cilindro 1 en la mitad de cada paso (T_paso = 2 s en ralentí)
	// ADMISION = B, COMPRESION = W, EXPLOSION = R, ESCAPE = G, otra vez ADMISION = B
	const int esperado[5] = {B, W, R, G, B};
	for (int i = 0; i < 5; i++)
	{
		double centro = t0 + 2000.0 * i + 1000.0;
		int visto = ColorVisto(v, centro - 50, centro + 50, 0);
		sim::Log("t = %.0f ms: cilindro 1 = %s, spec %s", centro - t0, NombreColor(visto), NombreColor(esperado[i]));
		CHECK_EQ(visto, esperado[i]);
	}
}

TEST(motor_paso_dura_2s_en_ralenti_15rpm)
{
	SPEC("Control de color y velocidad: T_paso = 30000/rpm = 2 s a 15 rpm");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> v = Muestrear(2400);
	// Todavía en el paso 2 poco antes de los 2 s, y ya en el paso 3 poco después
	CHECK_EQ(ColorVisto(v, t0 + 1800, t0 + 1950, 0), B);
	CHECK_EQ(ColorVisto(v, t0 + 2100, t0 + 2250, 0), W);
}

TEST(motor_paso_dura_0_2s_a_150rpm)
{
	SPEC("Control de color y velocidad: T_paso = 0,2 s a 150 rpm (acelerador a fondo)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	sim::SetAnalogico(ADC_FRENO, 0); // con el freno pisado se ignora el acelerador
	sim::SetAnalogico(ADC_ACELERADOR, 4095);
	placa::Correr(15000); // tiempo de sobra para que termine la rampa (la spec no fija su duración)
	std::vector<Muestra> v = Muestrear(2000);

	// Tramos de color constante del cilindro 1
	std::vector<double> tramos;
	int colorAnt = -1;
	double ini = -1;
	for (const Muestra &m : v)
	{
		if (m.sel != 1)
			continue;
		if (m.color != colorAnt)
		{
			if (colorAnt != -1)
				tramos.push_back(m.ms - ini);
			colorAnt = m.color;
			ini = m.ms;
		}
	}
	sim::Log("pasos completos medidos: %d", (int)tramos.size());
	CHECK(tramos.size() >= 5); // 2 s / 0,2 s = 10
	for (size_t i = 1; i < tramos.size(); i++)
		CHECK(tramos[i] >= 190 && tramos[i] <= 210);
}

/* ------------------------------------------------------------------------------------------ */
/* Motor PAP                                                                                   */
/* ------------------------------------------------------------------------------------------ */

TEST(motor_pap_sin_pulsos_con_el_auto_apagado)
{
	SPEC("Motor PAP: con el auto apagado no hay pulsos en STEP_MOTOR");
	placa::Correr(100);
	// Se mide la diferencia: al inicializar el driver, STEP (activo bajo) sube una vez a su nivel de reposo
	uint32_t antes = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	placa::Correr(1000);
	CHECK_EQ(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) - antes, 0u);
}

TEST(motor_pap_ralenti_15rpm_al_arrancar)
{
	SPEC("Motor PAP: al arrancar queda en ralentí (15 rpm = 800 pulsos/s con 3200 pasos por vuelta)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	uint32_t antes = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	placa::Correr(1000);
	uint32_t pulsos = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) - antes;
	sim::Log("pulsos de STEP_MOTOR en 1 s: %u (esperados ~800)", pulsos);
	CHECK(pulsos >= 760 && pulsos <= 840);
}

TEST(motor_pap_se_detiene_al_apagar)
{
	SPEC("m_detenerMotor: al apagar el auto el motor PAP se detiene (sin pulsos)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	uint32_t girando = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	placa::Correr(500);
	CHECK(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) > girando); // estaba girando
	placa::EnviarDesdeQt("PWR,0");
	placa::Correr(100);
	uint32_t antes = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	placa::Correr(1000);
	CHECK_EQ(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) - antes, 0u);
}

TEST(motor_apagar_apaga_los_leds)
{
	SPEC("m_detenerMotor: al apagar el auto se apagan los LEDs de cilindros");
	double t0;
	CHECK(PonerEnMarcha(t0));
	std::vector<Muestra> marcha = Muestrear(100);
	int activas = 0;
	for (const Muestra &m : marcha)
		if (m.sel)
			activas++;
	CHECK(activas > 0); // estaban encendidos
	placa::EnviarDesdeQt("PWR,0");
	placa::Correr(100);
	std::vector<Muestra> v = Muestrear(500);
	for (const Muestra &m : v)
		CHECK(m.sel == 0 && m.color == 0);
}

/* ------------------------------------------------------------------------------------------ */
/* Falla E01                                                                                   */
/* ------------------------------------------------------------------------------------------ */

TEST(motor_falla_detiene_motor_y_leds_de_inmediato)
{
	SPEC("Falla de la secuencia: se detienen de inmediato el motor PAP y los LEDs");
	double t0;
	CHECK(PonerEnMarcha(t0));
	uint32_t girando = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	std::vector<Muestra> marcha = Muestrear(500);
	CHECK(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) > girando); // el motor estaba girando
	int activas = 0;
	for (const Muestra &m : marcha)
		if (m.sel)
			activas++;
	CHECK(activas > 0); // y los LEDs encendidos
	placa::Apretar(FALLA);
	placa::Correr(10);
	uint32_t antes = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	std::vector<Muestra> v = Muestrear(500);
	CHECK_EQ(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) - antes, 0u);
	for (const Muestra &m : v)
		CHECK(m.sel == 0 && m.color == 0);
}

TEST(motor_falla_carga_codigo_e01)
{
	SPEC("m_avisarFallaCombustion: CODIGOFALLA = E01 (1)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	placa::Apretar(FALLA);
	placa::Correr(50);
	CHECK_EQ(CODIGOFALLA, 1);
}

TEST(motor_falla_e01_se_informa_en_el_lcd)
{
	SPEC("m_displayError: el LCD muestra el código E01");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	placa::Apretar(FALLA);
	placa::Correr(200);
	std::string lcd = sim::Lcd(0) + "|" + sim::Lcd(1);
	sim::Log("LCD: %s", lcd.c_str());
	CHECK(lcd.find("E01") != std::string::npos);
}

TEST(motor_falla_e01_se_informa_al_tablero)
{
	SPEC("m_displayError: se envía el código E01 al tablero ($ERR,...)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	size_t antes = placa::TxQt().size();
	placa::Apretar(FALLA);
	placa::Correr(200);
	std::string tx = placa::TxQt().substr(antes);
	sim::Log("TX tras la falla: %s", tx.substr(0, 200).c_str());
	CHECK(tx.find("$ERR,1,") != std::string::npos || tx.find("$ERR,E01") != std::string::npos);
}

TEST(motor_falla_e01_no_informa_e02_al_tablero)
{
	SPEC("Códigos de falla: ante E01 el tablero recibe solo E01 (E02 es el error de medición)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	size_t antes = placa::TxQt().size();
	placa::Apretar(FALLA);
	placa::Correr(500);
	std::string tx = placa::TxQt().substr(antes);
	CHECK(tx.find("$ERR") != std::string::npos); // tiene que haber informado alguna falla (si no, el chequeo sería vacío)
	CHECK(tx.find("$ERR,2") == std::string::npos);
	CHECK(tx.find("$ERR,E02") == std::string::npos);
}

TEST(motor_falla_5s_y_luego_apagado)
{
	SPEC("FSM Auto: FALLA dura 5 s y luego pasa a APAGADO (LCD en reposo)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	placa::Apretar(FALLA);
	placa::Correr(4500);
	CHECK(sim::Lcd(0) != "AUTO: APAGADO   "); // sigue mostrando la falla
	placa::Correr(1000);
	CHECK_EQ(sim::Lcd(0), "AUTO: APAGADO   ");
}

TEST(motor_falla_se_borra_el_codigo_al_salir_de_falla)
{
	SPEC("m_borrarError: al salir de FALLA deja CODIGOFALLA = 0");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	placa::Apretar(FALLA);
	placa::Correr(5500);
	CHECK_EQ(CODIGOFALLA, 0);
}

TEST(motor_falla_se_puede_volver_a_arrancar_despues)
{
	SPEC("FSM Auto: tras FALLA -> APAGADO se puede encender de nuevo (CODIGOFALLA == 0)");
	double t0;
	CHECK(PonerEnMarcha(t0));
	placa::Correr(500);
	placa::Apretar(FALLA);
	placa::Correr(200);
	placa::Soltar(FALLA);
	placa::Correr(5500);
	uint32_t pulsos = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	placa::EnviarDesdeQt("PWR,1");
	placa::Correr(1500);
	CHECK(sim::Lcd(0).find("MARCHA:") == 0 && sim::Lcd(0).find("APAGADO") == std::string::npos); // arrancó
	CHECK(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) > pulsos);
}

TEST(motor_pulsador_con_auto_apagado_no_genera_e01)
{
	SPEC("Falla de la secuencia: con el auto apagado el pulsador no genera E01");
	placa::Correr(700);
	size_t antes = placa::TxQt().size();
	placa::Apretar(FALLA);
	placa::Correr(300);
	placa::Soltar(FALLA);
	placa::Correr(500);
	CHECK_EQ(CODIGOFALLA, 0);
	CHECK(placa::TxQt().substr(antes).find("$ERR") == std::string::npos);
	CHECK(sim::Lcd(0).find("E01") == std::string::npos);
	CHECK(sim::Lcd(1).find("E01") == std::string::npos);
}

TEST(motor_pulsacion_con_auto_apagado_no_queda_pendiente)
{
	SPEC("s_interrupcionSecuencia: una pulsación con el motor apagado no provoca falla en el próximo arranque");
	placa::Apretar(FALLA);
	placa::Correr(100);
	placa::Soltar(FALLA);
	placa::Correr(100);
	double t0;
	PonerEnMarcha(t0);
	placa::Correr(500);
	CHECK_EQ(CODIGOFALLA, 0);
	uint32_t antes = sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin);
	placa::Correr(500);
	CHECK(sim::Subidas(STEP_MOTOR.port, STEP_MOTOR.pin) > antes); // el motor sigue girando
}
