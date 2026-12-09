#include "mde_combustible.h"
#include <iostream>

typedef int (*estado_combustible_fn)(mde_combustible_t& mde, SenialesVehiculo& seniales);

static SenialesVehiculo* p_seniales_comb = 0;

static void accion(void (*fn)(void)) {
    if (fn != 0) {
        fn();
    }
}

// acciones puntuales de combustible
static void act_reiniciar_medicion(void) {
    if (p_seniales_comb != 0) {
        p_seniales_comb->s_errorMedicion = false;
    }
    std::cout << "[COMBUSTIBLE] m_reiniciarMedicion()\n";
}

static void act_informar_nivel(void) {
    std::cout << "[COMBUSTIBLE] m_informarNivel()\n";
}

static void act_avisar_error_medicion(void) {
    if (p_seniales_comb != 0) {
        p_seniales_comb->s_errorMedicion = true;
    }
    std::cout << "[COMBUSTIBLE] m_avisarErrorMedicion()\n";
}

// comprobacion del estado SIN_MEDIDA
static int comprobar_sin_medida(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.medida > 100.0) {
        accion(&act_informar_nivel);
        return SOBRELLENADO;
    }
    if (seniales.medida >= 20.0 && seniales.medida <= 100.0) {
        accion(&act_informar_nivel);
        return CARGADO;
    }
    if (seniales.medida > 0.0 && seniales.medida < 20.0) {
        accion(&act_informar_nivel);
        return RESERVA;
    }
    if (seniales.medida == 0.0) {
        accion(&act_informar_nivel);
        return VACIO;
    }
    return SIN_MEDIDA;
}

// comprobacion del estado SOBRELLENADO
static int comprobar_sobrellenado(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_nivelAnomalo && seniales.s_autoEnMarcha) {
        accion(&act_avisar_error_medicion);
        return ERROR_MEDICION;
    }
    if (seniales.medida <= 95.0) {
        accion(&act_informar_nivel);
        return CARGADO;
    }
    return SOBRELLENADO;
}

// comprobacion del estado CARGADO
static int comprobar_cargado(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_nivelAnomalo && seniales.s_autoEnMarcha) {
        accion(&act_avisar_error_medicion);
        return ERROR_MEDICION;
    }
    if (seniales.medida > 100.0) {
        accion(&act_informar_nivel);
        return SOBRELLENADO;
    }
    if (seniales.medida < 20.0) {
        accion(&act_informar_nivel);
        return RESERVA;
    }
    return CARGADO;
}

// comprobacion del estado RESERVA
static int comprobar_reserva(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_nivelAnomalo && seniales.s_autoEnMarcha) {
        accion(&act_avisar_error_medicion);
        return ERROR_MEDICION;
    }
    if (seniales.medida >= 25.0) {
        accion(&act_informar_nivel);
        return CARGADO;
    }
    if (seniales.medida <= 0.0) {
        accion(&act_informar_nivel);
        return VACIO;
    }
    return RESERVA;
}

// comprobacion del estado VACIO
static int comprobar_vacio(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.medida >= 5.0) {
        accion(&act_informar_nivel);
        return RESERVA;
    }
    if (seniales.medida == 0.0) {
        accion(&act_informar_nivel);
        return SIN_MEDIDA;
    }
    return VACIO;
}

// comprobacion del estado ERROR_MEDICION
static int comprobar_error_medicion(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (!seniales.s_autoEnMarcha) {
        accion(&act_reiniciar_medicion);
        return VACIO;
    }
    return ERROR_MEDICION;
}

static estado_combustible_fn tabla_estados_combustible[CANTIDAD_ESTADOS_COMBUSTIBLE] = {
    comprobar_sin_medida,
    comprobar_sobrellenado,
    comprobar_cargado,
    comprobar_reserva,
    comprobar_vacio,
    comprobar_error_medicion
};

void mde_combustible_init(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    p_seniales_comb = &seniales;
    seniales.s_combustibleVacio = false;
    mde.estado = SIN_MEDIDA;
    accion(&act_reiniciar_medicion);
}

void mde_combustible_update(mde_combustible_t& mde, SenialesVehiculo& seniales) {
    p_seniales_comb = &seniales;

    if (mde.estado < SIN_MEDIDA || mde.estado >= CANTIDAD_ESTADOS_COMBUSTIBLE) {
        mde.estado = SIN_MEDIDA;
    }

    switch (mde.estado) {
        case SIN_MEDIDA:
        case SOBRELLENADO:
        case CARGADO:
        case RESERVA:
        case VACIO:
        case ERROR_MEDICION:
            mde.estado = tabla_estados_combustible[mde.estado](mde, seniales);
            break;
        default:
            mde.estado = SIN_MEDIDA;
            break;
    }

    seniales.s_combustibleVacio = (mde.estado == VACIO);
}