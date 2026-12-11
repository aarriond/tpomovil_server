#ifndef SENIALES_VEHICULO_H
#define SENIALES_VEHICULO_H

struct SenialesVehiculo 
{
    bool s_ordenEncendido        = false;
    bool s_ordenApagado          = false;
    bool s_isReadyArranque       = false;

    // entradas de combustible
    double medida                = 0.0;
    bool s_nivelAnomalo          = false;

    // entradas del motor
    bool s_finPaso               = false;
    bool s_interrupcionSecuencia = false;

    // entradas de la caja
    bool s_subirSelectora        = false;
    bool s_bajarSelectora        = false;
    bool s_cajaDetenida          = false;
    bool s_freno                 = false;
    bool s_subirMarcha           = false;
    bool s_bajarMarcha           = false;
    bool s_activarCrucero        = false;
    bool s_desactivarCrucero     = false;
    bool s_acelerando            = false;

    // comunicacion y eventos entre las 4 mde
    bool s_autoEnMarcha          = false;
    bool s_combustibleVacio      = false;
    bool s_errorMedicion         = false;
    bool s_errorCombustion       = false;
    bool s_errorDetectado        = false;
    bool e_displayError          = false;
};

#endif /* SENALES_VEHICULO_H */