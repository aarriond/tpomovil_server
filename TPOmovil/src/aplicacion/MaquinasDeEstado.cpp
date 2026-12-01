/**
*	\file       AP_MDE.cpp
*	\brief      Maquina/s de Estado con DRV8825 y CTimer0
*	\author     Grupo1
*	\date       30-11-2026 20:50:59
*/
/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/

#include "main.h"


// Instancias globales declaradas en main.cpp
extern DRV8825 motorX;      // Motor de combustion
extern DRV8825 motorY;      // Transmision / Caja
extern AnalogInput pote;    // Potenciometro acelerador (ADC)


/************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 ************************************************************************************************************/
#define		RESET		0

//Maquina: Auto
#define		APAGADO		1
#define		EN_MARCHA		2
#define		FALLA		3

//Maquina: MedidorCombustible
#define		SIN_MEDIDA		1
#define		SOBRELLENADO		2
#define		CARGADO		3
#define		RESERVA		4
#define		VACIO		5
#define		ERROR_MEDICION		6

//Maquina: Motor
#define		MOTOR_APAGADO		1
#define		ADMISION		2
#define		COMPRESION		3
#define		EXPLOSION		4
#define		ESCAPE		5
#define		ERROR_COMBUSTION		6

//Maquina: TransmisionCaja
#define		APAGADA		1
#define		PRIMERA_VELOCIDAD		2
#define		SEGUNDA_VELOCIDAD		3
#define		TERCERA_VELOCIDAD		4
#define		MARCHA_ATRAS		5
#define		CUARTA_VELOCIDAD		6
#define		NEUTRO		7
#define		CUARTA_CRUCERO		8

/************************************************************************************************************
 *** VARIABLES INTERNAS DE CONTROL Y CALLBACK DE CTIMER0
 ************************************************************************************************************/
int MEDIDA = 0;                 // Porcentaje de combustible (0 a 100+)
int CODIGOFALLA = 0;            // Codigo de error activo
static bool autoEnMarcha = false;
static bool cruceroActivo = false;
static int marchaActual = 0;    // -1: R, 0: N, 1..4: marchas
static int pasoCicloOtto = 0;   // 0: Admision, 1: Compresion, 2: Explosion, 3: Escape
static uint32_t periodoUs = 2000;

static void ISR_CTimer0(void)
{
    if (autoEnMarcha)
    {
        motorX.atenderInterrupcion();
        if (marchaActual != 0)
        {
            motorY.atenderInterrupcion();
        }
    }
}

/************************************************************************************************************
 *** PROTOTIPO DE FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/
static int Auto ( int );
static int MedidorCombustible ( int );
static int Motor ( int );
static int TransmisionCaja ( int );

/************************************************************************************************************
 *** FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/
static int Auto ( int  Estado )
{
    switch ( Estado )
    {
        case RESET :
            SYSCON->SYSAHBCLKCTRL0 |= (1 << 6) | (1 << 18);
            motorX.init(true);
            motorY.init(true);
            CTimer0_Init(30);
            CTimer0_Config(periodoUs, ISR_CTimer0);
            autoEnMarcha = false;

            Estado = APAGADO;
            break;

        case APAGADO :
            if ( s_ordenEncendido() && s_isReadyArranque() )
            {
                autoEnMarcha = true;
                CTimer0_Start();

                Estado = EN_MARCHA;
            }
            else if ( s_ordenEncendido() && !s_isReadyArranque() )
            {
                CODIGOFALLA = 1;

                Estado = APAGADO;
            }
            break;

        case EN_MARCHA :
            if ( s_errorDetectado() )
            {
                t_displayError_005_S();
                autoEnMarcha = false;
                cruceroActivo = false;
                marchaActual = 0;
                CTimer0_Stop();

                Estado = FALLA;
            }
            else if ( s_ordenApagado() || s_combustibleVacio() )
            {
                autoEnMarcha = false;
                cruceroActivo = false;
                marchaActual = 0;
                CTimer0_Stop();

                Estado = APAGADO;
            }
            break;

        case FALLA :
            if ( e_displayError() )
            {
                CODIGOFALLA = 0;

                Estado = APAGADO;
            }
            break;

        default:
            Estado = RESET ;
            break;
    }
    return Estado ;
}

static int MedidorCombustible ( int  Estado )
{
    switch ( Estado )
    {
        case RESET :
            MEDIDA = -1;

            Estado = SIN_MEDIDA;
            break;

        case SIN_MEDIDA :
            if ( MEDIDA > 100 )
            {
                Estado = SOBRELLENADO;
            }
            else if ( MEDIDA >= 20 && MEDIDA <= 100 )
            {
                Estado = CARGADO;
            }
            else if ( MEDIDA > 0 && MEDIDA < 20 )
            {
                Estado = RESERVA;
            }
            else if ( MEDIDA == 0 )
            {
                Estado = VACIO;
            }
            break;

        case SOBRELLENADO :
            if ( MEDIDA <= 95 )
            {
                Estado = CARGADO;
            }
            break;

        case CARGADO :
            if ( s_nivelAnomalo() && s_autoEnMarcha() )
            {
                CODIGOFALLA = 2;

                Estado = ERROR_MEDICION;
            }
            else if ( MEDIDA > 100 )
            {
                Estado = SOBRELLENADO;
            }
            else if ( MEDIDA < 20 )
            {
                Estado = RESERVA;
            }
            break;

        case RESERVA :
            if ( s_nivelAnomalo() && s_autoEnMarcha() )
            {
                CODIGOFALLA = 2;

                Estado = ERROR_MEDICION;
            }
            else if ( MEDIDA >= 25 )
            {
                Estado = CARGADO;
            }
            else if ( MEDIDA <= 0 )
            {
                Estado = VACIO;
            }
            break;

        case VACIO :
            if ( MEDIDA >= 5 )
            {
                Estado = RESERVA;
            }
            break;

        case ERROR_MEDICION :
            if ( !s_autoEnMarcha() )
            {
                MEDIDA = -1;

                Estado = SIN_MEDIDA;
            }
            break;

        default:
            Estado = RESET ;
            break;
    }
    return Estado ;
}

static int Motor ( int  Estado )
{
    switch ( Estado )
    {
        case RESET :
            pasoCicloOtto = 0;

            Estado = MOTOR_APAGADO;
            break;

        case MOTOR_APAGADO :
            if ( s_autoEnMarcha() )
            {
                pasoCicloOtto = 0;
                motorX.init(true);
                motorX.moverPasos();
                periodoUs = 2500 - ((pote.Get_resultado() * 2000) / 4095);
                CTimer0_SetPeriodo(periodoUs);
                CTimer0_Start();

                Estado = ADMISION;
            }
            break;

        case ADMISION :
            if ( s_interrupcionSecuencia() )
            {
                CODIGOFALLA = 3;
                pasoCicloOtto = 0;

                Estado = ERROR_COMBUSTION;
            }
            else if ( !s_autoEnMarcha() )
            {
                pasoCicloOtto = 0;

                Estado = MOTOR_APAGADO;
            }
            else if ( s_finPaso() )
            {
                pasoCicloOtto = (pasoCicloOtto + 1) & 0x03;
                if (!cruceroActivo)
                {
                    periodoUs = 2500 - ((pote.Get_resultado() * 2000) / 4095);
                    CTimer0_SetPeriodo(periodoUs);
                }

                Estado = COMPRESION;
            }
            break;

        case COMPRESION :
            if ( s_interrupcionSecuencia() )
            {
                CODIGOFALLA = 3;
                pasoCicloOtto = 0;

                Estado = ERROR_COMBUSTION;
            }
            else if ( !s_autoEnMarcha() )
            {
                pasoCicloOtto = 0;

                Estado = MOTOR_APAGADO;
            }
            else if ( s_finPaso() )
            {
                pasoCicloOtto = (pasoCicloOtto + 1) & 0x03;
                if (!cruceroActivo)
                {
                    periodoUs = 2500 - ((pote.Get_resultado() * 2000) / 4095);
                    CTimer0_SetPeriodo(periodoUs);
                }

                Estado = EXPLOSION;
            }
            break;

        case EXPLOSION :
            if ( s_interrupcionSecuencia() )
            {
                CODIGOFALLA = 3;
                pasoCicloOtto = 0;

                Estado = ERROR_COMBUSTION;
            }
            else if ( !s_autoEnMarcha() )
            {
                pasoCicloOtto = 0;

                Estado = MOTOR_APAGADO;
            }
            else if ( s_finPaso() )
            {
                pasoCicloOtto = (pasoCicloOtto + 1) & 0x03;
                if (!cruceroActivo)
                {
                    periodoUs = 2500 - ((pote.Get_resultado() * 2000) / 4095);
                    CTimer0_SetPeriodo(periodoUs);
                }

                Estado = ESCAPE;
            }
            break;

        case ESCAPE :
            if ( s_interrupcionSecuencia() )
            {
                CODIGOFALLA = 3;
                pasoCicloOtto = 0;

                Estado = ERROR_COMBUSTION;
            }
            else if ( !s_autoEnMarcha() )
            {
                pasoCicloOtto = 0;

                Estado = MOTOR_APAGADO;
            }
            else if ( s_finPaso() )
            {
                pasoCicloOtto = (pasoCicloOtto + 1) & 0x03;
                if (!cruceroActivo)
                {
                    periodoUs = 2500 - ((pote.Get_resultado() * 2000) / 4095);
                    CTimer0_SetPeriodo(periodoUs);
                }

                Estado = ADMISION;
            }
            break;

        case ERROR_COMBUSTION :
            if ( !s_autoEnMarcha() )
            {
                Estado = MOTOR_APAGADO;
            }
            break;

        default:
            Estado = RESET ;
            break;
    }
    return Estado ;
}

static int TransmisionCaja ( int  Estado )
{
    switch ( Estado )
    {
        case RESET :
            marchaActual = 0;
            cruceroActivo = false;

            Estado = APAGADA;
            break;

        case APAGADA :
            if ( s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = NEUTRO;
            }
            break;

        case NEUTRO :
            if ( !s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = APAGADA;
            }
            else if ( s_subirSelectora() && s_cajaDetenida() && s_freno() )
            {
                marchaActual = 1;
                motorY.init(true);
                motorY.moverPasos();
                periodoUs = 1600;
                CTimer0_SetPeriodo(periodoUs);

                Estado = PRIMERA_VELOCIDAD;
            }
            else if ( s_bajarSelectora() && s_cajaDetenida() && s_freno() )
            {
                marchaActual = -1;
                motorY.init(false);
                motorY.moverPasos();
                periodoUs = 1600;
                CTimer0_SetPeriodo(periodoUs);

                Estado = MARCHA_ATRAS;
            }
            break;

        case MARCHA_ATRAS :
            if ( !s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = APAGADA;
            }
            else if ( s_subirSelectora() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = NEUTRO;
            }
            break;

        case PRIMERA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = APAGADA;
            }
            else if ( s_bajarSelectora() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = NEUTRO;
            }
            else if ( s_subirMarcha() )
            {
                marchaActual = 2;
                motorY.moverPasos();
                periodoUs = 1200;
                CTimer0_SetPeriodo(periodoUs);

                Estado = SEGUNDA_VELOCIDAD;
            }
            break;

        case SEGUNDA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = APAGADA;
            }
            else if ( s_bajarSelectora() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = NEUTRO;
            }
            else if ( s_bajarMarcha() )
            {
                marchaActual = 1;
                motorY.moverPasos();
                periodoUs = 1600;
                CTimer0_SetPeriodo(periodoUs);

                Estado = PRIMERA_VELOCIDAD;
            }
            else if ( s_subirMarcha() )
            {
                marchaActual = 3;
                motorY.moverPasos();
                periodoUs = 800;
                CTimer0_SetPeriodo(periodoUs);

                Estado = TERCERA_VELOCIDAD;
            }
            break;

        case TERCERA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = APAGADA;
            }
            else if ( s_bajarSelectora() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = NEUTRO;
            }
            else if ( s_bajarMarcha() )
            {
                marchaActual = 2;
                motorY.moverPasos();
                periodoUs = 1200;
                CTimer0_SetPeriodo(periodoUs);

                Estado = SEGUNDA_VELOCIDAD;
            }
            else if ( s_subirMarcha() )
            {
                marchaActual = 4;
                motorY.moverPasos();
                periodoUs = 500;
                CTimer0_SetPeriodo(periodoUs);

                Estado = CUARTA_VELOCIDAD;
            }
            break;

        case CUARTA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = APAGADA;
            }
            else if ( s_bajarSelectora() )
            {
                marchaActual = 0;
                cruceroActivo = false;

                Estado = NEUTRO;
            }
            else if ( s_activarCrucero() && s_acelerando() )
            {
                cruceroActivo = true;
                CTimer0_SetPeriodo(periodoUs);

                Estado = CUARTA_CRUCERO;
            }
            else if ( s_bajarMarcha() )
            {
                marchaActual = 3;
                motorY.moverPasos();
                periodoUs = 800;
                CTimer0_SetPeriodo(periodoUs);

                Estado = TERCERA_VELOCIDAD;
            }
            break;

        case CUARTA_CRUCERO :
            if ( !s_autoEnMarcha() )
            {
                cruceroActivo = false;
                marchaActual = 0;

                Estado = APAGADA;
            }
            else if ( s_bajarSelectora() )
            {
                cruceroActivo = false;
                marchaActual = 0;

                Estado = NEUTRO;
            }
            else if ( s_desactivarCrucero() || s_freno() )
            {
                cruceroActivo = false;

                Estado = CUARTA_VELOCIDAD;
            }
            break;

        default:
            Estado = RESET ;
            break;
    }
    return Estado ;
}

/************************************************************************************************************
 *** FUNCIONES GLOBALES AL MODULO
 ************************************************************************************************************/
void MaquinaDeEstados ( void )
{
    static int estados_Auto = RESET;
    static int estados_MedidorCombustible = RESET;
    static int estados_Motor = RESET;
    static int estados_TransmisionCaja = RESET;

    estados_Auto = Auto( estados_Auto );
    estados_MedidorCombustible = MedidorCombustible( estados_MedidorCombustible );
    estados_Motor = Motor( estados_Motor );
    estados_TransmisionCaja = TransmisionCaja( estados_TransmisionCaja );
}
