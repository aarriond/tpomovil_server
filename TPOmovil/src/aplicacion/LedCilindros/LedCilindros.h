/*
 * LedCilindros.h
 *
 *  Created on: 21 ago 2026
 *      Author: sofia
 */

#ifndef MODULOS_LEDCILINDROS_LEDCILINDROS_H_
#define MODULOS_LEDCILINDROS_LEDCILINDROS_H_

#include "main.h"


class LedCilindros {
private:
	Gpio* m_anodos[4];     // Los 4 pines de control de ánodos (uno por cilindro)
	    Gpio* m_catodos[3];    // Los 3 pines compartidos de cátodos (R, G, B)

	    uint8_t m_stepSecuencia;   // Paso actual del motor (0 al 3)
	        uint8_t m_cilindroActual;  // Cilindro que se está encendiendo en este ciclo de multiplexación (0 al 3)
	    Timer t_multiplex;
    Timer t_secuencia;
    // Tabla adaptada:
    // Legenda de bits: Bit 0 = R, Bit 1 = G, Bit 2 = B.
    // 1 = R (001), 2 = G (010), 4 = B (100), 7 = Blanco (111 -> R+G+B)
    const uint8_t m_tablaStep[4][4] = {
        {1, 2, 4, 7}, // Paso 0: Cil1=R, Cil2=G, Cil3=B, Cil4=Blanco (R+G+B)[cite: 2]
        {4, 7, 1, 2}, // Paso 1: Cil1=B, Cil2=Blanco, Cil3=R, Cil4=G[cite: 2]
        {2, 4, 7, 1}, // Paso 2: Cil1=G, Cil2=B, Cil3=Blanco, Cil4=R[cite: 2]
        {7, 1, 2, 4}  // Paso 3: Cil1=Blanco, Cil2=R, Cil3=G, Cil4=B[cite: 2]
    };


public:
    LedCilindros(Gpio* anodosCil[4], Gpio* catodosRGB[3]);

        void barridoMultiplexacion(); // Se ejecuta cada 5 ms
        void avanzarSecuencia();      // Avanza el paso del motor
        void prueba(uint32_t dec);    // Inicia la prueba
        void detener();

        static void callbackMultiplexacion();
        static void callbackSecuenciaMotor();


};

extern LedCilindros* g_instanciaCilindros;




#endif /* MODULOS_LEDCILINDROS_LEDCILINDROS_H_ */
