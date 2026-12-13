/*
 * Pruebas de la FSM Auto, la FSM TransmisionCaja, la comunicación con el tablero Qt y los pedales.
 * Se verifica contra documentacion/templateTPO_grupo1_R2001_2026.md (secciones "FSM Auto",
 * "FSM TransmisionCaja", "Recepción y transmisión de tramas del tablero (UART)" y la tabla
 * "Mapeo ADC vs. Velocidad PAP").
 *
 * Observación del firmware: solo por sus salidas (tramas $..*XX por la UART, LCD y pines).
 *
 * PARCHE DEL CANAL DEL FRENO: AnalogInput solo configura en la secuencia el canal del primer
 * objeto (el acelerador, canal 1), así que el freno (canal 3) nunca se convierte y s_freno es
 * siempre falso. Para que el resto de los tests no queden tapados por ese defecto, los tests que
 * necesitan el auto en marcha usan HabilitarCanalFreno(), que agrega el canal 3 a SEQ_CTRL[0]
 * (lo que haría la corrección del firmware). Solo los tests auto_arranque_ok y
 * pedal_freno_se_convierte_en_adc3 corren SIN el parche y ejercitan el defecto.
 */
#include "test.h"
#include "placa.h"
#include "main.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace placa;

namespace
{
const uint16_t FRENO_PISADO = 2000;
const uint16_t ACEL_FONDO = 4095;

// Precondición: si no se cumple el test falla y termina (lo que sigue no tendría sentido)
#define EXIGIR(cond)                                                                             \
	do                                                                                           \
	{                                                                                            \
		if (!(cond))                                                                             \
		{                                                                                        \
			FallaTest(__FILE__, __LINE__, "no se pudo llegar a la situación de prueba: " #cond); \
			return;                                                                              \
		}                                                                                        \
	} while (0)

// Corre el lazo principal con una pasada por ms: así los 200 pasos de ActualizarTelemetriaQt()
// equivalen a los 200 ms de la especificación y la cola de TX no se desborda. Los tests de
// telemetría usan placa::Correr (100 us por pasada) para ver el lazo rápido.
const double PERIODO_LAZO_US = 1000.0;

void Avanzar(double ms)
{
	placa::Correr(ms, PERIODO_LAZO_US);
}

// ---------- Tramas ----------

// Valida "$<payload>*XX" (XX = XOR en hex mayúscula) y devuelve el payload
bool ParsearTrama(const std::string &l, std::string &payload)
{
	size_t n = l.size();
	if (n < 5 || l[0] != '$' || l[n - 3] != '*')
		return false;
	std::string p = l.substr(1, n - 4);
	if (p.find('$') != std::string::npos || p.find('*') != std::string::npos)
		return false;
	unsigned chk = 0;
	for (char c : p)
		chk ^= (unsigned char)c;
	char esperado[8];
	snprintf(esperado, sizeof(esperado), "%02X", chk);
	if (l.compare(n - 2, 2, esperado) != 0)
		return false;
	payload = p;
	return true;
}

std::vector<std::string> Lineas(const std::string &tx)
{
	std::vector<std::string> r;
	std::string actual;
	for (char c : tx)
	{
		if (c == '\n')
		{
			r.push_back(actual);
			actual.clear();
		}
		else
			actual += c;
	}
	return r; // la última línea sin '\n' (trama en vuelo) no se cuenta
}

// Payloads de todas las tramas válidas transmitidas hasta ahora
std::vector<std::string> Validas(void)
{
	std::vector<std::string> r;
	for (const auto &l : Lineas(placa::TxQt()))
	{
		std::string p;
		if (ParsearTrama(l, p))
			r.push_back(p);
	}
	return r;
}

// Último payload válido de la cabecera dada ("MAR" -> "MAR,N"); "" si no hubo
std::string Ultimo(const std::string &cab)
{
	std::string r;
	for (const auto &p : Validas())
		if (p.compare(0, cab.size() + 1, cab + ",") == 0)
			r = p;
	return r;
}

int Ocurrencias(const std::string &texto, const std::string &patron)
{
	int n = 0;
	for (size_t pos = texto.find(patron); pos != std::string::npos; pos = texto.find(patron, pos + 1))
		n++;
	return n;
}

// Auto en marcha según la telemetría: $RPM es 0 con el auto apagado y >= 15 encendido.
// (La confirmación $PWR es un evento aislado y se pierde si la cola de TX está desbordada.)
bool EnMarcha(void)
{
	Avanzar(400);
	std::string p = Ultimo("RPM");
	return !p.empty() && p != "RPM,0";
}

// ---------- Entradas de la placa ----------

void HabilitarCanalFreno(void)
{
	ADC0->SEQ_CTRL[0] |= (1u << 3);
}

void Pedales(uint16_t acelerador, uint16_t freno)
{
	sim::SetAnalogico(ADC_ACELERADOR, acelerador);
	sim::SetAnalogico(ADC_FRENO, freno);
}

// Condiciones de arranque: medición válida (66 %), freno pisado y acelerador en reposo
void Listo(bool conParche = true)
{
	if (conParche)
		HabilitarCanalFreno();
	sim::Hcsr04Distancia(100);
	Pedales(0, FRENO_PISADO);
	Avanzar(900);
}

void EncenderAuto(void)
{
	Listo();
	EnviarDesdeQt("PWR,1");
	Avanzar(300);
}

void Pulsar(PinPlaca p, int rebotes = 0)
{
	Apretar(p, rebotes);
	Avanzar(60);
	Soltar(p, rebotes);
	Avanzar(60);
}

void Subir(int rebotes = 0)
{
	Pulsar(MARCHA_UP, rebotes);
}

void Bajar(int rebotes = 0)
{
	Pulsar(MARCHA_DOWN, rebotes);
}

// Marcha informada al tablero en $MAR ('N', 'R', '1'..'4'; '?' si no hay)
char Marcha(void)
{
	Avanzar(400);
	std::string p = Ultimo("MAR");
	return p.size() > 4 ? p[4] : '?';
}

int Rpm(void)
{
	Avanzar(300);
	std::string p = Ultimo("RPM");
	return p.size() > 4 ? atoi(p.c_str() + 4) : -1;
}

std::string LcdTodo(void)
{
	return sim::Lcd(0) + "|" + sim::Lcd(1);
}

bool LcdContiene(const char *texto)
{
	return LcdTodo().find(texto) != std::string::npos;
}

// Con el auto parado en N y el freno pisado, acelerador a fondo hasta la 4.ª
bool LlegarACuarta(void)
{
	EncenderAuto();
	Subir();
	Pedales(ACEL_FONDO, 0);
	Avanzar(12000);
	return Marcha() == '4';
}

// Orden de encendido rechazada: el auto sigue apagado y el LCD cambia para avisar
void ProbarRechazo(void)
{
	std::string antes = LcdTodo();
	EnviarDesdeQt("PWR,1");
	Avanzar(300);
	CHECK(!EnMarcha());
	if (LcdTodo() == antes)
		FallaTest(__FILE__, __LINE__, "el LCD no avisó el motivo del rechazo: sigue mostrando \"" + antes + "\"");
}
} // namespace

// =====================================================================================
// qt_: comunicación con el tablero
// =====================================================================================

TEST(qt_formato_trama_saliente)
{
	SPEC("UART: formato $<CABECERA>,<campos>*<XX>\\n, XX = XOR en hex mayúscula");
	Listo();
	Avanzar(1500);
	int validas = 0, invalidas = 0;
	std::string ejemplo;
	for (const auto &l : Lineas(placa::TxQt()))
	{
		std::string p;
		if (ParsearTrama(l, p))
			validas++;
		else
		{
			invalidas++;
			if (ejemplo.empty())
				ejemplo = l;
		}
	}
	CHECK(validas > 0);
	if (invalidas != 0)
		FallaTest(__FILE__, __LINE__, std::to_string(invalidas) + " líneas transmitidas no son tramas válidas (de " + std::to_string(validas + invalidas) + "); primera: \"" + ejemplo + "\"");
	CHECK(!Ultimo("VEL").empty());
	CHECK(!Ultimo("RPM").empty());
	CHECK(!Ultimo("COMB").empty());
	CHECK(!Ultimo("MAR").empty());
}

TEST(qt_telemetria_cada_200_ms)
{
	SPEC("UART: $VEL, $RPM y $COMB se envían en forma periódica cada 200 ms");
	Listo();
	sim::LimpiarUartTx(UART_USB);
	placa::Correr(2000); // lazo de 100 us por pasada
	int vel = Ocurrencias(placa::TxQt(), "VEL,");
	if (vel < 8 || vel > 12)
		FallaTest(__FILE__, __LINE__, "$VEL se envió " + std::to_string(vel) + " veces en 2 s (se esperaban 10)");
	int invalidas = 0;
	for (const auto &l : Lineas(placa::TxQt()))
	{
		std::string p;
		if (!ParsearTrama(l, p))
			invalidas++;
	}
	if (invalidas != 0)
		FallaTest(__FILE__, __LINE__, std::to_string(invalidas) + " tramas salieron corruptas (cola de TX desbordada)");
}

TEST(qt_comb_codifica_estado_fsm)
{
	SPEC("UART: <estado_fsm> de $COMB: 0 SIN_MEDIDA, 1 SOBRELLENADO, 2 CARGADO, 3 RESERVA, 4 VACIO, 5 ERROR_MEDICION");
	Listo(); // 66 % -> CARGADO
	Avanzar(500);
	CHECK_EQ(Ultimo("COMB"), std::string("COMB,66,2"));
}

TEST(qt_checksum_ausente_o_incorrecto_se_descarta)
{
	SPEC("UART: se descartan las tramas con checksum incorrecto o ausente");
	Listo();
	sim::UartRx(UART_USB, "$PWR,1*00\n"); // el XOR correcto es 48
	Avanzar(300);
	CHECK(!EnMarcha());
	sim::UartRx(UART_USB, "$PWR,1\n");
	Avanzar(300);
	CHECK(!EnMarcha());
	EnviarDesdeQt("PWR,1"); // con el checksum bien sí arranca
	Avanzar(300);
	CHECK(EnMarcha());
}

TEST(qt_acepta_crlf_y_rechaza_campo_invalido)
{
	SPEC("UART: se acepta \\r\\n como fin de trama; se descartan los campos inválidos");
	Listo();
	EnviarDesdeQt("PWR,2");
	Avanzar(300);
	CHECK(!EnMarcha());
	sim::UartRx(UART_USB, "$PWR,1*48\r\n");
	Avanzar(300);
	CHECK(EnMarcha());
}

TEST(qt_sincroniza_con_dolar)
{
	SPEC("UART: los bytes antes de un '$' se ignoran; un '$' inicia trama nueva y descarta la a medio recibir");
	Listo();
	sim::UartRx(UART_USB, "basura\r" + Trama("PWR,1"));
	Avanzar(300);
	CHECK(EnMarcha()); // basura antes del '$'
	EnviarDesdeQt("PWR,0");
	Avanzar(300);
	EXIGIR(!EnMarcha());
	sim::UartRx(UART_USB, "$PW" + Trama("PWR,1"));
	Avanzar(300);
	CHECK(EnMarcha()); // trama a medio recibir seguida de una nueva
}

TEST(qt_trama_cortada_por_mas_de_100_ms_se_descarta)
{
	SPEC("UART: si pasan más de 100 ms entre dos bytes de una trama, se descarta lo recibido");
	Listo();
	sim::UartRx(UART_USB, "$PWR,");
	Avanzar(300);
	sim::UartRx(UART_USB, "1*48\n");
	Avanzar(300);
	CHECK(!EnMarcha());
}

TEST(qt_trama_de_mas_de_32_caracteres_se_descarta)
{
	SPEC("UART: se descartan las tramas de más de 32 caracteres");
	Listo();
	std::string larga = Trama("PWR,1,AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"); // checksum correcto, 41 caracteres
	CHECK(larga.size() > 32);
	sim::UartRx(UART_USB, larga);
	Avanzar(500);
	CHECK(!EnMarcha());
}

TEST(qt_err_se_informa_una_vez_y_solo_el_codigo_activo)
{
	SPEC("UART: $ERR se envía en el momento en que ocurre; m_displayError informa CODIGOFALLA (E01)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	sim::LimpiarUartTx(UART_USB);
	Apretar(FALLA);
	Avanzar(100);
	Soltar(FALLA);
	Avanzar(3000);
	int err = 0, ruido = 0, de_E02 = 0;
	for (const auto &l : Lineas(placa::TxQt()))
	{
		std::string p;
		if (!ParsearTrama(l, p))
			ruido++;
		else if (p.compare(0, 4, "ERR,") == 0)
		{
			err++;
			if (p.find("SENSOR") != std::string::npos || p.compare(0, 6, "ERR,2,") == 0 || p.find("E02") != std::string::npos)
				de_E02++;
		}
	}
	CHECK(err >= 1);     // al menos una trama $ERR íntegra
	CHECK(err <= 2);     // una por falla, no una por pasada del lazo
	CHECK_EQ(de_E02, 0); // la falla activa es E01: no hay E02
	if (ruido != 0)
		FallaTest(__FILE__, __LINE__, std::to_string(ruido) + " líneas corruptas durante la falla (cola de TX desbordada)");
}

// =====================================================================================
// auto_: FSM Auto
// =====================================================================================

TEST(auto_arranque_ok)
{
	SPEC("FSM Auto: APAGADO + s_ordenEncendido && s_isReadyArranque -> m_arrancar() -> EN_MARCHA (pedales reales, sin parche)");
	Listo(false);
	CHECK(sim::Conversiones(ADC_FRENO) > 0); // el freno tiene que convertirse para poder arrancar
	EnviarDesdeQt("PWR,1");
	Avanzar(500);
	CHECK(EnMarcha());
	CHECK_EQ(Ultimo("PWR"), std::string("PWR,1"));
	CHECK_EQ(Marcha(), 'N');                        // todo arranque parte de N
	CHECK_EQ(Ultimo("RPM"), std::string("RPM,15")); // motor en ralentí
}

TEST(auto_no_listo_sin_medicion)
{
	SPEC("FSM Auto: arranque rechazado por SIN_MEDIDA -> m_avisarNoListo() en el LCD");
	HabilitarCanalFreno();
	sim::Hcsr04Muerto();
	Pedales(0, FRENO_PISADO);
	Avanzar(900);
	EXIGIR(MEDIDA == -1);
	ProbarRechazo();
}

TEST(auto_no_listo_tanque_vacio)
{
	SPEC("FSM Auto: arranque rechazado por tanque VACIO -> m_avisarNoListo() en el LCD");
	HabilitarCanalFreno();
	sim::Hcsr04Distancia(210);
	Pedales(0, FRENO_PISADO);
	Avanzar(1500);
	EXIGIR(MEDIDA == 0);
	ProbarRechazo();
}

TEST(auto_no_listo_sobrellenado)
{
	SPEC("FSM Auto: arranque rechazado por SOBRELLENADO -> m_avisarNoListo() en el LCD");
	HabilitarCanalFreno();
	sim::Hcsr04Distancia(30);
	Pedales(0, FRENO_PISADO);
	Avanzar(1500);
	EXIGIR(MEDIDA > 100);
	ProbarRechazo();
}

TEST(auto_no_listo_falla_activa)
{
	SPEC("FSM Auto: arranque rechazado con el pulsador de falla apretado -> m_avisarNoListo() en el LCD");
	Listo();
	Apretar(FALLA);
	Avanzar(100);
	ProbarRechazo();
}

TEST(auto_no_listo_freno_sin_pisar)
{
	SPEC("FSM Auto: arranque rechazado con el freno sin pisar -> m_avisarNoListo() en el LCD");
	Listo();
	Pedales(0, 0);
	Avanzar(100);
	ProbarRechazo();
}

TEST(auto_no_listo_acelerador_pisado)
{
	SPEC("FSM Auto: arranque rechazado con el acelerador pisado -> m_avisarNoListo() en el LCD");
	Listo();
	Pedales(3000, FRENO_PISADO);
	Avanzar(100);
	ProbarRechazo();
}

TEST(auto_apagado_por_orden)
{
	SPEC("FSM Auto: EN_MARCHA + s_ordenApagado -> m_apagar() -> APAGADO (motor detenido, tablero informado)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	EnviarDesdeQt("PWR,0");
	Avanzar(300);
	CHECK(!EnMarcha());
	CHECK_EQ(Rpm(), 0);
	CHECK_EQ(Marcha(), 'N');
}

TEST(auto_apagado_por_tanque_vacio)
{
	SPEC("FSM Auto: EN_MARCHA + s_combustibleVacio -> m_apagar() -> APAGADO (apagado normal, sin falla)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	sim::Hcsr04Distancia(210);
	Avanzar(2500);
	CHECK_EQ(MEDIDA, 0);
	CHECK(!EnMarcha());
	CHECK(!LcdContiene("E0"));
}

TEST(auto_falla_muestra_codigo_5_s_y_vuelve_a_apagado)
{
	SPEC("FSM Auto: EN_MARCHA + s_errorDetectado -> FALLA (5 s con el código en el LCD) -> m_borrarError() -> APAGADO");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Apretar(FALLA);
	Avanzar(100);
	Soltar(FALLA);
	double t0 = sim::Ms();
	Avanzar(800);
	CHECK(LcdContiene("E01")); // el LCD tarda unos cientos de ms en escribirse
	Avanzar(t0 + 4500 - sim::Ms());
	CHECK(LcdContiene("E01")); // a los 4,5 s sigue el código
	Avanzar(t0 + 6000 - sim::Ms());
	CHECK(!LcdContiene("E01")); // a los 6 s ya volvió a APAGADO
	CHECK(!EnMarcha());
}

TEST(auto_rearranca_despues_de_una_falla)
{
	SPEC("FSM Auto: m_borrarError() deja CODIGOFALLA = 0, así que se puede volver a arrancar");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Apretar(FALLA);
	Avanzar(100);
	Soltar(FALLA);
	Avanzar(6000);
	EXIGIR(!EnMarcha());
	EnviarDesdeQt("PWR,1");
	Avanzar(500);
	CHECK(EnMarcha());
}

TEST(auto_encendido_durante_falla_se_descarta)
{
	SPEC("FSM Auto: s_ordenEncendido durante los 5 s de FALLA se descarta en silencio");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Apretar(FALLA);
	Avanzar(100);
	Soltar(FALLA);
	Avanzar(500);
	EnviarDesdeQt("PWR,1"); // en pleno FALLA
	Avanzar(6000);
	CHECK(!EnMarcha()); // la orden no queda pendiente: sigue APAGADO
}

TEST(auto_orden_de_apagado_con_auto_apagado_se_descarta)
{
	SPEC("FSM Auto: s_ordenApagado es un evento de un solo ciclo; se descarta aunque no haya transición");
	Listo();
	EnviarDesdeQt("PWR,0"); // auto ya apagado
	Avanzar(300);
	EnviarDesdeQt("PWR,1");
	Avanzar(600);
	CHECK(EnMarcha()); // no tiene que apagarse con la orden vieja
}

TEST(auto_orden_de_encendido_con_auto_en_marcha_se_descarta)
{
	SPEC("FSM Auto: s_ordenEncendido es un evento de un solo ciclo; se descarta aunque no haya transición");
	EncenderAuto();
	EXIGIR(EnMarcha());
	EnviarDesdeQt("PWR,1"); // ya en marcha
	Avanzar(300);
	EnviarDesdeQt("PWR,0");
	Avanzar(300);
	CHECK(!EnMarcha()); // la orden de encendido vieja no tiene que volver a arrancarlo
	Avanzar(1000);
	CHECK(!EnMarcha());
}

TEST(auto_pulsacion_de_falla_con_auto_apagado_no_afecta_el_proximo_arranque)
{
	SPEC("FSM Motor: una pulsación con el motor apagado no provoca una falla en el próximo arranque");
	Listo();
	Apretar(FALLA);
	Avanzar(100);
	Soltar(FALLA);
	Avanzar(300);
	EnviarDesdeQt("PWR,1");
	Avanzar(600);
	CHECK(EnMarcha());
	CHECK(!LcdContiene("E01"));
}

// =====================================================================================
// caja_: FSM TransmisionCaja
// =====================================================================================

TEST(caja_primera_solo_con_freno_pisado)
{
	SPEC("FSM TransmisionCaja: NEUTRO + s_subirSelectora && s_cajaDetenida && s_freno -> PRIMERA; sin freno se descarta");
	EncenderAuto();
	EXIGIR(EnMarcha());
	EXIGIR(Marcha() == 'N');
	Pedales(0, 0); // freno suelto
	Avanzar(100);
	Subir();
	CHECK_EQ(Marcha(), 'N');
	Pedales(0, FRENO_PISADO);
	CHECK_EQ(Marcha(), 'N'); // la pulsación sin freno no queda pendiente
	Subir();
	CHECK_EQ(Marcha(), '1');
}

TEST(caja_reversa_invierte_el_giro_de_primera)
{
	SPEC("FSM TransmisionCaja: R usa la relación de 1.ª con el sentido de giro invertido (DIR_CAJA)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Bajar();
	EXIGIR(Marcha() == 'R');
	bool dirReversa = Pin(DIR_CAJA);
	Subir();        // R -> N
	Avanzar(15000); // la caja frena hasta detenerse
	Subir();
	EXIGIR(Marcha() == '1');
	CHECK(Pin(DIR_CAJA) != dirReversa);
}

TEST(caja_vuelve_a_engranar_cuando_se_detiene)
{
	SPEC("FSM TransmisionCaja: desde N se pasa a D o R solo con la transmisión detenida (frena con su propia rampa)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Subir();
	EXIGIR(Marcha() == '1');
	Bajar(); // 1.ª -> N: el orden es estricto, no salta a R
	CHECK_EQ(Marcha(), 'N');
	Bajar(); // la transmisión todavía gira: la pulsación hacia R se descarta
	CHECK_EQ(Marcha(), 'N');
	Avanzar(15000); // tiempo de sobra para que la transmisión termine de frenar
	Pedales(0, FRENO_PISADO);
	Bajar();
	CHECK_EQ(Marcha(), 'R');
}

TEST(caja_pulsacion_con_auto_apagado_se_descarta)
{
	SPEC("FSM TransmisionCaja: APAGADA -> los pulsadores de la selectora no actúan; todo arranque parte de N");
	Listo();
	Subir(); // auto apagado
	Avanzar(100);
	EnviarDesdeQt("PWR,1");
	Avanzar(300);
	EXIGIR(EnMarcha());
	CHECK_EQ(Marcha(), 'N');
}

TEST(caja_ambas_pulsaciones_en_neutro_priorizan_primera)
{
	SPEC("FSM TransmisionCaja: si coinciden ambas pulsaciones en N, s_subirSelectora (1.ª) tiene prioridad y la otra se descarta");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Apretar(MARCHA_UP);
	Apretar(MARCHA_DOWN);
	Avanzar(60);
	Soltar(MARCHA_UP);
	Soltar(MARCHA_DOWN);
	Avanzar(60);
	CHECK_EQ(Marcha(), '1'); // y se queda en 1.ª
}

TEST(caja_rebotes_y_boton_mantenido_cuentan_una_sola_pulsacion)
{
	SPEC("Mapa de pines: antirrebote en MARCHA_UP/MARCHA_DOWN para evitar saltos dobles D -> N -> R");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Subir(6); // con rebotes
	EXIGIR(Marcha() == '1');
	Apretar(MARCHA_DOWN, 6);
	Avanzar(800); // botón mantenido
	Soltar(MARCHA_DOWN, 6);
	Avanzar(100);
	CHECK_EQ(Marcha(), 'N'); // un solo paso: D -> N, no a R
}

TEST(caja_step_pulsa_en_primera)
{
	SPEC("Transmisión: en 1.ª con motor en ralentí la caja gira a 5 rpm (~270 pasos/s en STEP_CAJA)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Subir();
	EXIGIR(Marcha() == '1');
	uint32_t antes = sim::Subidas(STEP_CAJA.port, STEP_CAJA.pin);
	Avanzar(1000);
	uint32_t pasos = sim::Subidas(STEP_CAJA.port, STEP_CAJA.pin) - antes;
	CHECK(pasos >= 200 && pasos <= 340);
	if (pasos < 200 || pasos > 340)
		FallaTest(__FILE__, __LINE__, "pasos en 1 s de 1.ª: " + std::to_string(pasos) + " (se esperaban ~270)");
}

TEST(caja_secuencia_automatica_de_1_a_4_con_acelerador_a_fondo)
{
	SPEC("Cambios automáticos: con el pedal a fondo sube a 75 rpm / 90 % del régimen pedido: 1.ª -> 2.ª -> 3.ª -> 4.ª");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Subir();
	EXIGIR(Marcha() == '1');
	Pedales(ACEL_FONDO, 0);
	Avanzar(12000);
	std::string vistas;
	for (const auto &p : Validas())
		if (p.compare(0, 4, "MAR,") == 0 && p.size() > 4)
			vistas += p[4];
	CHECK(vistas.find('2') != std::string::npos);
	CHECK(vistas.find('3') != std::string::npos);
	CHECK_EQ(Marcha(), '4');
}

// ---------- velocidad crucero ----------

TEST(caja_crucero_se_activa_en_cuarta_y_fija_las_rpm)
{
	SPEC("Velocidad crucero: en 4.ª con acelerador pisado y sin freno, $CRU,1 la activa, se confirma con $CRU,1 y el acelerador deja de actuar");
	EXIGIR(LlegarACuarta());
	int rpmAntes = Rpm();
	EnviarDesdeQt("CRU,1");
	Avanzar(400);
	CHECK_EQ(Ultimo("CRU"), std::string("CRU,1"));
	Pedales(2500, 0); // el acelerador ya no manda
	Avanzar(5000);
	CHECK_EQ(Marcha(), '4');
	CHECK(abs(Rpm() - rpmAntes) <= 2);
}

TEST(caja_crucero_se_descarta_con_freno_pisado)
{
	SPEC("Velocidad crucero: la orden con el freno pisado se descarta y no queda pendiente");
	EXIGIR(LlegarACuarta());
	Pedales(ACEL_FONDO, FRENO_PISADO);
	Avanzar(50);
	EnviarDesdeQt("CRU,1");
	Avanzar(300);
	Pedales(ACEL_FONDO, 0);
	Avanzar(1500);
	CHECK_EQ(Ocurrencias(placa::TxQt(), "CRU,1"), 0);
}

TEST(caja_crucero_se_cancela_con_freno_orden_o_bajar_a_N)
{
	SPEC("Velocidad crucero: se desactiva al pisar el freno, por orden del tablero y al bajar la selectora; cada cancelación se informa con $CRU,0");
	EXIGIR(LlegarACuarta());
	EnviarDesdeQt("CRU,1");
	Avanzar(400);
	EXIGIR(Ultimo("CRU") == "CRU,1");
	Pedales(ACEL_FONDO, FRENO_PISADO); // freno
	Avanzar(400);
	CHECK_EQ(Ultimo("CRU"), std::string("CRU,0"));
	Pedales(ACEL_FONDO, 0);
	Avanzar(2000);
	EnviarDesdeQt("CRU,1");
	Avanzar(400);
	EXIGIR(Ultimo("CRU") == "CRU,1");
	EnviarDesdeQt("CRU,0"); // orden del tablero
	Avanzar(400);
	CHECK_EQ(Ultimo("CRU"), std::string("CRU,0"));
	EnviarDesdeQt("CRU,1");
	Avanzar(400);
	EXIGIR(Ultimo("CRU") == "CRU,1");
	Bajar(); // selectora a N
	CHECK_EQ(Ultimo("CRU"), std::string("CRU,0"));
	CHECK_EQ(Marcha(), 'N');
}

TEST(caja_crucero_se_cancela_al_apagar_el_auto)
{
	SPEC("Velocidad crucero: toda salida de CUARTA_CRUCERO, incluso por apagado, ejecuta m_cancelarCrucero()");
	EXIGIR(LlegarACuarta());
	EnviarDesdeQt("CRU,1");
	Avanzar(400);
	EXIGIR(Ultimo("CRU") == "CRU,1");
	EnviarDesdeQt("PWR,0");
	Avanzar(400);
	CHECK(!EnMarcha());
	CHECK_EQ(Ultimo("CRU"), std::string("CRU,0"));
}

// =====================================================================================
// pedal_: acelerador y freno
// =====================================================================================

TEST(pedal_freno_se_convierte_en_adc3)
{
	SPEC("Mapa de pines: ADC_FRENO es el canal 3 del ADC; el firmware lo tiene que convertir");
	Listo(false);
	CHECK(sim::Conversiones(ADC_FRENO) > 10);
	int32_t leido = adcFreno.Get_resultado();
	if (abs(leido - FRENO_PISADO) > 20)
		FallaTest(__FILE__, __LINE__, "adcFreno.Get_resultado() = " + std::to_string(leido) + ", se esperaba ~2000");
	CHECK(abs(adcAcelerador.Get_resultado() - 0) <= 20); // el acelerador sí anda
}

TEST(pedal_acelerador_mapea_a_rpm)
{
	SPEC("Mapeo ADC vs. velocidad PAP: 0 -> 15 rpm, 2000 -> 80 rpm, 4095 -> 150 rpm, con banda muerta en los extremos");
	EncenderAuto();
	EXIGIR(EnMarcha());
	const struct
	{
		uint16_t adc;
		int rpm;
	} puntos[] = {{0, 15}, {100, 15}, {2000, 80}, {4050, 150}, {4095, 150}};
	for (const auto &p : puntos)
	{
		Pedales(p.adc, 0);
		Avanzar(8000);
		int rpm = Rpm();
		if (abs(rpm - p.rpm) > 2)
			FallaTest(__FILE__, __LINE__, "ADC " + std::to_string(p.adc) + ": $RPM = " + std::to_string(rpm) + ", se esperaban " + std::to_string(p.rpm));
	}
}

TEST(pedal_acelerador_sube_con_rampa)
{
	SPEC("Motor: los cambios de velocidad se ejecutan con una rampa de aceleración (no hay saltos bruscos)");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Pedales(ACEL_FONDO, 0);
	Avanzar(100);
	int enseguida = Rpm();
	CHECK(enseguida < 150); // no salta de golpe al valor final
	Avanzar(10000);
	CHECK_EQ(Rpm(), 150); // y llega
}

TEST(pedal_freno_lleva_el_motor_a_ralenti)
{
	SPEC("Motor: mientras el freno está pisado se ignora el acelerador y el objetivo del motor pasa a ralentí");
	EncenderAuto();
	EXIGIR(EnMarcha());
	Pedales(ACEL_FONDO, 0);
	Avanzar(10000);
	EXIGIR(Rpm() >= 140);
	Pedales(ACEL_FONDO, FRENO_PISADO);
	Avanzar(10000);
	CHECK_EQ(Rpm(), 15);
}
