/*
 * LedsCilindros.cpp
 *
 *  Created on: 21 ago 2026
 *      Author: sofia
 */


#include "main.h"

LedCilindros* g_instanciaCilindros = nullptr;

void LedCilindros::callbackMultiplexacion()
{
    if (g_instanciaCilindros) {
        g_instanciaCilindros->barridoMultiplexacion();
    }
}

void LedCilindros::callbackSecuenciaMotor()
{
    if (g_instanciaCilindros) {
        g_instanciaCilindros->avanzarSecuencia();
    }
}

// Constructor: recibe 4 ánodos (cilindros) y 3 cátodos (R, G, B compartidos)
LedCilindros::LedCilindros(Gpio* anodosCil[4], Gpio* catodosRGB[3])
{
    for(int i = 0; i < 4; i++) {
        m_anodos[i] = anodosCil[i];
        *m_anodos[i] = false;
    }
    for(int j = 0; j < 3; j++) {
        m_catodos[j] = catodosRGB[j];
        *m_catodos[j] = false;
    }
    m_stepSecuencia = 0;
    m_cilindroActual = 0;
}

// Rutina que se ejecuta cada 5 ms para multiplexar los cilindros
void LedCilindros::barridoMultiplexacion()
{
    // 1. Apagar el ánodo del cilindro actual antes de cambiar
    *m_anodos[m_cilindroActual] = false;

    // 2. Pasar al siguiente cilindro (0 -> 1 -> 2 -> 3 -> 0)
    m_cilindroActual = (m_cilindroActual + 1) % 4;

    // 3. Obtener el patrón de color para este cilindro según el paso actual de la secuencia
    uint8_t patron = m_tablaStep[m_stepSecuencia][m_cilindroActual];

    // 4. Aplicar los estados a los pines de color compartidos (Cátodos)
    *m_catodos[0] = (patron >> 0) & 0x01; // Rojo
    *m_catodos[1] = (patron >> 1) & 0x01; // Verde
    *m_catodos[2] = (patron >> 2) & 0x01; // Azul

    // 5. Encender el ánodo del cilindro correspondiente
    *m_anodos[m_cilindroActual] = true;
}

void LedCilindros::avanzarSecuencia()
{
    m_stepSecuencia = (m_stepSecuencia + 1) % 4;
}

void LedCilindros::prueba(uint32_t velocidadMotorMs)
{
    m_stepSecuencia = 0;

    // Iniciar el barrido de multiplexación fijo a 5 ms (para que no parpadee)[cite: 2]
    t_multiplex.TimerStart(5, callbackMultiplexacion, Timer::DEC);

    // Iniciar el temporizador que cambia de paso (velocidad del motor)
    t_secuencia.TimerStart(velocidadMotorMs, callbackSecuenciaMotor, Timer::DEC);
}

void LedCilindros::detener()
{
    t_multiplex.TimerStop();
    t_secuencia.TimerStop();

    for(int i = 0; i < 4; i++) {
        *m_anodos[i] = false;
    }
    for(int j = 0; j < 3; j++) {
        *m_catodos[j] = false;
    }
}
