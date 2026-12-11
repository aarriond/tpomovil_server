#ifndef MDE_CAJA_H
#define MDE_CAJA_H

#include "seniales_vehiculo.h"

enum estado_caja_t {
    APAGADA = 0,
    NEUTRO,
    PRIMERA_VELOCIDAD,
    SEGUNDA_VELOCIDAD,
    TERCERA_VELOCIDAD,
    CUARTA_VELOCIDAD,
    CUARTA_CRUCERO,
    MARCHA_ATRAS,
    CANTIDAD_ESTADOS_CAJA
};

struct mde_caja_t 
{
    int estado;
};

void mde_caja_init(mde_caja_t& mde, SenialesVehiculo& seniales);
void mde_caja_update(mde_caja_t& mde, SenialesVehiculo& seniales);

#endif /* MDE_CAJA_H */