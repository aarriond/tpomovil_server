#include "mde_motor.h"
#include <iostream>


static void accion(void (*fn)(mde_motor_t&), mde_motor_t& mde) {
    if (fn != 0) {
        fn(mde);
    }
}

static void act_detener_motor(mde_motor_t& /*mde*/) {
    std::cout << "[MOTOR] m_detenerMotor()\n";
}

static void act_arrancar_motor(mde_motor_t& /*mde*/) {
    std::cout << "[MOTOR] m_arrancarMotor()\n";
}

static void act_avanzar_paso(mde_motor_t& /*mde*/) {
    std::cout << "[MOTOR] m_avanzarPaso()\n";
}

static void act_falla_combustion(mde_motor_t& mde) {
    if (mde.seniales != 0) {
        mde.seniales->s_errorCombustion = true;
    }
    std::cout << "[MOTOR] m_detenerMotor() + m_avisarFallaCombustion()\n";
}


static int evaluar_tiempo(mde_motor_t& mde,
                          SenialesVehiculo& s,
                          int estado_actual,
                          int siguiente_estado) {
    if (!s.s_autoEnMarcha) {
        accion(&act_detener_motor, mde);
        return APAGADO_MOTOR;
    }
    if (s.s_interrupcionSecuencia && s.s_autoEnMarcha) {
        accion(&act_falla_combustion, mde);
        return ERROR_COMBUSTION;
    }
    if (s.s_finPaso) {
        accion(&act_avanzar_paso, mde);
        return siguiente_estado;
    }
    return estado_actual;
}


static int comprobar_apagado_motor(mde_motor_t& mde, SenialesVehiculo& s) {
    if (s.s_autoEnMarcha) {
        accion(&act_arrancar_motor, mde);
        return ADMISION;
    }
    return APAGADO_MOTOR;
}

static int comprobar_admision(mde_motor_t& mde, SenialesVehiculo& s) {
    return evaluar_tiempo(mde, s, ADMISION, COMPRESION);
}

static int comprobar_compresion(mde_motor_t& mde, SenialesVehiculo& s) {
    return evaluar_tiempo(mde, s, COMPRESION, EXPLOSION);
}

static int comprobar_explosion(mde_motor_t& mde, SenialesVehiculo& s) {
    return evaluar_tiempo(mde, s, EXPLOSION, ESCAPE);
}

static int comprobar_escape(mde_motor_t& mde, SenialesVehiculo& s) {
    return evaluar_tiempo(mde, s, ESCAPE, ADMISION);
}

static int comprobar_error_combustion(mde_motor_t& mde, SenialesVehiculo& s) {
    (void)mde;
    if (!s.s_autoEnMarcha) {
        s.s_errorCombustion = false;
        return APAGADO_MOTOR;
    }
    return ERROR_COMBUSTION;
}

typedef int (*estado_motor_fn)(mde_motor_t&, SenialesVehiculo&);

static estado_motor_fn tabla_estados_motor[CANTIDAD_ESTADOS_MOTOR] = {
    comprobar_apagado_motor,
    comprobar_admision,
    comprobar_compresion,
    comprobar_explosion,
    comprobar_escape,
    comprobar_error_combustion
};


mde_motor_t::mde_motor_t()
    : estado(APAGADO_MOTOR),
      seniales(0)
{
}


void mde_motor_t::init(SenialesVehiculo& sen) {
    seniales = &sen;
    sen.s_errorCombustion = false;
    estado = APAGADO_MOTOR;
    accion(&act_detener_motor, *this);
}


void mde_motor_t::update() {
    if (seniales == 0) {
        return; // sin señales asociadas, no hay nada que hacer
    }

    SenialesVehiculo& s = *seniales;

    if (estado < APAGADO_MOTOR || estado >= CANTIDAD_ESTADOS_MOTOR) {
        estado = APAGADO_MOTOR;
    }

    estado = tabla_estados_motor[estado](*this, s);
}