#include "mde_motor.h"
#include <iostream>

typedef int (*estado_motor_fn)(mde_motor_t& mde, SenialesVehiculo& seniales);

static SenialesVehiculo* p_seniales_motor = 0;

static void accion(void (*fn)(void)) {
    if (fn != 0) {
        fn();
    }
}

// acciones puntuales del motor
static void act_detener_motor(void) {
    std::cout << "[MOTOR] m_detenerMotor()\n";
}

static void act_arrancar_motor(void) {
    std::cout << "[MOTOR] m_arrancarMotor()\n";
}

static void act_avanzar_paso(void) {
    std::cout << "[MOTOR] m_avanzarPaso()\n";
}

static void act_falla_combustion(void) {
    if (p_seniales_motor != 0) {
        p_seniales_motor->s_errorCombustion = true;
    }
    std::cout << "[MOTOR] m_detenerMotor() + m_avisarFallaCombustion()\n";
}

static int evaluar_tiempo(SenialesVehiculo& seniales, int estado_actual, int siguiente_estado) {
    if (!seniales.s_autoEnMarcha) {
        accion(&act_detener_motor);
        return APAGADO_MOTOR;
    }
    if (seniales.s_interrupcionSecuencia && seniales.s_autoEnMarcha) {
        accion(&act_falla_combustion);
        return ERROR_COMBUSTION;
    }
    if (seniales.s_finPaso) {
        accion(&act_avanzar_paso);
        return siguiente_estado;
    }
    return estado_actual;
}

// comprobacion del estado APAGADO_MOTOR
static int comprobar_apagado_motor(mde_motor_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (seniales.s_autoEnMarcha) {
        accion(&act_arrancar_motor);
        return ADMISION;
    }
    return APAGADO_MOTOR;
}

// comprobacion del estado ADMISION
static int comprobar_admision(mde_motor_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    return evaluar_tiempo(seniales, ADMISION, COMPRESION);
}

// comprobacion del estado COMPRESION
static int comprobar_compresion(mde_motor_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    return evaluar_tiempo(seniales, COMPRESION, EXPLOSION);
}

// comprobacion del estado EXPLOSION
static int comprobar_explosion(mde_motor_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    return evaluar_tiempo(seniales, EXPLOSION, ESCAPE);
}

// comprobacion del estado ESCAPE
static int comprobar_escape(mde_motor_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    return evaluar_tiempo(seniales, ESCAPE, ADMISION);
}

// comprobacion del estado ERROR_COMBUSTION
static int comprobar_error_combustion(mde_motor_t& mde, SenialesVehiculo& seniales) {
    (void)mde;
    if (!seniales.s_autoEnMarcha) {
        seniales.s_errorCombustion = false;
        return APAGADO_MOTOR;
    }
    return ERROR_COMBUSTION;
}

static estado_motor_fn tabla_estados_motor[CANTIDAD_ESTADOS_MOTOR] = {
    comprobar_apagado_motor,
    comprobar_admision,
    comprobar_compresion,
    comprobar_explosion,
    comprobar_escape,
    comprobar_error_combustion
};

void mde_motor_init(mde_motor_t& mde, SenialesVehiculo& seniales) {
    p_seniales_motor = &seniales;
    seniales.s_errorCombustion = false;
    mde.estado = APAGADO_MOTOR;
    accion(&act_detener_motor);
}

void mde_motor_update(mde_motor_t& mde, SenialesVehiculo& seniales) {
    p_seniales_motor = &seniales;

    if (mde.estado < APAGADO_MOTOR || mde.estado >= CANTIDAD_ESTADOS_MOTOR) {
        mde.estado = APAGADO_MOTOR;
    }

    switch (mde.estado) {
        case APAGADO_MOTOR:
        case ADMISION:
        case COMPRESION:
        case EXPLOSION:
        case ESCAPE:
        case ERROR_COMBUSTION:
            mde.estado = tabla_estados_motor[mde.estado](mde, seniales);
            break;
        default:
            mde.estado = APAGADO_MOTOR;
            break;
    }
}