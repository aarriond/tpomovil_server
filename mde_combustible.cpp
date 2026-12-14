#include "mde_combustible.h"
#include <iostream>

static void accion(void (*fn)(mde_combustible_t&), mde_combustible_t& mde) {
    if (fn != 0) {
        fn(mde);
    }
}

static void act_reiniciar_medicion(mde_combustible_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->s_errorMedicion = false;
    }
    std::cout << "[COMBUSTIBLE] m_reiniciarMedicion()\n";
}

static void act_informar_nivel(mde_combustible_t& /*mde*/) {
    std::cout << "[COMBUSTIBLE] m_informarNivel()\n";
}

static void act_avisar_error_medicion(mde_combustible_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->s_errorMedicion = true;
    }
    std::cout << "[COMBUSTIBLE] m_avisarErrorMedicion()\n";
}


static int comprobar_sin_medida(mde_combustible_t& mde, SenialesVehiculo& s) {
    if (s.medida > 100.0) {
        accion(&act_informar_nivel, mde);
        return SOBRELLENADO;
    }
    if (s.medida >= 20.0 && s.medida <= 100.0) {
        accion(&act_informar_nivel, mde);
        return CARGADO;
    }
    if (s.medida > 0.0 && s.medida < 20.0) {
        accion(&act_informar_nivel, mde);
        return RESERVA;
    }
    if (s.medida == 0.0) {
        accion(&act_informar_nivel, mde);
        return VACIO;
    }
    return SIN_MEDIDA;
}

static int comprobar_sobrellenado(mde_combustible_t& mde, SenialesVehiculo& s) {
    if (s.s_nivelAnomalo && s.s_autoEnMarcha) {
        accion(&act_avisar_error_medicion, mde);
        return ERROR_MEDICION;
    }
    if (s.medida <= 95.0) {
        accion(&act_informar_nivel, mde);
        return CARGADO;
    }
    return SOBRELLENADO;
}

static int comprobar_cargado(mde_combustible_t& mde, SenialesVehiculo& s) {
    if (s.s_nivelAnomalo && s.s_autoEnMarcha) {
        accion(&act_avisar_error_medicion, mde);
        return ERROR_MEDICION;
    }
    if (s.medida > 100.0) {
        accion(&act_informar_nivel, mde);
        return SOBRELLENADO;
    }
    if (s.medida < 20.0) {
        accion(&act_informar_nivel, mde);
        return RESERVA;
    }
    return CARGADO;
}

static int comprobar_reserva(mde_combustible_t& mde, SenialesVehiculo& s) {
    if (s.s_nivelAnomalo && s.s_autoEnMarcha) {
        accion(&act_avisar_error_medicion, mde);
        return ERROR_MEDICION;
    }
    if (s.medida >= 25.0) {
        accion(&act_informar_nivel, mde);
        return CARGADO;
    }
    if (s.medida <= 0.0) {
        accion(&act_informar_nivel, mde);
        return VACIO;
    }
    return RESERVA;
}

static int comprobar_vacio(mde_combustible_t& mde, SenialesVehiculo& s) {
    if (s.medida >= 5.0) {
        accion(&act_informar_nivel, mde);
        return RESERVA;
    }
    if (s.medida == 0.0) {
        accion(&act_informar_nivel, mde);
        return SIN_MEDIDA;
    }
    return VACIO;
}

static int comprobar_error_medicion(mde_combustible_t& mde, SenialesVehiculo& s) {
    if (!s.s_autoEnMarcha) {
        accion(&act_reiniciar_medicion, mde);
        return VACIO;
    }
    return ERROR_MEDICION;
}

typedef int (*estado_combustible_fn)(mde_combustible_t&, SenialesVehiculo&);

static estado_combustible_fn tabla_estados_combustible[CANTIDAD_ESTADOS_COMBUSTIBLE] = {
    comprobar_sin_medida,
    comprobar_sobrellenado,
    comprobar_cargado,
    comprobar_reserva,
    comprobar_vacio,
    comprobar_error_medicion
};


mde_combustible_t::mde_combustible_t()
    : estado(SIN_MEDIDA),
      seniales(0)
{
}


void mde_combustible_t::init(SenialesVehiculo& sen) {
    seniales = &sen;
    sen.s_combustibleVacio = false;
    estado = SIN_MEDIDA;
    accion(&act_reiniciar_medicion, *this);
}


void mde_combustible_t::update() {
    if (seniales == 0) {
        return; // sin señales 
    }

    SenialesVehiculo& s = *seniales;

    
    if (estado < SIN_MEDIDA || estado >= CANTIDAD_ESTADOS_COMBUSTIBLE) {
        estado = SIN_MEDIDA;
    }

   
    estado = tabla_estados_combustible[estado](*this, s);

   
    s.s_combustibleVacio = (estado == VACIO);
}