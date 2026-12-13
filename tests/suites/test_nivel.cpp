/*
 * Medición del nivel de combustible: HC-SR04 (hcsr04.*), filtrado y anomalías (medidorNivel.*)
 * y FSM MedidorCombustible (MaquinasDeEstado.cpp). Prefijo de los tests: nivel_
 *
 * Cada test verifica la especificación (documentacion/templateTPO_grupo1_R2001_2026.md), no el
 * comportamiento actual del firmware: si el firmware no la cumple, el test falla.
 */
#include "test.h"
#include "placa.h"
#include "main.h"

#include <cmath>
#include <cstdio>
#include <string>

using namespace placa;

extern int CODIGOFALLA;

namespace
{
// Constantes de la spec (calibración): D_LLENO 50 mm, D_VACIO 200 mm, 5,8 us por mm
const double US_POR_MM = 5.8;
const double US_LLENO = D_LLENO_MM * US_POR_MM;
const double US_VACIO = D_VACIO_MM * US_POR_MM;

// % exacto (sin redondear) que corresponde a una distancia
double PorcentajeExacto(double mm)
{
	return (US_VACIO - mm * US_POR_MM) * 100.0 / (US_VACIO - US_LLENO);
}

// Distancia que da un nivel de "pct" % (apuntando al medio del escalón de 1 %)
double MmParaPct(int pct)
{
	if (pct <= 0)
		return 205.0; // entre D_VACIO y D_VACIO + 2 cm
	double us = US_VACIO - (pct + 0.5) * (US_VACIO - US_LLENO) / 100.0;
	return us / US_POR_MM;
}

bool LcdContiene(int linea, const char *texto)
{
	return sim::Lcd(linea).find(texto) != std::string::npos;
}

// DEFECTO DEL FIRMWARE (Adc2025.cpp:81, AnalogInput::m_inicializar es static): solo el primer
// AnalogInput (acelerador, canal 1) agrega su canal a SEQ_CTRL; el canal 3 (freno) nunca se
// convierte, el freno queda siempre en 0 y s_isReadyArranque nunca se cumple. Para poder probar
// la medición con el auto en marcha, el test agrega a mano el canal 3 a la secuencia A.
void HabilitarCanalFreno(void)
{
	ADC0->SEQ_CTRL[0] |= (1u << ADC_FRENO);
}

// Período del lazo principal con el que se corre el firmware. El firmware cuenta pasadas de
// MaquinaDeEstados() (no milisegundos) para la telemetría, y a 100 us por pasada llena el buffer
// de la UART y mezcla las tramas (ver nivel_fsm_qt_comb_cada_200ms). Con 1 ms por pasada la
// telemetría sale cada 200 ms como dice la spec y las tramas llegan completas; los demás tests
// usan 1 ms para no depender de ese defecto.
double g_periodoLoopUs = 1000.0;

void Avanzar(double ms)
{
	Correr(ms, g_periodoLoopUs);
}

// Auto en FALLA (la FSM Auto lo apagó): el LCD muestra la falla. Hay que esperar ~700 ms a que el
// LCD (lento) termine de escribir.
bool EnFalla(void)
{
	return LcdContiene(0, "FALLA") || LcdContiene(0, "ERROR");
}


// Corre el firmware hasta que MEDIDA converja al valor pedido (la mediana necesita 3 lecturas
// nuevas para cambiar, 5 para reemplazar toda la ventana) y deja pasar el LCD.
void FijarNivel(int pct, double ms = 650)
{
	sim::Hcsr04Distancia(MmParaPct(pct));
	Avanzar(ms);
}

// Espera un disparo del TRIG y deja pasar 50 ms: queda en la mitad del ciclo de 100 ms, con el
// eco anterior ya terminado, y cada Avanzar(100) siguiente equivale a exactamente una lectura.
void SincronizarEnMitadDeCiclo(void)
{
	uint32_t d = sim::Hcsr04Disparos();
	while (sim::Hcsr04Disparos() == d)
		Avanzar(1);
	Avanzar(50);
}

// Igual que FijarNivel, pero espera a que el LCD (lento: ~100 ms por línea, con las
// actualizaciones del arranque todavía en cola) termine de escribir el estado.
void FijarNivelLcd(int pct)
{
	static bool primera = true;
	FijarNivel(pct);
	Avanzar(primera ? 1500 : 600);
	primera = false;
}

void LecturaMm(double mm)
{
	sim::Hcsr04Distancia(mm);
	Avanzar(100);
}

void LecturaPct(int pct)
{
	LecturaMm(MmParaPct(pct));
}

void LecturaSinEco(void)
{
	sim::Hcsr04SinEco();
	Avanzar(100);
}

// Pone el auto en marcha con el tanque en pct %: el freno pisado (ADC 3), el acelerador suelto
// (ADC 1), nivel válido medido y la orden de encendido del tablero. Termina en la mitad de un
// ciclo del sensor.
bool ArrancarAuto(int pct)
{
	HabilitarCanalFreno();
	sim::SetAnalogico(ADC_FRENO, 2000);
	sim::SetAnalogico(ADC_ACELERADOR, 0);
	FijarNivel(pct);
	if (MEDIDA != pct)
		return false;
	sim::LimpiarUartTx(UART_USB);
	EnviarDesdeQt("PWR,1");
	Avanzar(100);
	SincronizarEnMitadDeCiclo();
	return TxQtContiene("$PWR,1") && CODIGOFALLA == 0;
}

// Última trama $COMB completa que mandó la placa
bool UltimaComb(int &pct, int &estado)
{
	std::string t = TxQt();
	size_t p = t.rfind("$COMB,");
	while (p != std::string::npos)
	{
		size_t fin = t.find('\n', p);
		if (fin != std::string::npos)
			return sscanf(t.c_str() + p, "$COMB,%d,%d*", &pct, &estado) == 2;
		if (p == 0)
			break;
		p = t.rfind("$COMB,", p - 1);
	}
	return false;
}

// Estado de la FSM MedidorCombustible según lo que muestra la línea 1 del LCD
// (SIN_MEDIDA, SOBRELLENADO, CARGADO, RESERVA, VACIO). El texto exacto no está en la spec.
enum Nivel
{
	N_DESCONOCIDO,
	N_SIN_MEDIDA,
	N_SOBRELLENADO,
	N_CARGADO,
	N_RESERVA,
	N_VACIO
};

Nivel NivelLcd(void)
{
	if (!LcdContiene(1, "COMB:"))
		return N_DESCONOCIDO;
	if (LcdContiene(1, "MIDIENDO") || LcdContiene(1, "---"))
		return N_SIN_MEDIDA;
	if (LcdContiene(1, "SOBRELL"))
		return N_SOBRELLENADO;
	if (LcdContiene(1, "RESERVA"))
		return N_RESERVA;
	if (LcdContiene(1, "VACIO"))
		return N_VACIO;
	if (LcdContiene(1, "OK"))
		return N_CARGADO;
	return N_DESCONOCIDO;
}

const char *NombreNivel(Nivel n)
{
	const char *nombres[] = {"?", "SIN_MEDIDA", "SOBRELLENADO", "CARGADO", "RESERVA", "VACIO"};
	return nombres[n];
}

// CHECK_EQ de niveles con nombre legible
#define CHECK_NIVEL(esperado)                                                                                                                                                                        \
	do                                                                                                                                                                                               \
	{                                                                                                                                                                                                \
		Nivel _n = NivelLcd();                                                                                                                                                                       \
		if (_n != (esperado))                                                                                                                                                                        \
			FallaTest(__FILE__, __LINE__, std::string("LCD[1] = \"") + sim::Lcd(1) + "\" (" + NombreNivel(_n) + "), se esperaba " + NombreNivel(esperado) + ", MEDIDA = " + std::to_string(MEDIDA)); \
	} while (0)
} // namespace

/* ================================================================================================
 * HC-SR04 (hcsr04.cpp)
 * ============================================================================================== */

TEST(nivel_hcsr04_trig_cada_100ms)
{
	SPEC("Medición del nivel con el HC-SR04: Período (una medición cada 100 ms)");
	double subidas[8];
	int n = 0;
	bool anterior = sim::Pin(TRIG.port, TRIG.pin);
	while (n < 8 && sim::Us() < 1000000.0)
	{
		sim::AvanzarUs(20);
		bool ahora = sim::Pin(TRIG.port, TRIG.pin);
		if (ahora && !anterior)
			subidas[n++] = sim::Us();
		anterior = ahora;
	}
	CHECK(n >= 8);
	for (int i = 1; i < n; i++)
	{
		double periodoMs = (subidas[i] - subidas[i - 1]) / 1000.0;
		CHECK(std::fabs(periodoMs - 100.0) < 0.1);
	}
}

TEST(nivel_hcsr04_trig_ancho_minimo_10us)
{
	SPEC("Medición del nivel con el HC-SR04: Disparo y eco (pulso de TRIG, la hoja de datos pide >= 10 us)");
	double subida = -1, bajada = -1;
	bool anterior = sim::Pin(TRIG.port, TRIG.pin);
	while (bajada < 0 && sim::Us() < 300000.0)
	{
		sim::AvanzarUs(5);
		bool ahora = sim::Pin(TRIG.port, TRIG.pin);
		if (ahora && !anterior)
			subida = sim::Us();
		if (!ahora && anterior && subida >= 0)
			bajada = sim::Us();
		anterior = ahora;
	}
	CHECK(subida >= 0 && bajada >= 0);
	double anchoUs = bajada - subida;
	sim::Log("ancho del pulso de TRIG: %.0f us", anchoUs);
	CHECK(anchoUs >= 10.0);
	CHECK(anchoUs <= 2000.0); // la spec habla de un tick de 1 ms
}

TEST(nivel_hcsr04_ancho_echo_con_resolucion_de_us)
{
	SPEC("Medición del nivel con el HC-SR04: ancho del ECHO con resolución de microsegundos, MEDIDA = (D_VACIO - d) / (D_VACIO - D_LLENO) * 100");
	// Distancias separadas por apenas 1 cm (58 us): con resolución de ms no se distinguirían
	const double mm[] = {60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160, 170, 180, 190};
	for (double d : mm)
	{
		sim::Hcsr04Distancia(d);
		Avanzar(650);
		double exacto = PorcentajeExacto(d);
		sim::Log("d = %.0f mm -> exacto %.2f %%, MEDIDA = %d", d, exacto, MEDIDA);
		CHECK(std::fabs(MEDIDA - exacto) < 1.15);
	}
}

TEST(nivel_hcsr04_retardo_del_eco_no_afecta_la_medida)
{
	SPEC("Medición del nivel con el HC-SR04: el ancho (no el instante) del ECHO da la distancia; ECHO sube antes de 5 ms");
	sim::Hcsr04Distancia(100);
	sim::Hcsr04RetardoUs(450);
	Avanzar(650);
	int base = MEDIDA;
	CHECK(base >= 66 && base <= 67);

	// ECHO sube a los 3,5 ms de la bajada de TRIG (4,5 ms después de que subió): dentro del plazo
	ReiniciarMedidorNivel();
	sim::Hcsr04RetardoUs(3500);
	Avanzar(650);
	CHECK_EQ(MEDIDA, base);
}

TEST(nivel_hcsr04_timeout_echo_no_sube_en_5ms)
{
	SPEC("Medición del nivel con el HC-SR04: Sin eco (ECHO no sube dentro de los 5 ms posteriores al disparo)");
	sim::Hcsr04Distancia(100);
	sim::Hcsr04RetardoUs(6000); // ECHO sube 7 ms después de que subió TRIG
	Avanzar(1500);
	CHECK_EQ(MEDIDA, -1); // todas las lecturas son inválidas: nunca se completa la ventana
}

TEST(nivel_hcsr04_eco_de_38ms_es_invalido)
{
	SPEC("Medición del nivel con el HC-SR04: Sin eco (el sensor extiende ECHO a ~38 ms; más de 30 ms es inválido)");
	sim::Hcsr04SinEco();
	Avanzar(1500);
	CHECK_EQ(MEDIDA, -1);
}

TEST(nivel_hcsr04_sensor_muerto_no_da_medida)
{
	SPEC("Medición del nivel con el HC-SR04: Sin eco (ECHO nunca sube)");
	sim::Hcsr04Muerto();
	Avanzar(1500);
	CHECK_EQ(MEDIDA, -1);
	CHECK(sim::Hcsr04Disparos() >= 14u); // el firmware sigue disparando cada 100 ms
}

/* ================================================================================================
 * medidorNivel.cpp: validación, fórmula y filtro
 * ============================================================================================== */

TEST(nivel_medidor_espera_5_lecturas_validas)
{
	SPEC("Medición del nivel con el HC-SR04: Filtrado (se esperan las 5 lecturas válidas iniciales; MEDIDA = -1 unos 500 ms)");
	sim::Hcsr04Distancia(100);
	Avanzar(420); // lecturas a ~101, 201, 301 y 401 ms: solo 4
	CHECK_EQ(MEDIDA, -1);
	Avanzar(120); // la quinta llega a ~501 ms
	CHECK(MEDIDA >= 66 && MEDIDA <= 67);
}

TEST(nivel_medidor_mas_cerca_que_lleno_es_sobrellenado)
{
	SPEC("Medición del nivel con el HC-SR04: Calibración (por encima de la marca de lleno da más de 100)");
	sim::Hcsr04Distancia(30); // 30 mm: 113 %
	Avanzar(650);
	CHECK(MEDIDA > 100);
	CHECK(std::fabs(MEDIDA - PorcentajeExacto(30)) < 1.15);
}

TEST(nivel_medidor_zona_vacio_mas_2cm_es_cero)
{
	SPEC("Medición del nivel con el HC-SR04: Fuera de rango (entre D_VACIO y D_VACIO + 2 cm: MEDIDA = 0)");
	const double mm[] = {203, 210, 217};
	for (double d : mm)
	{
		sim::Hcsr04Distancia(d);
		Avanzar(650);
		sim::Log("d = %.0f mm -> MEDIDA = %d", d, MEDIDA);
		CHECK_EQ(MEDIDA, 0); // "-1" significaría que se tomó como inválida
	}
}

TEST(nivel_medidor_fuera_de_rango_es_invalida)
{
	SPEC("Medición del nivel con el HC-SR04: Fuera de rango (menos de 2 cm o más de D_VACIO + 2 cm: inválida)");
	sim::Hcsr04Distancia(12); // zona ciega
	Avanzar(1000);
	CHECK_EQ(MEDIDA, -1);
	sim::Hcsr04Distancia(235); // 15 mm después del límite de 220 mm
	Avanzar(1000);
	CHECK_EQ(MEDIDA, -1); // y ninguna de las dos entró a la ventana
}

TEST(nivel_medidor_mediana_descarta_un_eco_falso_aislado)
{
	SPEC("Medición del nivel con el HC-SR04: Filtrado (la mediana descarta un eco falso aislado)");
	FijarNivel(50);
	CHECK_EQ(MEDIDA, 50);
	SincronizarEnMitadDeCiclo();
	LecturaPct(90); // un solo eco falso
	CHECK_EQ(MEDIDA, 50);
	LecturaPct(50);
	CHECK_EQ(MEDIDA, 50);
	LecturaPct(5); // otro falso, hacia abajo
	CHECK_EQ(MEDIDA, 50);
	LecturaPct(50);
	LecturaPct(50);
	LecturaPct(50);
	CHECK_EQ(MEDIDA, 50);
}

TEST(nivel_medidor_lecturas_invalidas_no_entran_a_la_ventana)
{
	SPEC("Medición del nivel con el HC-SR04: Filtrado (una lectura inválida no entra a la ventana ni modifica MEDIDA)");
	FijarNivel(66);
	CHECK_EQ(MEDIDA, 66);
	SincronizarEnMitadDeCiclo();
	for (int i = 0; i < 4; i++)
	{
		LecturaSinEco();
		CHECK_EQ(MEDIDA, 66);
	}
	// Si las inválidas hubieran entrado a la ventana, ahora la mediana se movería con una sola lectura
	LecturaPct(30);
	LecturaPct(30);
	CHECK_EQ(MEDIDA, 66);
	LecturaPct(30);
	CHECK_EQ(MEDIDA, 30);
}

/* ================================================================================================
 * s_nivelAnomalo / E02
 * ============================================================================================== */

TEST(nivel_e02_cinco_lecturas_invalidas_con_auto_en_marcha)
{
	SPEC("FSM MedidorCombustible: s_nivelAnomalo (5 lecturas inválidas seguidas con el auto en marcha) -> ERROR_MEDICION, E02");
	CHECK(ArrancarAuto(60));
	for (int i = 0; i < 4; i++)
		LecturaSinEco();
	CHECK_EQ(CODIGOFALLA, 0); // con 4 todavía no
	CHECK(!TxQtContiene("$PWR,0"));
	LecturaSinEco();
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
	Avanzar(700); // el LCD tarda ~100 ms por línea
	CHECK(LcdContiene(0, "E02"));
	CHECK(EnFalla()); // Auto apaga el auto y entra en FALLA
}

TEST(nivel_e02_cinco_subidas_de_mas_de_3_puntos)
{
	SPEC("FSM MedidorCombustible: s_nivelAnomalo (5 lecturas que superan en más de 3 puntos el mínimo de MEDIDA) -> E02");
	CHECK(ArrancarAuto(50));
	for (int i = 0; i < 4; i++)
		LecturaPct(60); // 10 puntos sobre el mínimo
	CHECK_EQ(CODIGOFALLA, 0);
	LecturaPct(60);
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
	Avanzar(700); // el LCD tarda ~100 ms por línea
	CHECK(LcdContiene(0, "E02"));
	CHECK(EnFalla());
}

TEST(nivel_e02_subida_de_hasta_3_puntos_no_cuenta)
{
	SPEC("FSM MedidorCombustible: s_nivelAnomalo (solo cuentan lecturas que superan en MÁS de 3 puntos el mínimo)");
	CHECK(ArrancarAuto(50));
	for (int i = 0; i < 12; i++)
		LecturaPct(53); // exactamente 3 puntos sobre el mínimo: ruido, no anomalía
	CHECK_EQ(CODIGOFALLA, 0);
	CHECK(!TxQtContiene("$PWR,0"));
	for (int i = 0; i < 6; i++)
		LecturaPct(54); // 4 puntos sobre el mínimo: sí
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
}

TEST(nivel_e02_una_lectura_normal_reinicia_la_cuenta)
{
	SPEC("FSM MedidorCombustible: s_nivelAnomalo (una lectura normal reinicia la cuenta)");
	CHECK(ArrancarAuto(50));
	for (int ciclo = 0; ciclo < 3; ciclo++)
	{
		for (int i = 0; i < 4; i++)
			LecturaSinEco();
		LecturaPct(50); // normal: la cuenta vuelve a 0
	}
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 0);
	CHECK(!TxQtContiene("$PWR,0"));
}

TEST(nivel_e02_la_racha_combina_invalidas_y_subidas)
{
	SPEC("Medición del nivel con el HC-SR04: Anomalías (la racha de 5 puede combinar lecturas inválidas y en subida)");
	CHECK(ArrancarAuto(50));
	LecturaSinEco();
	LecturaPct(70);
	LecturaSinEco();
	LecturaPct(70);
	CHECK_EQ(CODIGOFALLA, 0);
	LecturaSinEco();
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
}

TEST(nivel_e02_con_el_auto_apagado_no_hay_error)
{
	SPEC("FSM MedidorCombustible: con el auto apagado no puede entrar en ERROR_MEDICION (s_nivelAnomalo && s_autoEnMarcha)");
	FijarNivel(60);
	CHECK_EQ(MEDIDA, 60);
	SincronizarEnMitadDeCiclo();
	for (int i = 0; i < 12; i++)
		LecturaSinEco();
	Avanzar(100);
	CHECK_EQ(CODIGOFALLA, 0);
	CHECK(!LcdContiene(0, "E02"));
	CHECK(!TxQtContiene("$PWR,"));
	CHECK_EQ(MEDIDA, 60); // las inválidas no tocan MEDIDA
}

TEST(nivel_e02_la_cuenta_se_reinicia_al_arrancar_el_auto)
{
	SPEC("FSM MedidorCombustible: s_nivelAnomalo (la cuenta y el mínimo se reinician al arrancar el auto)");
	HabilitarCanalFreno();
	sim::SetAnalogico(ADC_FRENO, 2000);
	FijarNivel(60);
	CHECK_EQ(MEDIDA, 60);
	SincronizarEnMitadDeCiclo();
	for (int i = 0; i < 8; i++)
		LecturaSinEco(); // auto apagado: no cuentan
	EnviarDesdeQt("PWR,1");
	Avanzar(100); // en esta ventana ya cuenta la primera lectura inválida con el auto en marcha
	CHECK(TxQtContiene("$PWR,1"));
	for (int i = 0; i < 3; i++)
		LecturaSinEco();
	CHECK_EQ(CODIGOFALLA, 0); // la cuenta arrancó de cero con el auto: van 4, no 13
	LecturaSinEco();
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
}

TEST(nivel_e02_falla_5s_muestra_el_codigo_y_lo_borra)
{
	SPEC("FSM Auto / especificaciones del tanque: el auto se apaga y permanece 5 s en FALLA mostrando E02; al salir CODIGOFALLA = 0");
	CHECK(ArrancarAuto(60));
	for (int i = 0; i < 5; i++)
		LecturaSinEco();
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
	double t0 = sim::Ms();
	Avanzar(4400);
	CHECK(LcdContiene(0, "E02")); // 4,4 s después: sigue mostrando la falla
	Avanzar(1500 - (sim::Ms() - t0 - 4400) + 0.0);
	CHECK(!LcdContiene(0, "E02")); // a los ~5,9 s ya salió de FALLA
	CHECK(LcdContiene(0, "APAGADO"));
	CHECK_EQ(CODIGOFALLA, 0); // m_borrarError() deja CODIGOFALLA = 0
}

TEST(nivel_e02_se_informa_a_qt_como_e02_y_no_como_e01)
{
	SPEC("FSM Auto: m_displayError() muestra CODIGOFALLA en el LCD y lo envía al tablero (E02 = error de medición)");
	CHECK(ArrancarAuto(60));
	for (int i = 0; i < 5; i++)
		LecturaSinEco();
	Avanzar(300);
	CHECK_EQ(CODIGOFALLA, 2);
	std::string tx = TxQt();
	CHECK(tx.find("$ERR,2") != std::string::npos || tx.find("$ERR,E02") != std::string::npos);
	// Ante E02 el tablero no debe recibir además la falla E01 (combustión)
	CHECK(tx.find("$ERR,1") == std::string::npos && tx.find("$ERR,E01") == std::string::npos);
}

TEST(nivel_e02_al_salir_de_error_medida_vuelve_a_menos_1)
{
	SPEC("FSM MedidorCombustible: ERROR_MEDICION con !s_autoEnMarcha -> m_reiniciarMedicion() (MEDIDA = -1) -> SIN_MEDIDA");
	CHECK(ArrancarAuto(60));
	for (int i = 0; i < 5; i++)
		LecturaSinEco();
	Avanzar(50);
	CHECK_EQ(CODIGOFALLA, 2);
	CHECK_EQ(MEDIDA, -1); // se descartó el valor anterior (60)
	// El sensor vuelve a andar, pero ahora el tanque está en otro nivel: se mide de cero
	sim::Hcsr04Distancia(MmParaPct(30));
	Avanzar(300);
	CHECK(MEDIDA == -1 || MEDIDA == 30); // nunca 60 ni una mediana parcial mezclada
	Avanzar(500);
	CHECK_EQ(MEDIDA, 30);
}

/* ================================================================================================
 * FSM MedidorCombustible: transiciones, LCD y tablero (auto apagado)
 * ============================================================================================== */

TEST(nivel_fsm_arranca_en_sin_medida_midiendo)
{
	SPEC("FSM MedidorCombustible: (Inicio) -> SIN_MEDIDA mientras MEDIDA == -1");
	sim::Hcsr04Muerto();
	Avanzar(1500);
	CHECK_EQ(MEDIDA, -1);
	CHECK_NIVEL(N_SIN_MEDIDA);
	int pct, estado;
	CHECK(UltimaComb(pct, estado));
	CHECK_EQ(estado, 0); // 0 = SIN_MEDIDA
}

TEST(nivel_fsm_sin_medida_a_sobrellenado)
{
	SPEC("FSM MedidorCombustible: SIN_MEDIDA, MEDIDA > 100 -> SOBRELLENADO");
	FijarNivelLcd(105);
	CHECK(MEDIDA > 100);
	CHECK_NIVEL(N_SOBRELLENADO);
}

TEST(nivel_fsm_sin_medida_a_cargado_en_el_limite_de_20)
{
	SPEC("FSM MedidorCombustible: SIN_MEDIDA, 20 <= MEDIDA <= 100 -> CARGADO");
	FijarNivelLcd(20);
	CHECK_EQ(MEDIDA, 20);
	CHECK_NIVEL(N_CARGADO);
}

TEST(nivel_fsm_sin_medida_a_reserva_en_19)
{
	SPEC("FSM MedidorCombustible: SIN_MEDIDA, 0 < MEDIDA < 20 -> RESERVA");
	FijarNivelLcd(19);
	CHECK_EQ(MEDIDA, 19);
	CHECK_NIVEL(N_RESERVA);
}

TEST(nivel_fsm_sin_medida_a_vacio_con_cero)
{
	SPEC("FSM MedidorCombustible: SIN_MEDIDA, MEDIDA == 0 -> VACIO (el tanque vacío no deja la máquina en SIN_MEDIDA)");
	FijarNivelLcd(0);
	CHECK_EQ(MEDIDA, 0);
	CHECK_NIVEL(N_VACIO);
}

TEST(nivel_fsm_histeresis_sobrellenado_cargado)
{
	SPEC("FSM MedidorCombustible: SOBRELLENADO -> CARGADO en MEDIDA <= 95; CARGADO -> SOBRELLENADO en MEDIDA > 100");
	FijarNivelLcd(110);
	CHECK_NIVEL(N_SOBRELLENADO);
	FijarNivelLcd(100);
	CHECK_EQ(MEDIDA, 100);
	CHECK_NIVEL(N_SOBRELLENADO); // 100 está dentro de la histéresis (96..100): sigue sobrellenado
	FijarNivelLcd(96);
	CHECK_NIVEL(N_SOBRELLENADO);
	FijarNivelLcd(95);
	CHECK_EQ(MEDIDA, 95);
	CHECK_NIVEL(N_CARGADO);
	FijarNivelLcd(100);
	CHECK_NIVEL(N_CARGADO); // CARGADO solo pasa a SOBRELLENADO con MEDIDA > 100
	FijarNivelLcd(101);
	CHECK(MEDIDA > 100);
	CHECK_NIVEL(N_SOBRELLENADO);
}

TEST(nivel_fsm_histeresis_cargado_reserva)
{
	SPEC("FSM MedidorCombustible: CARGADO -> RESERVA en MEDIDA < 20; RESERVA -> CARGADO en MEDIDA >= 25");
	FijarNivelLcd(50);
	CHECK_NIVEL(N_CARGADO);
	FijarNivelLcd(20);
	CHECK_NIVEL(N_CARGADO);
	FijarNivelLcd(19);
	CHECK_NIVEL(N_RESERVA);
	FijarNivelLcd(24);
	CHECK_EQ(MEDIDA, 24);
	CHECK_NIVEL(N_RESERVA); // entre 20 y 24 sigue en RESERVA (histéresis)
	FijarNivelLcd(25);
	CHECK_EQ(MEDIDA, 25);
	CHECK_NIVEL(N_CARGADO);
}

TEST(nivel_fsm_histeresis_reserva_vacio)
{
	SPEC("FSM MedidorCombustible: RESERVA -> VACIO en MEDIDA <= 0; VACIO -> RESERVA en MEDIDA >= 5");
	FijarNivelLcd(10);
	CHECK_NIVEL(N_RESERVA);
	FijarNivelLcd(1);
	CHECK_EQ(MEDIDA, 1);
	CHECK_NIVEL(N_RESERVA);
	FijarNivelLcd(0);
	CHECK_EQ(MEDIDA, 0);
	CHECK_NIVEL(N_VACIO);
	FijarNivelLcd(4);
	CHECK_EQ(MEDIDA, 4);
	CHECK_NIVEL(N_VACIO); // 1..4 sigue vacío (histéresis)
	FijarNivelLcd(5);
	CHECK_EQ(MEDIDA, 5);
	CHECK_NIVEL(N_RESERVA);
}

TEST(nivel_fsm_recarga_desde_vacio_pasa_por_reserva_y_llega_a_cargado)
{
	SPEC("FSM MedidorCombustible: una recarga desde VACIO pasa por RESERVA antes de llegar a CARGADO");
	FijarNivelLcd(0);
	CHECK_NIVEL(N_VACIO);
	FijarNivelLcd(80);
	CHECK_EQ(MEDIDA, 80);
	CHECK_NIVEL(N_CARGADO); // atravesó RESERVA y quedó en CARGADO
}

TEST(nivel_fsm_vacio_apaga_el_auto_sin_falla)
{
	SPEC("Tanque de combustible: Vacío causa el apagado normal del sistema (sin falla)");
	CHECK(ArrancarAuto(60));
	for (int i = 0; i < 12; i++)
		LecturaPct(0);
	Avanzar(50);
	CHECK_EQ(MEDIDA, 0);
	CHECK(TxQtContiene("$PWR,0"));
	CHECK_EQ(CODIGOFALLA, 0);
	CHECK(!LcdContiene(0, "E02"));
}

TEST(nivel_fsm_qt_comb_informa_porcentaje_y_estado)
{
	SPEC("Protocolo UART: $COMB,<porcentaje>,<estado_fsm> con 0 = SIN_MEDIDA, 1 = SOBRELLENADO, 2 = CARGADO, 3 = RESERVA, 4 = VACIO, 5 = ERROR_MEDICION");
	int pct = -1, estado = -1;
	const struct
	{
		int nivel;
		int esperado;
		const char *nombre;
	} casos[] = {{105, 1, "SOBRELLENADO"}, {50, 2, "CARGADO"}, {10, 3, "RESERVA"}, {0, 4, "VACIO"}};
	for (const auto &c : casos)
	{
		FijarNivelLcd(c.nivel);
		sim::LimpiarUartTx(UART_USB);
		Avanzar(450);
		CHECK(UltimaComb(pct, estado));
		sim::Log("%s: $COMB,%d,%d", c.nombre, pct, estado);
		if (c.nivel <= 100)
			CHECK_EQ(pct, c.nivel);
		CHECK_EQ(estado, c.esperado);
	}
}

TEST(nivel_fsm_qt_comb_cada_200ms)
{
	SPEC("Protocolo UART: los valores continuos ($COMB) se envían en forma periódica cada 200 ms");
	g_periodoLoopUs = 100.0; // lazo principal rápido, como en la placa (no hay nada que lo frene)
	FijarNivelLcd(50);
	sim::LimpiarUartTx(UART_USB);
	Avanzar(2000);
	std::string tx = TxQt();
	int cuenta = 0;
	for (size_t p = tx.find("$COMB,"); p != std::string::npos; p = tx.find("$COMB,", p + 1))
		cuenta++;
	sim::Log("tramas $COMB en 2 s: %d (se esperan 10)", cuenta);
	CHECK(cuenta >= 9 && cuenta <= 11);
}
