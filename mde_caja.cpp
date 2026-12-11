#include "mde_caja.h"
#include <iostream>

typedef int (*estado_caja_fn)(mde_caja_t& mde, SenialesVehiculo& seniales);

static void accion(void (*fn)(void)) {
    if (fn != 0) {
        fn();
    }
}

// acciones puntuales de la caja
static void act_apagar_caja(void) {
    std::cout << "[CAJA] m_apagarCaja()\n";
}

static void act_desacoplar_caja(void) {
    std::cout << "[CAJA] m_desacoplar()\n";
}

static void act_engranar_primera(void) {
    std::cout << "[CAJA] m_engranarPrimera()\n";
}

static void act_engranar_reversa(void) {
    std::cout << "[CAJA] m_engranarReversa()\n";
}

static void act_subir_marcha(void) {
    std::cout << "[CAJA] m_subirMarcha()\n";
}

static void act_bajar_marcha(void) {
    std::cout << "[CAJA] m_bajarMarcha()\n";
}

static void act_activar_crucero(void) {
    std::cout << "[CAJA] m_activarCrucero()\n";
}

static void act_cancelar_crucero(void) {
    std::cout << "[CAJA] m_cancelarCrucero()\n";
}

static void act_cancelar_y_neutro(void) {
    act_cancelar_crucero();
    act_desacoplar_caja();
}

// comprobacion del estado APAGADA
static int comprobar_apagada_caja(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_autoEnMarcha) {
        accion(&act_desacoplar_caja);
        return NEUTRO;
    }
    return APAGADA;
}

// comprobacion del estado NEUTRO
static int comprobar_neutro(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_subirSelectora && seniales.s_cajaDetenida && seniales.s_freno) {
        accion(&act_engranar_primera);
        return PRIMERA_VELOCIDAD;
    }
    if (seniales.s_bajarSelectora && seniales.s_cajaDetenida && seniales.s_freno) {
        accion(&act_engranar_reversa);
        return MARCHA_ATRAS;
    }
    return NEUTRO;
}

// comprobacion del estado PRIMERA_VELOCIDAD
static int comprobar_primera_velocidad(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_bajarSelectora) {
        accion(&act_desacoplar_caja);
        return NEUTRO;
    }
    if (seniales.s_subirMarcha) {
        accion(&act_subir_marcha);
        return SEGUNDA_VELOCIDAD;
    }
    return PRIMERA_VELOCIDAD;
}

// comprobacion del estado SEGUNDA_VELOCIDAD
static int comprobar_segunda_velocidad(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_bajarSelectora) {
        accion(&act_desacoplar_caja);
        return NEUTRO;
    }
    if (seniales.s_subirMarcha) {
        accion(&act_subir_marcha);
        return TERCERA_VELOCIDAD;
    }
    if (seniales.s_bajarMarcha) {
        accion(&act_bajar_marcha);
        return PRIMERA_VELOCIDAD;
    }
    return SEGUNDA_VELOCIDAD;
}

// comprobacion del estado TERCERA_VELOCIDAD
static int comprobar_tercera_velocidad(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_bajarSelectora) {
        accion(&act_desacoplar_caja);
        return NEUTRO;
    }
    if (seniales.s_subirMarcha) {
        accion(&act_subir_marcha);
        return CUARTA_VELOCIDAD;
    }
    if (seniales.s_bajarMarcha) {
        accion(&act_bajar_marcha);
        return SEGUNDA_VELOCIDAD;
    }
    return TERCERA_VELOCIDAD;
}

// comprobacion del estado CUARTA_VELOCIDAD
static int comprobar_cuarta_velocidad(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_bajarSelectora) {
        accion(&act_desacoplar_caja);
        return NEUTRO;
    }
    if (seniales.s_bajarMarcha) {
        accion(&act_bajar_marcha);
        return TERCERA_VELOCIDAD;
    }
    if (seniales.s_activarCrucero && seniales.s_acelerando &&
        !seniales.s_freno && !seniales.s_bajarMarcha) {
        accion(&act_activar_crucero);
        return CUARTA_CRUCERO;
    }
    return CUARTA_VELOCIDAD;
}

// comprobacion del estado CUARTA_CRUCERO
static int comprobar_cuarta_crucero(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_bajarSelectora) {
        accion(&act_cancelar_y_neutro);
        return NEUTRO;
    }
    if (seniales.s_desactivarCrucero || seniales.s_freno) {
        accion(&act_cancelar_crucero);
        return CUARTA_VELOCIDAD;
    }
    return CUARTA_CRUCERO;
}

// comprobacion del estado MARCHA_ATRAS
static int comprobar_marcha_atras(mde_caja_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_bajarSelectora || seniales.s_subirSelectora) {
        accion(&act_desacoplar_caja);
        return NEUTRO;
    }
    return MARCHA_ATRAS;
}

static estado_caja_fn tabla_estados_caja[CANTIDAD_ESTADOS_CAJA] = {
    comprobar_apagada_caja,
    comprobar_neutro,
    comprobar_primera_velocidad,
    comprobar_segunda_velocidad,
    comprobar_tercera_velocidad,
    comprobar_cuarta_velocidad,
    comprobar_cuarta_crucero,
    comprobar_marcha_atras
};

void mde_caja_init(mde_caja_t& mde, SenialesVehiculo& seniales) {
    mde.estado = APAGADA;
    accion(&act_apagar_caja);
}

void mde_caja_update(mde_caja_t& mde, SenialesVehiculo& seniales) {
    if (mde.estado != APAGADA && !seniales.s_autoEnMarcha) {
        accion(&act_apagar_caja);
        mde.estado = APAGADA;
        return;
    }

    if (mde.estado < APAGADA || mde.estado >= CANTIDAD_ESTADOS_CAJA) {
        mde.estado = APAGADA;
    }

    switch (mde.estado) {
        case APAGADA:
        case NEUTRO:
        case PRIMERA_VELOCIDAD:
        case SEGUNDA_VELOCIDAD:
        case TERCERA_VELOCIDAD:
        case CUARTA_VELOCIDAD:
        case CUARTA_CRUCERO:
        case MARCHA_ATRAS:
            mde.estado = tabla_estados_caja[mde.estado](mde, seniales);
            break;
        default:
            mde.estado = APAGADA;
            break;
    }
}