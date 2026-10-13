#include "main.h"

DRV8825::DRV8825(Gpio& stepPin, Gpio& dirPin, Gpio* enablePin)
    : m_stepPin(stepPin), m_dirPin(dirPin), m_enablePin(enablePin), m_pasosRestantes(0) {}

void DRV8825::init(bool dirSentido) {
    if (dirSentido) m_dirPin.SetPin();
    else m_dirPin.ClrPin();

    m_stepPin.ClrPin();
    if (m_enablePin) m_enablePin->ClrPin(); // Habilitar driver
}

void DRV8825::moverPasos(uint32_t pasos) {
    m_pasosRestantes = pasos;
}

void DRV8825::atenderInterrupcion(void) {
    if (m_pasosRestantes > 0) {
        m_stepPin.SetPin();
        for (volatile int i = 0; i < 1500; i++); // Ancho del pulso y velocidad
        m_stepPin.ClrPin();
        for (volatile int i = 0; i < 1500; i++); // Pausa entre pasos

        m_pasosRestantes--;
    }
}
