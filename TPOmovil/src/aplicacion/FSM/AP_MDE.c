/********************************************************************************************************
 * Copyright (c) 2012-2020, Departamento de Ing. Electrónica, Facultad Regional Buenos Aires,
 * Universidad Tecnológica Nacional, República Argentina
 * Todos los derechos reservados.
 *
 * La redistribución y el uso en las formas de código fuente y binario, con o sin
 * modificaciones, están permitidos siempre que se cumplan las siguientes condiciones:
 *     1. Las redistribuciones del código fuente deben conservar el aviso de copyright
 *     anterior, esta lista de condiciones y el siguiente descargo de responsabilidad.
 *     2. Las redistribuciones en formato binario deben reproducir el aviso de copyright
 *     anterior, esta lista de condiciones y el siguiente descargo de responsabilidad en la
 *    documentación y/u otros materiales suministrados con la distribución.
 *
 * ESTE SOFTWARE SE SUMINISTRA POR LOS TITULARES “COMO ESTÁ” Y CUALQUIER GARANTÍAS EXPRESA
 * O IMPLÍCITA, INCLUYENDO, PERO NO LIMITADO A, LAS GARANTÍAS IMPLÍCITAS DE COMERCIALIZACIÓN Y
 * APTITUD PARA UN PROPÓSITO PARTICULAR SON RECHAZADAS. EN NINGÚN CASO LOS TITULARES O
 * COLABORADORES SERÁN RESPONSABLES POR NINGÚN DAÑO DIRECTO, INDIRECTO, INCIDENTAL, ESPECIAL,
 * EJEMPLAR O COSECUENCIAL (INCLUYENDO, PERO NO LIMITADO A, LA ADQUISICIÓN O SUSTITUCIÓN DE
 * BIENES O SERVICIOS; LA PÉRDIDA DE USO, DE DATOS O DE BENEFICIOS; O INTERRUPCIÓN DE LA
 * ACTIVIDAD EMPRESARIAL) O POR CUALQUIER TEORÍA DE RESPONSABILIDAD, YA SEA POR CONTRATO,
 * RESPONSABILIDAD ESTRICTA O AGRAVIO (INCLUYENDO NEGLIGENCIA O CUALQUIER OTRA CAUSA) QUE
 * SURJA DE CUALQUIER MANERA DEL USO DE ESTE SOFTWARE, INCLUSO SI SE HA ADVERTIDO DE LA
 * POSIBILIDAD DE TALES DAÑOS.
 ************************************************************************************************************/

/**
*	\file       AP_MDE.c
*	\brief      Maquina/s de Estado
*	\details    Descripcion detallada del archivo
*	\author     Grupo 2
*	\date       28-11-2026 21:18:13
*/
/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/
#include "../FSM/AP_MDE.h"

#include "../FSM/AP_Depuracion.h"
#include "../FSM/AP_FuncionesMDE.h"

/************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 ************************************************************************************************************/
#define		RESET		0	
//Maquina: Auto
#define		APAGADO		1	// < Maquina: Auto >
#define		EN_MARCHA		2	// < Maquina: Auto >
#define		FALLA		3	// < Maquina: Auto >

//Maquina: MedidorCombustible
#define		SIN_MEDIDA		1	// < Maquina: MedidorCombustible >
#define		SOBRELLENADO		2	// < Maquina: MedidorCombustible >
#define		CARGADO		3	// < Maquina: MedidorCombustible >
#define		RESERVA		4	// < Maquina: MedidorCombustible >
#define		VACIO		5	// < Maquina: MedidorCombustible >
#define		ERROR_MEDICION		6	// < Maquina: MedidorCombustible >

//Maquina: Motor
#define		APAGADO		1	// < Maquina: Motor >
#define		ADMISION		2	// < Maquina: Motor >
#define		COMPRESION		3	// < Maquina: Motor >
#define		EXPLOSION		4	// < Maquina: Motor >
#define		ESCAPE		5	// < Maquina: Motor >
#define		ERROR_COMBUSTION		6	// < Maquina: Motor >

//Maquina: TransmisionCaja
#define		APAGADA		1	// < Maquina: TransmisionCaja >
#define		PRIMERA_VELOCIDAD		2	// < Maquina: TransmisionCaja >
#define		SEGUNDA_VELOCIDAD		3	// < Maquina: TransmisionCaja >
#define		TERCERA_VELOCIDAD		4	// < Maquina: TransmisionCaja >
#define		MARCHA_ATRAS		5	// < Maquina: TransmisionCaja >
#define		CUARTA_VELOCIDAD		6	// < Maquina: TransmisionCaja >
#define		NEUTRO		7	// < Maquina: TransmisionCaja >
#define		CUARTA_CRUCERO		8	// < Maquina: TransmisionCaja >

/************************************************************************************************************
 *** MACROS PRIVADAS AL MODULO
 ************************************************************************************************************/
#define     m_activarCrucero()

#define     m_apagar()

#define     m_apagarCaja()

#define     m_arrancar()

#define     m_arrancarMotor()

#define     m_avanzarPaso()

#define     m_avisarErrorMedicion()

#define     m_avisarFallaCombustion()

#define     m_avisarNoListo()

#define     m_bajarMarcha()

#define     m_borrarError()

#define     m_cancelarCrucero()

#define     m_desacoplar()

#define     m_detenerMotor()

#define     m_displayError()

#define     m_engranarPrimera()

#define     m_engranarReversa()

#define     m_informarNivel()

#define     m_inicializarAuto()

#define     m_reiniciarMedicion()

#define     m_subirMarcha()


/************************************************************************************************************
 *** TIPOS DE DATOS PRIVADOS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** PROTOTIPO DE FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/
static int Auto ( int );
static int MedidorCombustible ( int );
static int Motor ( int );
static int TransmisionCaja ( int );

/************************************************************************************************************
 *** TABLAS PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 ************************************************************************************************************/
int MEDIDA ;		//
int CODIGOFALLA ;		//

/************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/

/**
*	\fn      static int Auto ( int Estado )
*	\brief   Coloque aqui su descripcion
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   [in] Estado: caso dentro de la maquina (estado actual)
*	\return  int : estado siguiente
*/

static int Auto ( int  Estado )
{
    // Log ( NM , NE , NT)
    // NM: Numero de maquina
    // NE: Numero de Estado dentro de la maquina
    // NT: Numero de tencsicion dentro de un estado de la maquina

    switch ( Estado )
    {

        case RESET :
            #ifdef  DEPURACION
                Log ( 0 , 0 , 0 ) ;
            #endif
            m_inicializarAuto();

            Estado = APAGADO;

            break;

        case APAGADO :
            if ( s_ordenEncendido() && s_isReadyArranque() )
            {
                #ifdef  DEPURACION
                    Log ( 0 , 1 , 0 ) ;
                #endif
                m_arrancar();

                Estado = EN_MARCHA;
            }

            if ( s_ordenEncendido() && !s_isReadyArranque() )
            {
                #ifdef  DEPURACION
                    Log ( 0 , 1 , 1 ) ;
                #endif
                m_avisarNoListo();

                Estado = APAGADO;
            }

            break;

        case EN_MARCHA :
            if ( !s_errorDetectado() && (s_ordenApagado() || s_combustibleVacio()) )
            {
                #ifdef  DEPURACION
                    Log ( 0 , 2 , 0 ) ;
                #endif
                m_apagar();

                Estado = APAGADO;
            }

            if ( s_errorDetectado() )
            {
                #ifdef  DEPURACION
                    Log ( 0 , 2 , 1 ) ;
                #endif
                t_displayError_005_S();
                m_displayError();
                m_apagar();

                Estado = FALLA;
            }

            break;

        case FALLA :
            if ( e_displayError() )
            {
                #ifdef  DEPURACION
                    Log ( 0 , 3 , 0 ) ;
                #endif
                m_borrarError();

                Estado = APAGADO;
            }

            break;

        default:
            Estado = RESET ;
            #ifdef  DEPURACION
                Log ( 0 , 4 , 0 ) ;
            #endif

            break;

    }
    return Estado ;
}

/**
*	\fn      static int MedidorCombustible ( int Estado )
*	\brief   Coloque aqui su descripcion
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   [in] Estado: caso dentro de la maquina (estado actual)
*	\return  int : estado siguiente
*/

static int MedidorCombustible ( int  Estado )
{
    // Log ( NM , NE , NT)
    // NM: Numero de maquina
    // NE: Numero de Estado dentro de la maquina
    // NT: Numero de tencsicion dentro de un estado de la maquina

    switch ( Estado )
    {

        case RESET :
            #ifdef  DEPURACION
                Log ( 1 , 0 , 0 ) ;
            #endif
            m_reiniciarMedicion();

            Estado = SIN_MEDIDA;

            break;

        case SIN_MEDIDA :
            if ( MEDIDA > 100 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 1 , 0 ) ;
                #endif
                m_informarNivel();

                Estado = SOBRELLENADO;
            }

            if ( MEDIDA >= 20 && MEDIDA <= 100 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 1 , 1 ) ;
                #endif
                m_informarNivel();

                Estado = CARGADO;
            }

            if ( MEDIDA > 0 && MEDIDA < 20 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 1 , 2 ) ;
                #endif
                m_informarNivel();

                Estado = RESERVA;
            }

            if ( MEDIDA == 0 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 1 , 3 ) ;
                #endif
                m_informarNivel();

                Estado = VACIO;
            }

            break;

        case SOBRELLENADO :
            if ( s_nivelAnomalo() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 2 , 0 ) ;
                #endif
                m_avisarErrorMedicion();

                Estado = ERROR_MEDICION;
            }

            if ( MEDIDA <= 95 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 2 , 1 ) ;
                #endif
                m_informarNivel();

                Estado = CARGADO;
            }

            break;

        case CARGADO :
            if ( s_nivelAnomalo() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 3 , 0 ) ;
                #endif
                m_avisarErrorMedicion();

                Estado = ERROR_MEDICION;
            }

            if ( MEDIDA > 100 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 3 , 1 ) ;
                #endif
                m_informarNivel();

                Estado = SOBRELLENADO;
            }

            if ( MEDIDA < 20 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 3 , 2 ) ;
                #endif
                m_informarNivel();

                Estado = RESERVA;
            }

            break;

        case RESERVA :
            if ( s_nivelAnomalo() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 4 , 0 ) ;
                #endif
                m_avisarErrorMedicion();

                Estado = ERROR_MEDICION;
            }

            if ( MEDIDA >= 25 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 4 , 1 ) ;
                #endif
                m_informarNivel();

                Estado = CARGADO;
            }

            if ( MEDIDA <= 0 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 4 , 2 ) ;
                #endif
                m_informarNivel();

                Estado = VACIO;
            }

            break;

        case VACIO :
            if ( MEDIDA >= 5 )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 5 , 0 ) ;
                #endif
                m_informarNivel();

                Estado = RESERVA;
            }

            break;

        case ERROR_MEDICION :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 1 , 6 , 0 ) ;
                #endif
                m_reiniciarMedicion();

                Estado = SIN_MEDIDA;
            }

            break;

        default:
            Estado = RESET ;
            #ifdef  DEPURACION
                Log ( 1 , 7 , 0 ) ;
            #endif

            break;

    }
    return Estado ;
}

/**
*	\fn      static int Motor ( int Estado )
*	\brief   Coloque aqui su descripcion
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   [in] Estado: caso dentro de la maquina (estado actual)
*	\return  int : estado siguiente
*/

static int Motor ( int  Estado )
{
    // Log ( NM , NE , NT)
    // NM: Numero de maquina
    // NE: Numero de Estado dentro de la maquina
    // NT: Numero de tencsicion dentro de un estado de la maquina

    switch ( Estado )
    {

        case RESET :
            #ifdef  DEPURACION
                Log ( 2 , 0 , 0 ) ;
            #endif
            m_detenerMotor();

            Estado = APAGADO;

            break;

        case APAGADO :
            if ( s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 1 , 0 ) ;
                #endif
                m_arrancarMotor();

                Estado = ADMISION;
            }

            break;

        case ADMISION :
            if ( s_interrupcionSecuencia() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 2 , 0 ) ;
                #endif
                m_detenerMotor();
                m_avisarFallaCombustion();

                Estado = ERROR_COMBUSTION;
            }

            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 2 , 1 ) ;
                #endif
                m_detenerMotor();

                Estado = APAGADO;
            }

            if ( s_finPaso() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 2 , 2 ) ;
                #endif
                m_avanzarPaso();

                Estado = COMPRESION;
            }

            break;

        case COMPRESION :
            if ( s_interrupcionSecuencia() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 3 , 0 ) ;
                #endif
                m_detenerMotor();
                m_avisarFallaCombustion();

                Estado = ERROR_COMBUSTION;
            }

            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 3 , 1 ) ;
                #endif
                m_detenerMotor();

                Estado = APAGADO;
            }

            if ( s_finPaso() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 3 , 2 ) ;
                #endif
                m_avanzarPaso();

                Estado = EXPLOSION;
            }

            break;

        case EXPLOSION :
            if ( s_interrupcionSecuencia() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 4 , 0 ) ;
                #endif
                m_detenerMotor();
                m_avisarFallaCombustion();

                Estado = ERROR_COMBUSTION;
            }

            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 4 , 1 ) ;
                #endif
                m_detenerMotor();

                Estado = APAGADO;
            }

            if ( s_finPaso() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 4 , 2 ) ;
                #endif
                m_avanzarPaso();

                Estado = ESCAPE;
            }

            break;

        case ESCAPE :
            if ( s_interrupcionSecuencia() && s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 5 , 0 ) ;
                #endif
                m_detenerMotor();
                m_avisarFallaCombustion();

                Estado = ERROR_COMBUSTION;
            }

            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 5 , 1 ) ;
                #endif
                m_detenerMotor();

                Estado = APAGADO;
            }

            if ( s_finPaso() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 5 , 2 ) ;
                #endif
                m_avanzarPaso();

                Estado = ADMISION;
            }

            break;

        case ERROR_COMBUSTION :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 2 , 6 , 0 ) ;
                #endif

                Estado = APAGADO;
            }

            break;

        default:
            Estado = RESET ;
            #ifdef  DEPURACION
                Log ( 2 , 7 , 0 ) ;
            #endif

            break;

    }
    return Estado ;
}

/**
*	\fn      static int TransmisionCaja ( int Estado )
*	\brief   Coloque aqui su descripcion
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   [in] Estado: caso dentro de la maquina (estado actual)
*	\return  int : estado siguiente
*/

static int TransmisionCaja ( int  Estado )
{
    // Log ( NM , NE , NT)
    // NM: Numero de maquina
    // NE: Numero de Estado dentro de la maquina
    // NT: Numero de tencsicion dentro de un estado de la maquina

    switch ( Estado )
    {

        case RESET :
            #ifdef  DEPURACION
                Log ( 3 , 0 , 0 ) ;
            #endif
            m_apagarCaja();

            Estado = APAGADA;

            break;

        case APAGADA :
            if ( s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 1 , 0 ) ;
                #endif
                m_desacoplar();

                Estado = NEUTRO;
            }

            break;

        case PRIMERA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 2 , 0 ) ;
                #endif
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_bajarSelectora() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 2 , 1 ) ;
                #endif
                m_desacoplar();

                Estado = NEUTRO;
            }

            if ( s_subirMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 2 , 2 ) ;
                #endif
                m_subirMarcha();

                Estado = SEGUNDA_VELOCIDAD;
            }

            break;

        case SEGUNDA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 3 , 0 ) ;
                #endif
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_bajarSelectora() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 3 , 1 ) ;
                #endif
                m_desacoplar();

                Estado = NEUTRO;
            }

            if ( s_bajarMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 3 , 2 ) ;
                #endif
                m_bajarMarcha();

                Estado = PRIMERA_VELOCIDAD;
            }

            if ( s_subirMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 3 , 3 ) ;
                #endif
                m_subirMarcha();

                Estado = TERCERA_VELOCIDAD;
            }

            break;

        case TERCERA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 4 , 0 ) ;
                #endif
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_bajarSelectora() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 4 , 1 ) ;
                #endif
                m_desacoplar();

                Estado = NEUTRO;
            }

            if ( s_bajarMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 4 , 2 ) ;
                #endif
                m_bajarMarcha();

                Estado = SEGUNDA_VELOCIDAD;
            }

            if ( s_subirMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 4 , 3 ) ;
                #endif
                m_subirMarcha();

                Estado = CUARTA_VELOCIDAD;
            }

            break;

        case MARCHA_ATRAS :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 5 , 0 ) ;
                #endif
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_subirSelectora() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 5 , 1 ) ;
                #endif
                m_desacoplar();

                Estado = NEUTRO;
            }

            break;

        case CUARTA_VELOCIDAD :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 6 , 0 ) ;
                #endif
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_bajarSelectora() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 6 , 1 ) ;
                #endif
                m_desacoplar();

                Estado = NEUTRO;
            }

            if ( s_activarCrucero() && s_acelerando() && !s_freno() && !s_bajarMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 6 , 2 ) ;
                #endif
                m_activarCrucero();

                Estado = CUARTA_CRUCERO;
            }

            if ( s_bajarMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 6 , 3 ) ;
                #endif
                m_bajarMarcha();

                Estado = TERCERA_VELOCIDAD;
            }

            break;

        case NEUTRO :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 7 , 0 ) ;
                #endif
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_subirSelectora() && s_cajaDetenida() && s_freno() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 7 , 1 ) ;
                #endif
                m_engranarPrimera();

                Estado = PRIMERA_VELOCIDAD;
            }

            if ( s_bajarSelectora() && s_cajaDetenida() && s_freno() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 7 , 2 ) ;
                #endif
                m_engranarReversa();

                Estado = MARCHA_ATRAS;
            }

            break;

        case CUARTA_CRUCERO :
            if ( !s_autoEnMarcha() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 8 , 0 ) ;
                #endif
                m_cancelarCrucero();
                m_apagarCaja();

                Estado = APAGADA;
            }

            if ( s_bajarSelectora() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 8 , 1 ) ;
                #endif
                m_cancelarCrucero();
                m_desacoplar();

                Estado = NEUTRO;
            }

            if ( s_desactivarCrucero() || s_freno() )
            {
                #ifdef  DEPURACION
                    Log ( 3 , 8 , 2 ) ;
                #endif
                m_cancelarCrucero();

                Estado = CUARTA_VELOCIDAD;
            }

            break;

        default:
            Estado = RESET ;
            #ifdef  DEPURACION
                Log ( 3 , 9 , 0 ) ;
            #endif

            break;

    }
    return Estado ;
}

/************************************************************************************************************
 *** FUNCIONES GLOBALES AL MODULO
 ************************************************************************************************************/

/**
*	\fn      void MaquinaDeEstados ( void )
*	\brief   Coloque aqui su descripcion
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void
*	\return  void
*/
void MaquinaDeEstados ( void )
{
    static int estados_Auto = RESET;
    static int estados_MedidorCombustible = RESET;
    static int estados_Motor = RESET;
    static int estados_TransmisionCaja = RESET;

    // Coloque su codigo aqui

    estados_Auto = Auto( estados_Auto );
    estados_MedidorCombustible = MedidorCombustible( estados_MedidorCombustible );
    estados_Motor = Motor( estados_Motor );
    estados_TransmisionCaja = TransmisionCaja( estados_TransmisionCaja );


    return ;
}

