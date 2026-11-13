#include "CTimer.h"

static ctimer_callback_t g_callback = nullptr;

extern "C" void CTIMER0_IRQHandler(void) {
    if (CTIMER0->IR & 1) {
        CTIMER0->IR = 1;                      // limpiar flag
        if (g_callback) g_callback();
    }
}

void CTimer0_Init(uint32_t f_cpu_mhz) {
    // Reloj y reset del periférico (CTIMER0 = bit 25 de los registros 0)
    SYSCON->SYSAHBCLKCTRL0 |= (1 << 25);
    SYSCON->PRESETCTRL0 &= ~(1 << 25);
    SYSCON->PRESETCTRL0 |=  (1 << 25);

    CTIMER0->TCR = 0;                   // Detenido
    CTIMER0->PR  = f_cpu_mhz - 1;       // 1 cuenta = 1 us

    NVIC->ISER[0] = (1 << 23);
}

void CTimer0_Config(uint32_t periodo_us, ctimer_callback_t callback) {
    g_callback = callback;
    CTIMER0->MR[0] = periodo_us;
    CTIMER0->MCR   = (1 << 0) | (1 << 1);   // MR0: interrupción + reset del contador
}

void CTimer0_SetPeriodo(uint32_t periodo_us) {
    CTIMER0->MR[0] = periodo_us;
    if (CTIMER0->TC >= periodo_us) {
        CTIMER0->TC = 0;                // Evita esperar el desborde de 32 bits
    }
}

void CTimer0_Start(void) {
    CTIMER0->TCR = (1 << 0);            // CEN = 1
}

void CTimer0_Stop(void) {
    CTIMER0->TCR = 0;
}
