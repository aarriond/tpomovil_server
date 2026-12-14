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

   
    SenialesVehiculo* seniales;

   
    mde_combustible_t();

    
    void init(SenialesVehiculo& sen);

    
    void update();
};

#endif /* MDE_COMBUSTIBLE_H */IBLE_H */