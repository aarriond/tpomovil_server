#ifndef MAIN_H
#define MAIN_H

#include "seniales_vehiculo.h"
#include "mde_auto.h"
#include "mde_combustible.h"
#include "mde_motor.h"
#include "mde_caja.h"

void tick_timers(void);
void ejecutar_ciclo(
    SenialesVehiculo& seniales,
    mde_auto_t& autoMde,
    mde_combustible_t& combMde,
    mde_motor_t& motorMde,
    mde_caja_t& cajaMde
);

#endif /* MAIN_H */