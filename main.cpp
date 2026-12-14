#include "mde_auto.h"
#include "mde_caja.h"
#include "mde_motor.h"
#include "mde_combustible.h"
#include "seniales_vehiculo.h"


// entradas 

static void leer_entradas(SenialesVehiculo& s) {
    
    (void)s;
}


//salidas 

static void aplicar_salidas(const SenialesVehiculo& s,
                            const mde_auto_t&        auto_mde,
                            const mde_caja_t&        caja_mde,
                            const mde_motor_t&       motor_mde,
                            const mde_combustible_t& comb_mde) {
    
    (void)s;
    (void)auto_mde;
    (void)caja_mde;
    (void)motor_mde;
    (void)comb_mde;
}

int main() {
    SenialesVehiculo seniales;

    // Inicialización de las cuatro mdes
    mde_auto_t        mde_auto;
    mde_auto.init(seniales);

    mde_caja_t        mde_caja;
    mde_caja.init(seniales);

    mde_motor_t       mde_motor;
    mde_motor.init(seniales);

    mde_combustible_t mde_combustible;
    mde_combustible.init(seniales);

   
    while (true) {
        leer_entradas(seniales);          // 1) leer entradas
        mde_combustible.update();         // 2) combustible 
        mde_auto.update();                // 3) auto 
        mde_caja.update();                // 4) caja
        mde_motor.update();               // 5) motor 
        aplicar_salidas(seniales,mde_auto, mde_caja, mde_motor, mde_combustible); // 6) salidas
    }

    return 0;
}