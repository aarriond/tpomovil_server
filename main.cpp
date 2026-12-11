#include "main.h"

int main(void) {
    SenialesVehiculo seniales;
    mde_auto_t autoMde;
    mde_combustible_t combMde;
    mde_motor_t motorMde;
    mde_caja_t cajaMde;

    mde_combustible_init(combMde, seniales);
    mde_auto_init(autoMde, seniales);
    mde_motor_init(motorMde, seniales);
    mde_caja_init(cajaMde, seniales);

    seniales.medida = 60.0;
    seniales.s_ordenEncendido = true;
    seniales.s_isReadyArranque = true;
    ejecutar_ciclo(seniales, autoMde, combMde, motorMde, cajaMde);

    seniales.s_ordenEncendido = false;
    seniales.s_finPaso = true;
    seniales.s_subirSelectora = true;
    seniales.s_cajaDetenida = true;
    seniales.s_freno = true;
    ejecutar_ciclo(seniales, autoMde, combMde, motorMde, cajaMde);

    seniales.s_interrupcionSecuencia = true;
    ejecutar_ciclo(seniales, autoMde, combMde, motorMde, cajaMde);
    seniales.s_interrupcionSecuencia = false;

    for (int i = 0; i < 5000; ++i) {
        tick_timers();
        ejecutar_ciclo(seniales, autoMde, combMde, motorMde, cajaMde);
    }

    return 0;
}