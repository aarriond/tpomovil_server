
#ifndef MODULOS_CTIMER_CTIMER_H_
#define MODULOS_CTIMER_CTIMER_H_

#include "main.h"

typedef void (*ctimer_callback_t)(void);

void CTimer0_Init(uint32_t f_cpu_mhz);                  // Prepara el timer (cuenta en us)
void CTimer0_Config(uint32_t periodo_us, ctimer_callback_t callback);
void CTimer0_SetPeriodo(uint32_t periodo_us);           // Cambia la velocidad en caliente
void CTimer0_Start(void);
void CTimer0_Stop(void);

#endif
