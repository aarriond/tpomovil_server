#ifndef MODULOS_DRV8825_DRV8825_H_
#define MODULOS_DRV8825_DRV8825_H_

#include "main.h"
class DRV8825 {
private:
    Gpio& m_stepPin;
    Gpio& m_dirPin;
    Gpio* m_enablePin;
    volatile uint32_t m_pasosRestantes;

public:
    DRV8825(Gpio& stepPin, Gpio& dirPin, Gpio* enablePin = nullptr);

    void init(bool dirSentido = true);

    // Inicia un movimiento de N pasos
    void moverPasos(uint32_t pasos);

    // Método a llamar dentro de la interrupción del CTimer
    void atenderInterrupcion(void);

    bool estaMoviendose(void) const { return m_pasosRestantes > 0; }
};


#endif /* MODULOS_DRV8825_DRV8825_H_ */
