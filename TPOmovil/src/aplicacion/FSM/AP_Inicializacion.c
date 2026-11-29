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
*	\brief      Funciones de inicializacion de todo el proyecto
*	\details    Descripcion detallada del archivo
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
*	\brief   Inicializacion de las diferentes maquinas de estado
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void
*	\return  void
*/
static void Inicializar_Auto( void )
{
    //!< Coloque aqui su codigo

    return ;
}

/**
*	\fn      void Inicializar_MedidorCombustible( void )
*	\brief   Inicializacion de las diferentes maquinas de estado
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void
*	\return  void
*/
static void Inicializar_MedidorCombustible( void )
{
    //!< Coloque aqui su codigo
	MEDIDA = 0 ;

    return ;
}

/**
*	\fn      void Inicializar_Motor( void )
*	\brief   Inicializacion de las diferentes maquinas de estado
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void
*	\return  void
*/
static void Inicializar_Motor( void )
{
    //!< Coloque aqui su codigo

    return ;
}

/**
*	\fn      void Inicializar_TransmisionCaja( void )
*	\brief   Inicializacion de las diferentes maquinas de estado
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void
*	\return  void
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
*	\brief   Inicializacion de las diferentes maquinas de estado
*	\details Amplie la descripcion
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void
*	\return  void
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

