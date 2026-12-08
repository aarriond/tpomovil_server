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
    void Atender(void);

public:
    Potenciometro(uint32_t tiempoMuestreo, Timer::bases_t base = Timer::DEC);
    void Actualizar(void); //este método debería ser privado, porque si no cualquier objeto puede actualizar el valor del ADC. lo cambié, pero hay un método estático definido fuera de la clase que lo llama y no lo encuentra. por eso lo dejé como estaba. revisar
    int32_t GetValor(void) const;
    ~Potenciometro();
};

#endif
