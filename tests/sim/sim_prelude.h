/*
 * sim_prelude.h
 *
 * Se incluye antes que cualquier otro archivo en todas las unidades de compilación de los
 * tests (-include). Hace tres cosas:
 *  1. Reemplaza tipos.h: en la PC los tipos tienen que venir de <stdint.h>, si no chocan con la
 *     biblioteca estándar. (En la placa tipos.h define int8_t como char, que en ARM es unsigned.)
 *  2. Incluye el LPC845.h original, sin modificarlo.
 *  3. Redefine las macros de los periféricos (GPIO, PINT, SysTick, ...) para que apunten a los
 *     periféricos simulados de sim_regs.h en lugar de a las direcciones reales.
 */

#ifndef SIM_PRELUDE_H_
#define SIM_PRELUDE_H_

#ifdef __cplusplus

#define TIPOS_H_ // el tipos.h original queda vacío
#include <stdint.h>
#define __I volatile const
#define __O volatile
#define __IO volatile

#include "../../TPOmovil/src/firmware/LPC845.h"
#include "sim_regs.h"

#endif

#endif /* SIM_PRELUDE_H_ */
