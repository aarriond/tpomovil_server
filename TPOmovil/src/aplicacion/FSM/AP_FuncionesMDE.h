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
*	\file       AP_FuncionesMDE.h
*	\brief      Prototipos de eventos, acciones y temporizadores asociados a las máquinas de estados.
*	\details    Declara las funciones de eventos (s_*, e_*) y temporización (t_*) evaluadas e
*	            invocadas por las FSM Auto, MedidorCombustible, Motor y TransmisionCaja en AP_MDE.c.
*	\author     Grupo 2
*	\date       28-11-2026 21:18:13
*/

#ifndef INC_AP_FUNCIONESMDEE_H_
#define INC_AP_FUNCIONESMDEE_H_

/************************************************************************************************************
 *** INCLUDES GLOBALES
 ************************************************************************************************************/

/************************************************************************************************************
 *** DEFINES GLOBALES
 ************************************************************************************************************/
#define		TRUE		1
#define		FALSE		0
#define		ON		1
#define		OFF		0

/************************************************************************************************************
 *** MACROS GLOBALES
 ************************************************************************************************************/

/************************************************************************************************************
 *** TIPOS DE DATOS GLOBALES
 ************************************************************************************************************/

/************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 ************************************************************************************************************/

/************************************************************************************************************
 *** PROTOTIPO DE FUNCIONES GLOBALES
 ************************************************************************************************************/

/*-------------------------------------------- EVENTOS ----------------------------------------------------*/

int s_autoEnMarcha ( void );
int s_combustibleVacio ( void );
int s_errorDetectado ( void );
int e_displayError ( void );
int s_interrupcionSecuencia ( void );
int s_ordenEncendido ( void );
int s_ordenApagado ( void );
int s_isReadyArranque ( void );
int s_nivelAnomalo ( void );
int s_finPaso ( void );
int s_subirSelectora ( void );
int s_bajarSelectora ( void );
int s_cajaDetenida ( void );
int s_subirMarcha ( void );
int s_bajarMarcha ( void );
int s_activarCrucero ( void );
int s_desactivarCrucero ( void );
int s_freno ( void );
int s_acelerando ( void );

/*-------------------------------------------- ACCIONES ----------------------------------------------------*/


/*------------------------------------------TEMPORIZADORES -------------------------------------------------*/

void t_displayError_005_S ( void );
void t_displayError_005_stop ( void );

#endif /* INC_AP_FUNCIONESMDEE_H_ */
