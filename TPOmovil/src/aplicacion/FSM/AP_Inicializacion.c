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
*	\file       AP_Inicializacion.c
*	\brief      Funciones de inicialización de las máquinas de estados y del sistema.
*	\details    Implementa las rutinas de inicialización particulares para Auto, MedidorCombustible,
*	            Motor y TransmisionCaja, junto con la función global Inicializar que las coordina.
*	\author     Grupo 2
*	\date       28-11-2026 21:18:13
*/

/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/
#include "../FSM/AP_Inicializacion.h"

#include "../FSM/AP_Depuracion.h"
#include "../FSM/AP_MDE.h"

/************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** MACROS PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** TIPOS DE DATOS PRIVADOS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** PROTOTIPO DE FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/
static void Inicializar_Auto( void ) ;
static void Inicializar_MedidorCombustible( void ) ;
static void Inicializar_Motor( void ) ;
static void Inicializar_TransmisionCaja( void ) ;

/************************************************************************************************************
 *** TABLAS PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 ************************************************************************************************************/

/************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/

/**
*	\fn      void Inicializar_Auto( void )
*	\brief   Inicializa las variables y recursos asociados a la FSM Auto.
*	\details Prepara el estado inicial del sistema general del vehículo (s_autoEnMarcha = 0,
*	         CODIGOFALLA = 0, descarte de órdenes pendientes, LCD en reposo e informe de vehículo
*	         apagado al tablero) antes de ejecutar el lazo principal.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/
static void Inicializar_Auto( void )
{
    //!< Coloque aqui su codigo

    return ;
}

/**
*	\fn      void Inicializar_MedidorCombustible( void )
*	\brief   Inicializa las variables y el módulo de adquisición de la FSM MedidorCombustible.
*	\details Reinicia la variable global MEDIDA y deja preparado el módulo de medición ultrasónica
*	         (HC-SR04) con su filtro de mediana y detección de anomalías para comenzar la
*	         clasificación del nivel de combustible desde SIN_MEDIDA.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/
static void Inicializar_MedidorCombustible( void )
{
    //!< Coloque aqui su codigo
	MEDIDA = 0 ;

    return ;
}

/**
*	\fn      void Inicializar_Motor( void )
*	\brief   Inicializa los periféricos y variables asociados a la FSM Motor.
*	\details Configura las salidas del motor paso a paso principal (CTimer / driver DRV8825),
*	         los LEDs RGB multiplexados de la secuencia de combustión (SysTick) y la interrupción
*	         externa de falla (PINT), dejando el motor inicialmente detenido en APAGADO.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/
static void Inicializar_Motor( void )
{
    //!< Coloque aqui su codigo

    return ;
}

/**
*	\fn      void Inicializar_TransmisionCaja( void )
*	\brief   Inicializa los periféricos y variables asociados a la FSM TransmisionCaja.
*	\details Deja el motor paso a paso de la transmisión detenido, la caja desacoplada en estado
*	         inicial APAGADA y los pulsadores de selectora junto con el control de velocidad
*	         crucero listos para operar una vez que el vehículo pase a marcha.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/
static void Inicializar_TransmisionCaja( void )
{
    //!< Coloque aqui su codigo

    return ;
}

/************************************************************************************************************
 *** FUNCIONES GLOBALES AL MODULO
 ************************************************************************************************************/

/**
*	\fn      void Inicializar( void )
*	\brief   Ejecuta la inicialización general de todas las máquinas de estados del proyecto.
*	\details Invoca secuencialmente las rutinas privadas de inicialización de Auto,
*	         MedidorCombustible, Motor y TransmisionCaja, dejando el hardware, la UART
*	         (enlace Bluetooth HC-05 con el tablero) y los estados iniciales listos para
*	         comenzar el ciclo de control.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/
void Inicializar( void )
{
    //Coloque aqui su codigo


	Inicializar_Auto( );

	Inicializar_MedidorCombustible( );

	Inicializar_Motor( );

	Inicializar_TransmisionCaja( );

	
    return ;
}

