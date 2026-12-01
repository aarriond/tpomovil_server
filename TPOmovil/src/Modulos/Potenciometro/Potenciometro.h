#ifndef POTENCIOMETRO_H_
#define POTENCIOMETRO_H_

#include "main.h"

class Potenciometro
{
private:
    Timer m_timer;
    uint32_t m_tiempo;
    int32_t m_valor;

    void InicializarADC(void);
    uint32_t LeerADC(void);

public:
    Potenciometro(uint32_t tiempoMuestreo,
                  Timer::bases_t base = Timer::DEC);

    void Actualizar(void);
    void Atender(void);

    int32_t GetValor(void) const;
};

#endif
