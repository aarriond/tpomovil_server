#ifndef MDE_MOTOR_H
#define MDE_MOTOR_H

#include "seniales_vehiculo.h"

enum estado_motor_t
{
    APAGADO_MOTOR = 0,
    ADMISION,
    COMPRESION,
    EXPLOSION,
    ESCAPE,
    ERROR_COMBUSTION,
    CANTIDAD_ESTADOS_MOTOR
};

struct mde_motor_t
{
    int estado;

    
    SenialesVehiculo* seniales;

    
    mde_motor_t();

    
    void init(SenialesVehiculo& sen);

    
    void update();
};

#endif /* MDE_MOTOR_H */