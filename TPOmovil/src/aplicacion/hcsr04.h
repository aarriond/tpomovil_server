/*
 * hcsr04.h
 *
 * Sensor ultrasónico HC-SR04.
 *  - TRIGGER: Gpio de salida, pulso de 1 tick (1 ms >= 10 us) cada PERIODO_TRIGGER_MS.
 *  - ECHO:    IntExt en ambos flancos; cada flanco se marca con el contador del SysTick.
 *  El resultado es el ancho del pulso de ECHO en cuentas del SysTick (FREQ_CLOCK).
 */

#ifndef HCSR04_H_
#define HCSR04_H_

#include "main.h"

#define PERIODO_TRIGGER_MS		100
#define CUENTAS_POR_MS			( FREQ_CLOCK / 1000 )	// recarga del SysTick + 1

class hcsr04 : public PerifericoTemporizado {
    public:
        hcsr04( uint8_t portTrig, uint8_t pinTrig,
                uint8_t pint, uint8_t portEcho, uint8_t pinEcho );

        void     HandlerDelPeriferico( void );	// SysTick, cada 1 ms

        bool     HayMedicion( void ) const;
        uint32_t GetCuentasEcho( void );		// ancho del ECHO en cuentas; baja HayMedicion
        bool     SinRespuesta( void );			// true si un ECHO no terminó antes del siguiente TRIGGER

        virtual ~hcsr04();

    private:
        Gpio     m_trigger;
        Gpio     m_echoPin;		// lectura del nivel para saber qué flanco llegó
        IntExt   m_echo;

        static hcsr04* s_instancia;
        static void CallbackEcho( void );
        void     AtenderFlanco( void );
        uint32_t Timestamp( void );

        volatile uint32_t m_ms;
        volatile uint32_t m_tInicio;
        volatile uint32_t m_tFin;
        volatile bool     m_armado;			// TRIGGER enviado, ECHO todavía no terminó
        volatile bool     m_subidaVista;
        volatile bool     m_medicionLista;
        volatile bool     m_sinRespuesta;
        bool              m_triggerAlto;
        uint8_t           m_cuentaTrigger;
};

#endif /* HCSR04_H_ */
