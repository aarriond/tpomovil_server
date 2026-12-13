/**
 * \file       AP_MDE.cpp
 * \brief      Maquinas de Estado y Control de Subsistema Automotriz (Archivo Unico)
 * \details    Implementacion de FSM Auto, MedidorCombustible, Motor y TransmisionCaja
 *             en un solo archivo. Usa CTimer0 (C) para motores PAP y clase Timer para tiempos.
 *             Secciones de LEDs RGB y HC-SR04 dejadas en blanco para integracion posterior.
 * \author     Grupo1
 * \date       12-12-2026
 */

/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/
#include "main.h"


/************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 ************************************************************************************************************/
#define     RESET               0

// Maquina: Auto
#define     APAGADO             1   // < Maquina: Auto >
#define     EN_MARCHA           2   // < Maquina: Auto >
#define     FALLA               3   // < Maquina: Auto >

// Maquina: MedidorCombustible
#define     SIN_MEDIDA          1   // < Maquina: MedidorCombustible >
#define     SOBRELLENADO        2   // < Maquina: MedidorCombustible >
#define     CARGADO             3   // < Maquina: MedidorCombustible >
#define     RESERVA             4   // < Maquina: MedidorCombustible >
#define     VACIO               5   // < Maquina: MedidorCombustible >
#define     ERROR_MEDICION      6   // < Maquina: MedidorCombustible >

// Maquina: Motor
#define     MOTOR_APAGADO       1   // < Maquina: Motor >
#define     ADMISION            2   // < Maquina: Motor >
#define     COMPRESION          3   // < Maquina: Motor >
#define     EXPLOSION           4   // < Maquina: Motor >
#define     ESCAPE              5   // < Maquina: Motor >
#define     ERROR_COMBUSTION    6   // < Maquina: Motor >

// Maquina: TransmisionCaja
#define     APAGADA             1   // < Maquina: TransmisionCaja >
#define     PRIMERA_VELOCIDAD   2   // < Maquina: TransmisionCaja >
#define     SEGUNDA_VELOCIDAD   3   // < Maquina: TransmisionCaja >
#define     TERCERA_VELOCIDAD   4   // < Maquina: TransmisionCaja >
#define     MARCHA_ATRAS        5   // < Maquina: TransmisionCaja >
#define     CUARTA_VELOCIDAD    6   // < Maquina: TransmisionCaja >
#define     NEUTRO              7   // < Maquina: TransmisionCaja >
#define     CUARTA_CRUCERO      8   // < Maquina: TransmisionCaja >

/************************************************************************************************************
 *** PROTOTIPOS DE FUNCIONES
 ************************************************************************************************************/
void MaquinaDeEstados(void);
static int Auto(int);
static int MedidorCombustible(int);
static int Motor(int);
static int TransmisionCaja(int);

// Eventos y temporizadores
static bool s_ordenEncendido(void);
static bool s_ordenApagado(void);
static bool s_isReadyArranque(void);
static bool s_combustibleVacio(void);
static bool s_errorDetectado(void);
static bool e_displayError(void);

static bool s_nivelAnomalo(void);
static bool s_autoEnMarcha(void);

static bool s_interrupcionSecuencia(void);
static bool s_finPaso(void);

static bool s_subirSelectora(void);
static bool s_bajarSelectora(void);
static bool s_cajaDetenida(void);
static bool s_subirMarcha(void);
static bool s_bajarMarcha(void);
static bool s_activarCrucero(void);
static bool s_desactivarCrucero(void);
static bool s_acelerando(void);
static bool s_freno(void);

// Acciones y timers
static void m_inicializarAuto(void);
static void m_arrancar(void);
static void m_avisarNoListo(void);
static void m_apagar(void);
static void t_displayError_005_S(void);
static void m_displayError(void);
static void m_borrarError(void);

static void m_reiniciarMedicion(void);
static void m_informarNivel(void);
static void m_avisarErrorMedicion(void);

static void m_detenerMotor(void);
static void m_arrancarMotor(void);
static void m_avanzarPaso(void);
static void m_avisarFallaCombustion(void);

static void m_apagarCaja(void);
static void m_desacoplar(void);
static void m_engranarPrimera(void);
static void m_engranarReversa(void);
static void m_subirMarcha(void);
static void m_bajarMarcha(void);
static void m_activarCrucero(void);
static void m_cancelarCrucero(void);

/************************************************************************************************************
 *** VARIABLES GLOBALES Y PRIVADAS
 ************************************************************************************************************/
int MEDIDA = -1;
int CODIGOFALLA = 0;

 // Variables internas de estado
 static bool autoEnMarcha = false;
 static bool cruceroActivo = false;
 static bool nivelVacio = false;
 static bool nivelValidoArranque = false;
 static float rpmMotor = 0.0f;
 static float rpmCrucero = 0.0f;
 static float rpmTransmision = 0.0f;
 static float relacionCaja = 0.0f;
 static uint32_t periodoMotorUs = 2000;

 // Flags de eventos (se consumen al evaluarse)
 static bool flagOrdenEncendido = false;
 static bool flagOrdenApagado = false;
 static volatile bool flagFallaMecanicaPINT = false;
 static bool flagSubirSelectora = false;
 static bool flagBajarSelectora = false;
 static bool flagActivarCrucero = false;
 static bool flagDesactivarCrucero = false;

 // Variables de sensores / pedales
 static bool pinFallaFisicoPresionado = false;
 static float rpmPedidaAcelerador = 15.0f;
 static float porcentajeFreno = 0.0f;
 static uint8_t s_marchaActual = 0;
 static const char* s_strMarcha = "OFF";
 static const char* s_strNivel  = "---";
 static bool s_enFalla = false;
 static uint8_t s_estadoCombustibleQt = 0; // 0:Vacío, 1:Reserva, 2:Cargado, 3:Sobrellenado, 4:Error

 /************************************************************************************************************
  *** LECTURA DE POTENCIOMETROS ADC (ACELERADOR Y FRENO)
  ************************************************************************************************************/
 static void ActualizarEntradasPedalesADC(void)
 {
     // [ADC_ACEL - Canal 1 / PIO0_6]: lectura de acelerador (0..4095 -> 15..150 rpm)
     int32_t rawAcel = adcAcelerador.Get_resultado();
     if (rawAcel < 150)
     {
         rpmPedidaAcelerador = 15.0f;
     }
     else if (rawAcel > 3950)
     {
         rpmPedidaAcelerador = 150.0f;
     }
     else
     {
         rpmPedidaAcelerador = 15.0f + ((float)(rawAcel - 150) * (150.0f - 15.0f)) / (3950.0f - 150.0f);
     }

     int32_t rawFreno = adcFreno.Get_resultado();
     if (rawFreno < 150)
     {
         porcentajeFreno = 0.0f;
     }
     else if (rawFreno > 3950)
     {
         porcentajeFreno = 100.0f;
     }
     else
     {
         porcentajeFreno = ((float)(rawFreno - 150) * 100.0f) / (3950.0f - 150.0f);
     }
 }

 void LCD_ActualizarTablero(void)
 {
     if (s_enFalla) return; // No pisar mensajes de error activos

     char linea0[17];
     char linea1[17];

     // Línea 0: Estado / Marcha actual
     snprintf(linea0, sizeof(linea0), "MARCHA: %-8s", s_strMarcha);
     // Línea 1: Nivel de combustible (porcentaje o estado)
     snprintf(linea1, sizeof(linea1), "COMB: %-10s", s_strNivel);

     LCD.Set(linea0, 0, 0);
     LCD.Set(linea1, 1, 0);
 }


 static void ActualizarEntradasBotones(void)
 {
     static uint8_t cntSubir = 0, cntBajar = 0;
     static bool estadoSubir = false, estadoBajar = false;
     static bool prevSubir   = false, prevBajar   = false;

     // 1. Filtro antirrebote (requiere 10 lecturas estables seguidas)
     if (subirMarcha.GetPin())
     {
         if (cntSubir < 10) cntSubir++;
         else estadoSubir = true;
     }
     else
     {
         cntSubir = 0;
         estadoSubir = false;
     }

     if (bajarMarcha.GetPin())
     {
         if (cntBajar < 10) cntBajar++;
         else estadoBajar = true;
     }
     else
     {
         cntBajar = 0;
         estadoBajar = false;
     }

     if (estadoSubir && !prevSubir) flagSubirSelectora = true;
     if (estadoBajar && !prevBajar) flagBajarSelectora = true;

     prevSubir = estadoSubir;
     prevBajar = estadoBajar;
 }

 static char ObtenerCharMarchaQt(void)
 {
     if (s_strMarcha[0] == 'R') return 'R';
     if (s_strMarcha[0] == '1') return '1';
     if (s_strMarcha[0] == '2') return '2';
     if (s_strMarcha[0] == '3') return '3';
     if (s_strMarcha[0] == '4') return '4';
     return 'N';
 }

static void ActualizarTelemetriaQt(void)
 {
     static uint16_t divEnvio = 0;
     if (++divEnvio < 200) return;
     divEnvio = 0;

     uint8_t porc = (MEDIDA < 0) ? 0 : ((MEDIDA > 100) ? 100 : (uint8_t)MEDIDA);
     uint16_t kmh = (uint16_t)(rpmTransmision * 0.8f);

     EnviarCombustible(porc, s_estadoCombustibleQt);
     EnviarVelocidad(kmh);
     EnviarRpm((uint16_t)rpmMotor);
     EnviarMarcha(ObtenerCharMarchaQt());
 }

 /************************************************************************************************************
  *** ACCIONES Y TEMPORIZADORES
  ************************************************************************************************************/
 static void m_inicializarAuto(void)
 {
     autoEnMarcha = false;
     cruceroActivo = false;
     CODIGOFALLA = 0;
     CTimer0_Init(30);
     motorPrincipal.init(true);
     motorCaja.init(true);

     s_strMarcha = "APAGADO";
     s_strNivel  = "---";
     LCD.Set("SISTEMA LISTO   ", 0, 0);
     LCD.Set("AUTO: APAGADO   ", 1, 0);
 }

 static void m_arrancar(void)
 {
     autoEnMarcha = true;
     s_enFalla   = false;
	 s_strMarcha = "NEUTRO";
	 EnviarTrama("PWR,1");
	 LCD_ActualizarTablero();

 }

 static void m_avisarNoListo(void)
 {
	 LCD.Set("NO LISTO P/ARRAN", 0, 0);
	 LCD.Set("VERIFIQUE COND. ", 1, 0);
 }

 static void m_apagar(void)
 {
     autoEnMarcha = false;
     cruceroActivo = false;
     rpmMotor = 0.0f;
     rpmTransmision = 0.0f;
     relacionCaja = 0.0f;
     CTimer0_Stop();
     EnviarTrama("PWR,0");
     EnviarTrama("CRU,0");
     s_strMarcha = "APAGADO";
         if (!s_enFalla)
         {
             LCD.Set("AUTO: APAGADO   ", 0, 0);
             LCD.Set("                ", 1, 0);
         }
 }

 static void t_displayError_005_S(void)
 {
     timerDisplayError.TimerStart(5);
 }

 static void m_displayError(void)
 {
	 s_enFalla = true;

	     if (CODIGOFALLA == ERROR_COMBUSTION)
	     {
	         LCD.Set("ERROR E01:      ", 0, 0);
	         LCD.Set("FALLA COMBUSTION", 1, 0);
	     }
	     else if (CODIGOFALLA == ERROR_MEDICION)
	     {
	         LCD.Set("ERROR E02:      ", 0, 0);
	         LCD.Set("SENSOR COMBUST. ", 1, 0);
	     }
	     else
	     {
	         LCD.Set("FALLA GENERAL   ", 0, 0);
	         LCD.Set("DETENIDO        ", 1, 0);
	     }
 }

 static void m_borrarError(void)
 {
     timerDisplayError.TimerStop();
     CODIGOFALLA = EN_MARCHA;
         s_enFalla   = false;
         s_strMarcha = "APAGADO";
         LCD.Set("AUTO: APAGADO   ", 0, 0);
         LCD.Set("                ", 1, 0);
 }

 static bool e_displayError(void)
 {
	 EnviarFalla(1, "COMBUSTION");
	 EnviarFalla(2, "SENSOR");
     return (!timerDisplayError);

 }

 static void m_reiniciarMedicion(void)
 {
     nivelVacio = false;
     nivelValidoArranque = false;
     s_strNivel = "MIDIENDO";
     LCD_ActualizarTablero();
 }

 static void m_informarNivel(void)
 {
     nivelVacio = (MEDIDA <= 0);
     nivelValidoArranque = (MEDIDA > 0 && MEDIDA <= 100);
     static char bufNivel[11];

         if (MEDIDA > 100)
             snprintf(bufNivel, sizeof(bufNivel), "SOBRELL(%d%%)", MEDIDA);
         else if (MEDIDA >= 20)
             snprintf(bufNivel, sizeof(bufNivel), "OK (%d%%)", MEDIDA);
         else if (MEDIDA > 0)
             snprintf(bufNivel, sizeof(bufNivel), "RESERVA(%d%%)", MEDIDA);
         else
             snprintf(bufNivel, sizeof(bufNivel), "VACIO (0%%)");

         s_strNivel = bufNivel;
         LCD_ActualizarTablero();
 }

 static void m_avisarErrorMedicion(void)
 {
     if (CODIGOFALLA == 0) CODIGOFALLA = 2;
     s_strNivel = "ERR E02";
 }

 static void m_detenerMotor(void)
 {
     rpmMotor = 0.0f;
     // Apagar LEDs RGB de cilindros
 }

 static void m_arrancarMotor(void)
 {
     rpmMotor = 15.0f;
     periodoMotorUs = (uint32_t)(18750.0f / rpmMotor);
     motorPrincipal.init(true);
     CTimer0_SetPeriodo(periodoMotorUs);
     CTimer0_Start();
     // Iniciar secuencia LEDs RGB en ADMISION
 }

 static void m_avanzarPaso(void)
 {
     // Avanzar paso en tabla de secuencia LEDs RGB (1-3-4-2)
 }

 static void m_avisarFallaCombustion(void)
 {
     if (CODIGOFALLA == 0) CODIGOFALLA = 1;
     s_strMarcha = "ERR E01";
 }

 static void m_apagarCaja(void)
 {
     relacionCaja = 0.0f;
     rpmTransmision = 0.0f;
     s_marchaActual = 0;
         s_strMarcha    = "APAGADO";
         LCD_ActualizarTablero();
 }

 static void m_desacoplar(void)
 {
     relacionCaja = 0.0f;
     s_marchaActual = 0;
         s_strMarcha    = "NEUTRO (N)";
         LCD_ActualizarTablero();
 }

 static void m_engranarPrimera(void)
 {
     relacionCaja = 3.0f;
     rpmTransmision = rpmMotor / relacionCaja;
     motorCaja.init(true);
     s_marchaActual = 1;
         s_strMarcha    = "1RA";
         LCD_ActualizarTablero();
 }

 static void m_engranarReversa(void)
 {
     relacionCaja = 3.0f;
     rpmTransmision = rpmMotor / relacionCaja;
     motorCaja.init(false);
     s_marchaActual = 0;
         s_strMarcha    = "REVERSA (R)";
         LCD_ActualizarTablero();
 }

 static void m_subirMarcha(void)
 {
     float relAnterior = relacionCaja;
     if (relAnterior == 3.0f)      relacionCaja = 1.8f;
     else if (relAnterior == 1.8f) relacionCaja = 1.2f;
     else if (relAnterior == 1.2f) relacionCaja = 0.8f;

     if (relAnterior > 0.0f)
     {
         rpmMotor = rpmMotor * (relacionCaja / relAnterior);
         periodoMotorUs = (uint32_t)(18750.0f / rpmMotor);
         CTimer0_SetPeriodo(periodoMotorUs);
     }

     if (s_marchaActual < 4) s_marchaActual++;
         switch (s_marchaActual)
         {
             case 2: s_strMarcha = "2DA"; break;
             case 3: s_strMarcha = "3RA"; break;
             case 4: s_strMarcha = "4TA"; break;
             default: break;
         }
         LCD_ActualizarTablero();
 }

 static void m_bajarMarcha(void)
 {
     float relAnterior = relacionCaja;
     if (relAnterior == 0.8f)      relacionCaja = 1.2f;
     else if (relAnterior == 1.2f) relacionCaja = 1.8f;
     else if (relAnterior == 1.8f) relacionCaja = 3.0f;

     if (relAnterior > 0.0f)
     {
         rpmMotor = rpmMotor * (relacionCaja / relAnterior);
         periodoMotorUs = (uint32_t)(18750.0f / rpmMotor);
         CTimer0_SetPeriodo(periodoMotorUs);
     }
     if (s_marchaActual > 1) s_marchaActual--;
         switch (s_marchaActual)
         {
             case 1: s_strMarcha = "1RA"; break;
             case 2: s_strMarcha = "2DA"; break;
             case 3: s_strMarcha = "3RA"; break;
             default: break;
         }
         LCD_ActualizarTablero();
 }

 static void m_activarCrucero(void)
 {
     cruceroActivo = true;
     rpmCrucero = rpmMotor;
     s_strMarcha = "4TA CRUCERO";
         LCD_ActualizarTablero();
         EnviarTrama("CRU,1");
 }

 static void m_cancelarCrucero(void)
 {
     cruceroActivo = false;
     s_strMarcha = "4TA";
     EnviarTrama("CRU,0");
     LCD_ActualizarTablero();

 }


 /************************************************************************************************************
  *** EVENTOS
  ************************************************************************************************************/
 static bool s_ordenEncendido(void)        { bool e = flagOrdenEncendido; flagOrdenEncendido = false; return e; }
 static bool s_ordenApagado(void)          { bool e = flagOrdenApagado; flagOrdenApagado = false; return e; }
 static bool s_autoEnMarcha(void)          { return autoEnMarcha; }
 static bool s_combustibleVacio(void)      { return nivelVacio; }
 static bool s_errorDetectado(void)        { return (CODIGOFALLA != 0); }
 static bool s_nivelAnomalo(void)          { return false; /* HC-SR04 */ }
 static bool s_interrupcionSecuencia(void) { bool e = flagFallaMecanicaPINT; flagFallaMecanicaPINT = false; return e; }
 static bool s_finPaso(void)               { return false; /* LEDs RGB */ }
 static bool s_subirSelectora(void)        { bool e = flagSubirSelectora; flagSubirSelectora = false; return e; }
 static bool s_bajarSelectora(void)        { bool e = flagBajarSelectora; flagBajarSelectora = false; return e; }
 static bool s_cajaDetenida(void)          { return (rpmTransmision <= 0.1f); }
 static bool s_activarCrucero(void)        { bool e = flagActivarCrucero; flagActivarCrucero = false; return e; }
 static bool s_desactivarCrucero(void)     { bool e = flagDesactivarCrucero; flagDesactivarCrucero = false; return e; }

 static bool s_acelerando(void)
 {
     return (rpmPedidaAcelerador > 15.0f);
 }

 static bool s_freno(void)
 {
     return (porcentajeFreno > 0.0f);
 }

 static bool s_isReadyArranque(void)
 {

     return (nivelValidoArranque && (CODIGOFALLA == 0) && !pinFallaFisicoPresionado && s_freno() && !s_acelerando());
 }

 static bool s_subirMarcha(void)
 {
     if (s_freno()) return false;

     float umbral = (rpmPedidaAcelerador * 0.90f > 75.0f) ? (rpmPedidaAcelerador * 0.90f) : 75.0f;
     return (rpmMotor >= umbral);
 }

 static bool s_bajarMarcha(void)
 {
     return (rpmMotor < 40.0f);
 }

 /************************************************************************************************************
  *** MAQUINAS DE ESTADO
  ************************************************************************************************************/
 static int Auto(int Estado)
 {
     switch (Estado)
     {
         case RESET:
             m_inicializarAuto();
             Estado = APAGADO;
             break;

         case APAGADO:
             if (s_ordenEncendido() && s_isReadyArranque())
             {
                 m_arrancar();
                 Estado = EN_MARCHA;
             }
             else if (s_ordenEncendido() && !s_isReadyArranque())
             {
                 m_avisarNoListo();
                 Estado = APAGADO;
             }
             break;

         case EN_MARCHA:
             if (!s_errorDetectado() && (s_ordenApagado() || s_combustibleVacio()))
             {
                 m_apagar();
                 Estado = APAGADO;
             }
             else if (s_errorDetectado())
             {
                 t_displayError_005_S();
                 m_displayError();
                 m_apagar();
                 Estado = FALLA;
             }
             break;

         case FALLA:
             if (e_displayError())
             {
                 m_borrarError();
                 Estado = APAGADO;
             }
             break;

         default:
             Estado = RESET;
             break;
     }
     return Estado;
 }

 static int MedidorCombustible(int Estado)
 {
     int lectura = MEDIDA;

     switch (Estado)
     {
         case RESET:
             m_reiniciarMedicion();
             Estado = SIN_MEDIDA;
             break;

         case SIN_MEDIDA:
             if (lectura > 100)
             {
                 m_informarNivel();
                 Estado = SOBRELLENADO;
             }
             else if (lectura >= 20 && lectura <= 100)
             {
                 m_informarNivel();
                 Estado = CARGADO;
             }
             else if (lectura > 0 && lectura < 20)
             {
                 m_informarNivel();
                 Estado = RESERVA;
             }
             else if (lectura == 0)
             {
                 m_informarNivel();
                 Estado = VACIO;
             }
             break;

         case SOBRELLENADO:
             if (s_nivelAnomalo() && s_autoEnMarcha())
             {
                 m_avisarErrorMedicion();
                 Estado = ERROR_MEDICION;
             }
             else if (lectura <= 95)
             {
                 m_informarNivel();
                 Estado = CARGADO;
             }
             break;

         case CARGADO:
             if (s_nivelAnomalo() && s_autoEnMarcha())
             {
                 m_avisarErrorMedicion();
                 Estado = ERROR_MEDICION;
             }
             else if (lectura > 100)
             {
                 m_informarNivel();
                 Estado = SOBRELLENADO;
             }
             else if (lectura < 20)
             {
                 m_informarNivel();
                 Estado = RESERVA;
             }
             break;

         case RESERVA:
             if (s_nivelAnomalo() && s_autoEnMarcha())
             {
                 m_avisarErrorMedicion();
                 Estado = ERROR_MEDICION;
             }
             else if (lectura >= 25)
             {
                 m_informarNivel();
                 Estado = CARGADO;
             }
             else if (lectura <= 0)
             {
                 m_informarNivel();
                 Estado = VACIO;
             }
             break;

         case VACIO:
             if (lectura >= 5)
             {
                 m_informarNivel();
                 Estado = RESERVA;
             }
             break;

         case ERROR_MEDICION:
             if (!s_autoEnMarcha())
             {
                 m_reiniciarMedicion();
                 Estado = SIN_MEDIDA;
             }
             break;

         default:
             Estado = RESET;
             break;
     }
     return Estado;
 }

 static int Motor(int Estado)
 {
     switch (Estado)
     {
         case RESET:
             m_detenerMotor();
             Estado = MOTOR_APAGADO;
             break;

         case MOTOR_APAGADO:
             if (s_autoEnMarcha())
             {
                 m_arrancarMotor();
                 Estado = ADMISION;
             }
             break;

         case ADMISION:
             if (s_interrupcionSecuencia() && s_autoEnMarcha())
             {
                 m_detenerMotor();
                 m_avisarFallaCombustion();
                 Estado = ERROR_COMBUSTION;
             }
             else if (!s_autoEnMarcha())
             {
                 m_detenerMotor();
                 Estado = MOTOR_APAGADO;
             }
             else if (s_finPaso())
             {
                 m_avanzarPaso();
                 Estado = COMPRESION;
             }
             break;

         case COMPRESION:
             if (s_interrupcionSecuencia() && s_autoEnMarcha())
             {
                 m_detenerMotor();
                 m_avisarFallaCombustion();
                 Estado = ERROR_COMBUSTION;
             }
             else if (!s_autoEnMarcha())
             {
                 m_detenerMotor();
                 Estado = MOTOR_APAGADO;
             }
             else if (s_finPaso())
             {
                 m_avanzarPaso();
                 Estado = EXPLOSION;
             }
             break;

         case EXPLOSION:
             if (s_interrupcionSecuencia() && s_autoEnMarcha())
             {
                 m_detenerMotor();
                 m_avisarFallaCombustion();
                 Estado = ERROR_COMBUSTION;
             }
             else if (!s_autoEnMarcha())
             {
                 m_detenerMotor();
                 Estado = MOTOR_APAGADO;
             }
             else if (s_finPaso())
             {
                 m_avanzarPaso();
                 Estado = ESCAPE;
             }
             break;

         case ESCAPE:
             if (s_interrupcionSecuencia() && s_autoEnMarcha())
             {
                 m_detenerMotor();
                 m_avisarFallaCombustion();
                 Estado = ERROR_COMBUSTION;
             }
             else if (!s_autoEnMarcha())
             {
                 m_detenerMotor();
                 Estado = MOTOR_APAGADO;
             }
             else if (s_finPaso())
             {
                 m_avanzarPaso();
                 Estado = ADMISION;
             }
             break;

         case ERROR_COMBUSTION:
             if (!s_autoEnMarcha())
             {
                 Estado = MOTOR_APAGADO;
             }
             break;

         default:
             Estado = RESET;
             break;
     }
     return Estado;
 }

 static int TransmisionCaja(int Estado)
 {
     switch (Estado)
     {
         case RESET:
             m_apagarCaja();
             Estado = APAGADA;
             break;

         case APAGADA:
             if (s_autoEnMarcha())
             {
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             break;

         case NEUTRO:
             if (!s_autoEnMarcha())
             {
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_subirSelectora() && s_cajaDetenida() && s_freno())
             {
                 m_engranarPrimera();
                 Estado = PRIMERA_VELOCIDAD;
             }
             else if (s_bajarSelectora() && s_cajaDetenida() && s_freno())
             {
                 m_engranarReversa();
                 Estado = MARCHA_ATRAS;
             }
             break;

         case MARCHA_ATRAS:
             if (!s_autoEnMarcha())
             {
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_subirSelectora())
             {
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             break;

         case PRIMERA_VELOCIDAD:
             if (!s_autoEnMarcha())
             {
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_bajarSelectora())
             {
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             else if (s_subirMarcha())
             {
                 m_subirMarcha();
                 Estado = SEGUNDA_VELOCIDAD;
             }
             break;

         case SEGUNDA_VELOCIDAD:
             if (!s_autoEnMarcha())
             {
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_bajarSelectora())
             {
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             else if (s_bajarMarcha())
             {
                 m_bajarMarcha();
                 Estado = PRIMERA_VELOCIDAD;
             }
             else if (s_subirMarcha())
             {
                 m_subirMarcha();
                 Estado = TERCERA_VELOCIDAD;
             }
             break;

         case TERCERA_VELOCIDAD:
             if (!s_autoEnMarcha())
             {
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_bajarSelectora())
             {
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             else if (s_bajarMarcha())
             {
                 m_bajarMarcha();
                 Estado = SEGUNDA_VELOCIDAD;
             }
             else if (s_subirMarcha())
             {
                 m_subirMarcha();
                 Estado = CUARTA_VELOCIDAD;
             }
             break;

         case CUARTA_VELOCIDAD:
             if (!s_autoEnMarcha())
             {
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_bajarSelectora())
             {
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             else if (s_activarCrucero() && s_acelerando() && !s_freno() && !s_bajarMarcha())
             {
                 m_activarCrucero();
                 Estado = CUARTA_CRUCERO;
             }
             else if (s_bajarMarcha())
             {
                 m_bajarMarcha();
                 Estado = TERCERA_VELOCIDAD;
             }
             break;

         case CUARTA_CRUCERO:
             if (!s_autoEnMarcha())
             {
                 m_cancelarCrucero();
                 m_apagarCaja();
                 Estado = APAGADA;
             }
             else if (s_bajarSelectora())
             {
                 m_cancelarCrucero();
                 m_desacoplar();
                 Estado = NEUTRO;
             }
             else if (s_desactivarCrucero() || s_freno())
             {
                 m_cancelarCrucero();
                 Estado = CUARTA_VELOCIDAD;
             }
             break;

         default:
             Estado = RESET;
             break;
     }
     return Estado;
 }

 /************************************************************************************************************
  *** FUNCION PRINCIPAL DEL MODULO
  ************************************************************************************************************/
 void MaquinaDeEstados(void)
 {
     static int estados_Auto = RESET;
     static int estados_MedidorCombustible = RESET;
     static int estados_Motor = RESET;
     static int estados_TransmisionCaja = RESET;


     ActualizarEntradasPedalesADC();
     ActualizarEntradasBotones();
     LeerQt(flagOrdenEncendido, flagOrdenApagado, flagActivarCrucero, flagDesactivarCrucero);

     estados_MedidorCombustible = MedidorCombustible(estados_MedidorCombustible);
     estados_Motor              = Motor(estados_Motor);
     estados_Auto               = Auto(estados_Auto);
     estados_TransmisionCaja    = TransmisionCaja(estados_TransmisionCaja);
     ActualizarTelemetriaQt();
 }
