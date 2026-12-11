#ifndef MDE_COMBUSTIBLE_H
#define MDE_COMBUSTIBLE_H

#include "seniales_vehiculo.h"

enum estado_combustible_t 
{
    SIN_MEDIDA = 0,
    SOBRELLENADO,
    CARGADO,
    RESERVA,
    VACIO,
    ERROR_MEDICION,
    CANTIDAD_ESTADOS_COMBUSTIBLE
};

struct mde_combustible_t 
{
    int estado;
};

void mde_combustible_init(mde_combustible_t& mde, SenialesVehiculo& seniales);
void mde_combustible_update(mde_combustible_t& mde, SenialesVehiculo& seniales);

#endif /* MDE_COMBUSTIBLE_H */