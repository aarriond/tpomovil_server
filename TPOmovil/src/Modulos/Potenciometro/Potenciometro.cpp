#include "Potenciometro.h"

 Potenciometro* g_pote = nullptr;

void Potenciometro::HandlerTimerPote(void)
{
    if (s_pote != nullptr)
    {
        s_pote->Actualizar(); // Ahora compila sin error porque es miembro de la clase
    }
}

Potenciometro::Potenciometro(uint32_t tiempoMuestreo,
                             Timer::bases_t base)
    : m_timer(HandlerTimerPote, base),
      m_tiempo(tiempoMuestreo),
      m_valor(0)
{
    g_pote = this;

    InicializarADC();

    m_valor = LeerADC();

    m_timer.TimerStart(m_tiempo);
}


// ---------- Configuración ADC ----------

void Potenciometro::InicializarADC(void)
{
    SYSCON->PDRUNCFG       &= ~SYSCON_PDRUNCFG_ADC_MASK;
    SYSCON->SYSAHBCLKCTRL0 |=  SYSCON_SYSAHBCLKCTRL0_ADC_MASK;
    SYSCON->ADCCLKSEL = 0;
    SYSCON->ADCCLKDIV = 1;

    SYSCON->SYSAHBCLKCTRL0 |=  (1 << 7);
    SWM0->PINENABLE0       &= ~(1 << (1 + 14));    // ADC_1 = PIO0_6
    SYSCON->SYSAHBCLKCTRL0 &= ~(1 << 7);

    ADC0->CTRL = 0;
    ADC0->CTRL |= 10;

    ADC0->SEQ_CTRL[0] = 0;
    ADC0->SEQ_CTRL[0] |= (1 << 1);      // canal 1
    ADC0->SEQ_CTRL[0] |= (1 << 31);     // habilitar secuencia
}


// ---------- Lectura ADC ----------

uint32_t Potenciometro::LeerADC(void)
{
    ADC0->SEQ_CTRL[0] |= (1 << 26);                 // START
    while (!(ADC0->SEQ_GDAT[0] & (1u << 31))) { }   // DATAVALID

    return (ADC0->SEQ_GDAT[0] >> 4) & 0xFFF;
}


// ---------- Actualización ----------

void Potenciometro::Actualizar(void)
{
    m_valor = LeerADC();

    m_timer.TimerStart(m_tiempo);
}


void Potenciometro::Atender(void)
{
    m_timer.TmrEvent();
}


int32_t Potenciometro::GetValor(void) const
{
    return m_valor;
}
