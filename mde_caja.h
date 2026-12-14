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

   
    SenialesVehiculo* seniales;

    
    mde_caja_t();

   
    void init(SenialesVehiculo& sen);

   
    void update();
};

#endif /* MDE_CAJA_H */