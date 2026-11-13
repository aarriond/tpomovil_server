

#ifndef MODULOS_DRV8825_DRV8825_H_
#define MODULOS_DRV8825_DRV8825_H_

#include "main.h"
class DRV8825 {
private:
    Gpio& m_stepPin;
    Gpio& m_dirPin;
    Gpio* m_enablePin;
    //volatile uint32_t m_pasosRestantes;
    bool m_nivelStep;

public:
    DRV8825(Gpio& stepPin, Gpio& dirPin, Gpio* enablePin = nullptr);

    uint8_t m_cambio;
    void init(bool dirSentido = true);

    // Inicia un movimiento de N pasos
    void moverPasos();

    // Método a llamar dentro de la interrupción del CTimer
    void atenderInterrupcion(void);

    bool estaMoviendose(void) const { return m_stepPin.GetPin();}
};


#endif /* MODULOS_DRV8825_DRV8825_H_ */
