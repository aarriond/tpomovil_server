#include "mde_auto.h"
#include <iostream>

typedef int (*estado_auto_fn)(mde_auto_t& mde, SenialesVehiculo& seniales);

static mde_auto_t* p_mde_auto = 0;
static SenialesVehiculo* p_senales_auto = 0;

static void accion(void (*fn)(void)) {
    if (fn != 0) {
        fn();
    }
}

// acciones puntuales del auto
static void act_inicializar_auto(void) {
    if (p_seniales_auto != 0) {
        p_seniales_auto->s_autoEnMarcha = false;
        p_seniales_auto->e_displayError = false;
    }
    std::cout << "[AUTO] m_inicializarAuto()\n";
}

static void act_arrancar_auto(void) {
    if (p_seniales_auto != 0) {
        p_seniales_auto->s_autoEnMarcha = true;
    }
    std::cout << "[AUTO] m_arrancar()\n";
}

static void act_avisar_no_listo(void) {
    std::cout << "[AUTO] m_avisarNoListo()\n";
}

static void act_apagar_auto(void) {
    if (p_seniales_auto != 0) {
        p_seniales_auto->s_autoEnMarcha = false;
    }
    std::cout << "[AUTO] m_apagar()\n";
}

static void act_entrar_falla(void) {
    if (p_mde_auto != 0) {
        p_mde_auto->esperandoDisplayError = true;
        p_mde_auto->tmrDisplayError.TimerStart(5);
    }
    if (p_seniales_auto != 0) {
        p_seniales_auto->s_autoEnMarcha = false;
    }
    std::cout << "[AUTO] t_displayError_005_S() -> m_displayError() -> m_apagar()\n";
}

static void act_borrar_error(void) {
    if (p_seniales_auto != 0) {
        p_seniales_auto->e_displayError = false;
        p_seniales_auto->s_errorDetectado = false;
        p_seniales_auto->s_errorMedicion = false;
        p_seniales_auto->s_errorCombustion = false;
    }
    std::cout << "[AUTO] m_borrarError()\n";
}

// comprobacion del estado APAGADO_AUTO
static int comprobar_apagado_auto(mde_auto_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    senales.s_autoEnMarcha = false;

    // pasa a EN_MARCHA si hay orden de encendido y el sistema esta listo
    if (seniales.s_ordenEncendido && seniales.s_isReadyArranque) {
        accion(&act_arrancar_auto);
        return EN_MARCHA;
    }
    // avisa si piden encender pero aun no esta listo
    if (senales.s_ordenEncendido && !seniales.s_isReadyArranque) {
        accion(&act_avisar_no_listo);
    }
    return APAGADO_AUTO;
}

// comprobacion del estado EN_MARCHA
static int comprobar_en_marcha(mde_auto_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    senales.s_autoEnMarcha = true;

    // pasa a FALLA ante cualquier error detectado
    if (seniales.s_errorDetectado) {
        accion(&act_entrar_falla);
        return FALLA;
    }
    // vuelve a APAGADO_AUTO por orden de apagado o falta de combustible
    if (!seniales.s_errorDetectado && (seniales.s_ordenApagado || seniales.s_combustibleVacio)) {
        accion(&act_apagar_auto);
        return APAGADO_AUTO;
    }
    return EN_MARCHA;
}

// comprobacion del estado FALLA
static int comprobar_falla(mde_auto_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    senales.s_autoEnMarcha = false;

    // al vencer el temporizador y mostrarse el error, limpia y vuelve a APAGADO_AUTO
    if (senales.e_displayError) {
        accion(&act_borrar_error);
        return APAGADO_AUTO;
    }
    return FALLA;
}

static estado_auto_fn tabla_estados_auto[CANTIDAD_ESTADOS_AUTO] = {
    comprobar_apagado_auto,
    comprobar_en_marcha,
    comprobar_falla
};

void mde_auto_init(mde_auto_t& mde, SenialesVehiculo& seniales) {
    p_mde_auto = &mde;
    p_senales_auto = &senales;

    mde.tmrDisplayError = Timer(Timer::SEG);
    mde.tmrDisplayError.TimerStop();
    mde.esperandoDisplayError = false;
    mde.estado = APAGADO_AUTO;

    accion(&act_inicializar_auto);
}

void mde_auto_update(mde_auto_t& mde, SenialesVehiculo& seniales) {
    p_mde_auto = &mde;
    p_senales_auto = &senales;

    seniales.s_errorDetectado = seniales.s_errorDetectado || seniales.s_errorMedicion || seniales.s_errorCombustion;

    if (mde.esperandoDisplayError && !mde.tmrDisplayError) {
        mde.esperandoDisplayError = false;
        seniales.e_displayError = true;
    }

    if (mde.estado < APAGADO_AUTO || mde.estado >= CANTIDAD_ESTADOS_AUTO) {
        mde.estado = APAGADO_AUTO;
    }

    switch (mde.estado) {
        case APAGADO_AUTO:
        case EN_MARCHA:
        case FALLA:
            mde.estado = tabla_estados_auto[mde.estado](mde, seniales);
            break;
        default:
            mde.estado = APAGADO_AUTO;
            break;
    }
}