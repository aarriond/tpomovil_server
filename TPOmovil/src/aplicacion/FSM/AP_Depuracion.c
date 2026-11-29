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
*	\file       AP_Depuracion.c
*	\brief      Función de depuración para el registro de transiciones de las FSM.
*	\details    Implementa el armado de tramas de depuración que registran la máquina de
*	            estados, el estado y la transición ejecutada durante el funcionamiento del sistema.
*	\author     Grupo 2
*	\date       28-11-2026 21:18:13
*/
/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/
#include "../FSM/AP_Depuracion.h"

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

/************************************************************************************************************
 *** FUNCIONES GLOBALES AL MODULO
 ************************************************************************************************************/

/**
*	\fn      void Log( char id_Maquina , char id_Estado , char id_Evento )
*	\brief   Registra y arma una trama de depuración con la transición ejecutada en una FSM.
*	\details Construye la trama binaria delimitada por '$' al inicio y '#' al final,
*	         incluyendo los identificadores de máquina, estado y transición/evento
*	         invocados desde cada caso de las máquinas de estados cuando DEPURACION
*	         se encuentra habilitada.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   [in] id_Maquina Identificador numérico de la máquina de estados (0: Auto, 1: MedidorCombustible, 2: Motor, 3: TransmisionCaja).
*   \param   [in] id_Estado Número de estado dentro de la máquina de estados correspondiente.
*   \param   [in] id_Evento Número de evento o transición ejecutada dentro del estado.
*	\return  void No retorna ningún valor.
*/
void Log( char id_Maquina , char id_Estado , char id_Evento )
{
    // Aqui va el codigo que arma la trama

    // '$' (caracter ascii)

    // id_Maquina (entero binario de un byte )

    // id_Estado (entero binario de un byte )

    // id_Evento (entero binario de un byte )

    // '#' (caracter ascii)
}

