#include "mde_auto.h"
#include <iostream>


static void accion(void (*fn)(mde_auto_t&), mde_auto_t& mde) {
    if (fn != 0) {
        fn(mde);
    }
}

static void act_inicializar_auto(mde_auto_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->s_autoEnMarcha = false;
        mde.seniales->e_displayError = false;
    }
    std::cout << "[AUTO] m_inicializarAuto()\n";
}

static void act_arrancar_auto(mde_auto_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->s_autoEnMarcha = true;
    }
    std::cout << "[AUTO] m_arrancar()\n";
}

static void act_avisar_no_listo(mde_auto_t& /*mde*/) {
    std::cout << "[AUTO] m_avisarNoListo()\n";
}

static void act_apagar_auto(mde_auto_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->s_autoEnMarcha = false;
    }
    std::cout << "[AUTO] m_apagar()\n";
}

static void act_entrar_falla(mde_auto_t& mde) {
    mde.esperandoDisplayError = true;
    mde.tmrDisplayError.TimerStart(5);
    if (mde.seniales != 0) {
        mde.seniales->s_autoEnMarcha = false;
    }
    std::cout << "[AUTO] t_displayError_005_S() -> m_displayError() -> m_apagar()\n";
}

static void act_borrar_error(mde_auto_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->e_displayError    = false;
        mde.seniales->s_errorDetectado  = false;
        mde.seniales->s_errorMedicion   = false;
        mde.seniales->s_errorCombustion = false;
    }
    std::cout << "[AUTO] m_borrarError()\n";
}


static int comprobar_apagado_auto(mde_auto_t& mde, SenialesVehiculo& s) {
    s.s_autoEnMarcha = false;

    if (s.s_ordenEncendido && s.s_isReadyArranque) {
        accion(&act_arrancar_auto, mde);
        return EN_MARCHA;
    }
    if (s.s_ordenEncendido && !s.s_isReadyArranque) {
        accion(&act_avisar_no_listo, mde);
    }
    return APAGADO_AUTO;
}

static int comprobar_en_marcha(mde_auto_t& mde, SenialesVehiculo& s) {
    s.s_autoEnMarcha = true;

    if (s.s_errorDetectado) {
        accion(&act_entrar_falla, mde);
        return FALLA;
    }
    if (s.s_ordenApagado || s.s_combustibleVacio) {
        accion(&act_apagar_auto, mde);
        return APAGADO_AUTO;
    }
    return EN_MARCHA;
}

static int comprobar_falla(mde_auto_t& mde, SenialesVehiculo& s) {
    s.s_autoEnMarcha = false;

    if (s.e_displayError) {
        accion(&act_borrar_error, mde);
        return APAGADO_AUTO;
    }
    return FALLA;
}

typedef int (*estado_auto_fn)(mde_auto_t&, SenialesVehiculo&);

static estado_auto_fn tabla_estados_auto[CANTIDAD_ESTADOS_AUTO] = {
    comprobar_apagado_auto,
    comprobar_en_marcha,
    comprobar_falla
};


mde_auto_t::mde_auto_t()
    : estado(APAGADO_AUTO),
      esperandoDisplayError(false),
      seniales(0)
{
    tmrDisplayError = Timer(Timer::SEG);
    tmrDisplayError.TimerStop();
}


void mde_auto_t::init(SenialesVehiculo& sen) {
    seniales = &sen;
    estado = APAGADO_AUTO;
    esperandoDisplayError = false;
    tmrDisplayError.TimerStop();

    accion(&act_inicializar_auto, *this);
}


void mde_auto_t::update() {
    if (seniales == 0) {
        return; // sin señales 
    }

    SenialesVehiculo& s = *seniales;

    
    s.s_errorDetectado = s.s_errorDetectado || s.s_errorMedicion || s.s_errorCombustion;

    
    if (esperandoDisplayError && !tmrDisplayError) {
        esperandoDisplayError = false;
        s.e_displayError = true;
    }

    
    if (estado < APAGADO_AUTO || estado >= CANTIDAD_ESTADOS_AUTO) {
        estado = APAGADO_AUTO;
    }

    
    estado = tabla_estados_auto[estado](*this, s);
}