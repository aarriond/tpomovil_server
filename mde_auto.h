#ifndef MDE_AUTO_H
#define MDE_AUTO_H

#include "seniales_vehiculo.h"
#include "Timer.h"

enum estado_auto_t {
    APAGADO_AUTO = 0,
    EN_MARCHA,
    FALLA,
    CANTIDAD_ESTADOS_AUTO
};

struct mde_auto_t {
    int estado;
    Timer tmrDisplayError;
    bool esperandoDisplayError;
};

void mde_auto_init(mde_auto_t& mde, SenalesVehiculo& seniales);
void mde_auto_update(mde_auto_t& mde, SenalesVehiculo& seniales);

#endif /* MDE_AUTO_H */