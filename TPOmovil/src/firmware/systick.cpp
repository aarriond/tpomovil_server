/*
 * systick.cpp
 *
 *  Created on: 16 abr. 2024
 *      Author: Gabriel
 */


#include <main.h>

/***********************************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 **********************************************************************************************************************************/
#define MAX_TICKS 	0xffffff

/***********************************************************************************************************************************
 *** MACROS PRIVADAS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** TIPOS DE DATOS PRIVADOS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** TABLAS PRIVADAS AL MODULO
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** OBJETOS GLOBALES PUBLICOS
 *********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 **********************************************************************************************************************************/
void (* volatile pf_sysTickCallback)(void) = nullptr;		// puntero volátil a función void(void)


void SysTick_InstalarCallback (void (*MiFuncionCallback)(void)) {
	pf_sysTickCallback = MiFuncionCallback;
}


/**
	\fn 		void Scheduler(void)
	\brief 		Atiende a los perifericos temporizados
	\details 	Recorre la lista de PerifericoTemporizado y llama a HandlerDelPeriferico() de cada uno.
				Se instala con SysTick_InstalarCallback( Scheduler ): corre en cada tick.
				IMPORTANTE: se ejecuta dentro de la ISR del SysTick. Cada HandlerDelPeriferico()
				tiene que ser corto y no bloquear (sin esperas activas ni demoras por software).
 	\param 		void
	\return 	void
*/
void Scheduler(void)
{
	for ( uint8_t i = 0 ; i < PerifericoTemporizado::m_countPerifericosTemporizados ; i++ )
		PerifericoTemporizado::m_perifericosTemporizados[ i ]->HandlerDelPeriferico();
}


/**
	\fn 		void SysTick_Handler(void)
	\brief 		Handler de interrupcion del sytick
	\details 	Handler de interrupcion del sytick, llama al callback del systick si este esta instalado
 	\param 		void
	\return 	void
*/
void SysTick_Handler(void)
{
	if(pf_sysTickCallback)
			pf_sysTickCallback();
}


/**
	\fn 		uint32_t InicializarSysTick( uint32_t ms )
	\brief 		Funcion que inicializa el systick
	\details 	Funcion que inicializa el systick, recibe el tiempo de tick en ms
 	\param 		uint32_t ms: tiempo de interrupcion de systick en ms
	\return 	uint32_t: 0 si todo ok / 1 si ms es 0 o la configuracion excede el tiempo maximo
*/
uint32_t InicializarSysTick( uint32_t ms )
{
	uint32_t clock_ticks;

	if ( ms == 0 )
		return 1UL ;				//* Un tick de 0 ms no es configurable (RELOAD quedaría en 0 - 1)

	clock_ticks = (FREQ_CLOCK/1000) * ms;  	// ticks = Tsystic / Tclock ;

	if (clock_ticks > MAX_TICKS)
		return 1UL ;          		//* Reload value fuera de rango

	SysTick->RELOAD = (uint32_t)(clock_ticks - 1);  	//* Cargamos la Cuenta

	SysTick->CURR = 0;   			//* SysTick Counter en 0 para que se recargue

	SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;	// ENABLE = 1, TICKINT = 1, CLKSOURCE = 1;

	return 0UL;
}


