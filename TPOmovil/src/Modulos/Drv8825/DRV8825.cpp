#include "main.h"

#include "main.h"

DRV8825::DRV8825(Gpio& stepPin, Gpio& dirPin, Gpio* enablePin)
    : m_stepPin(stepPin), m_dirPin(dirPin), m_enablePin(enablePin) {}

void DRV8825::init(bool dirSentido) {
    if (dirSentido) m_dirPin.SetPin();
    else m_dirPin.ClrPin();

    m_stepPin.ClrPin();
    if (m_enablePin) m_enablePin->ClrPin(); // Habilitar driver
}

void DRV8825::moverPasos() {
	m_stepPin.SetTogglePin();
}

void DRV8825::atenderInterrupcion(void) {
	m_stepPin.SetPin();

}
