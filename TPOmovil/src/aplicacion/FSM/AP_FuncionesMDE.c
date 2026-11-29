/********************************************************************************************************
 * Copyright (c) 2012-2020, Departamento de Ing. Electrónica, Facultad Regional Buenos Aires,
 * Universidad Tecnológica Nacional, República Argentina
 * Todos los derechos reservados.
 *
 * La redistribución y el uso en las formas de código fuente y binario, con o sin
 * modificaciones, están permitidos siempre que se cumplan las siguientes condiciones:
 *     1. Las redistribuciones del código fuente deben conservar el aviso de copyright
 *     anterior, esta lista de condiciones y el siguiente descargo de responsabilidad.
 *     2. Las redistribuciones en formato binario deben reproducir el aviso de copyright
 *     anterior, esta lista de condiciones y el siguiente descargo de responsabilidad en la
 *    documentación y/u otros materiales suministrados con la distribución.
 *
 * ESTE SOFTWARE SE SUMINISTRA POR LOS TITULARES “COMO ESTÁ” Y CUALQUIER GARANTÍAS EXPRESA
 * O IMPLÍCITA, INCLUYENDO, PERO NO LIMITADO A, LAS GARANTÍAS IMPLÍCITAS DE COMERCIALIZACIÓN Y
 * APTITUD PARA UN PROPÓSITO PARTICULAR SON RECHAZADAS. EN NINGÚN CASO LOS TITULARES O
 * COLABORADORES SERÁN RESPONSABLES POR NINGÚN DAÑO DIRECTO, INDIRECTO, INCIDENTAL, ESPECIAL,
 * EJEMPLAR O COSECUENCIAL (INCLUYENDO, PERO NO LIMITADO A, LA ADQUISICIÓN O SUSTITUCIÓN DE
 * BIENES O SERVICIOS; LA PÉRDIDA DE USO, DE DATOS O DE BENEFICIOS; O INTERRUPCIÓN DE LA
 * ACTIVIDAD EMPRESARIAL) O POR CUALQUIER TEORÍA DE RESPONSABILIDAD, YA SEA POR CONTRATO,
 * RESPONSABILIDAD ESTRICTA O AGRAVIO (INCLUYENDO NEGLIGENCIA O CUALQUIER OTRA CAUSA) QUE
 * SURJA DE CUALQUIER MANERA DEL USO DE ESTE SOFTWARE, INCLUSO SI SE HA ADVERTIDO DE LA
 * POSIBILIDAD DE TALES DAÑOS.
 ************************************************************************************************************/

/**
*	\file       AP_FuncionesMDE.c
*	\brief      Implementación de los eventos y temporizadores asociados a las máquinas de estados.
*	\details    Define las funciones de consulta de eventos compartidos, externos y calculados
*	            (s_*, e_*), así como el arranque y detención del temporizador t_displayError_005
*	            utilizado durante el estado FALLA de la FSM Auto.
*	\author     Grupo 2
*	\date       28-11-2026 21:18:13
*/

/************************************************************************************************************
 *** INCLUDES
 ************************************************************************************************************/
#include "../FSM/AP_FuncionesMDE.h"

#include "../FSM/AP_Depuracion.h"

/************************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
 ************************************************************************************************************/


/************************************************************************************************************
 *** MACROS PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** TIPOS DE DATOS PRIVADOS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** PROTOTIPO DE FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** TABLAS PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** VARIABLES GLOBALES PUBLICAS
 ************************************************************************************************************/

/************************************************************************************************************
 *** VARIABLES GLOBALES PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** FUNCIONES PRIVADAS AL MODULO
 ************************************************************************************************************/

/************************************************************************************************************
 *** FUNCIONES GLOBALES AL MODULO
 ************************************************************************************************************/

/*-------------------------------------------- EVENTOS ----------------------------------------------------*/

/**
*	\fn      int s_autoEnMarcha ( void )
*	\brief   Informa si el vehículo se encuentra encendido y en marcha.
*	\details Señal booleana de marcha global escrita exclusivamente por la FSM Auto
*	         (mediante m_arrancar(), m_apagar() y m_inicializarAuto()) y leída como
*	         evento compartido por MedidorCombustible, Motor y TransmisionCaja.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si el auto está en marcha; FALSE (0) si está apagado o en falla.
*/


int s_autoEnMarcha ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_combustibleVacio ( void )
*	\brief   Indica si el tanque de combustible se encuentra en estado VACIO.
*	\details Evento generado a partir de la FSM MedidorCombustible y consumido por la
*	         FSM Auto en EN_MARCHA para ordenar el apagado normal del vehículo cuando no
*	         existe una falla activa.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) mientras MedidorCombustible permanece en VACIO; FALSE (0) en otro estado.
*/


int s_combustibleVacio ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_errorDetectado ( void )
*	\brief   Indica si existe un código de falla activo en el sistema.
*	\details Evento calculado que resulta verdadero cuando la variable global CODIGOFALLA
*	         es distinta de 0 (E01 por falla de combustión o E02 por error de medición).
*	         MedidorCombustible y Motor cargan el primer código solo si CODIGOFALLA vale 0,
*	         y la FSM Auto lo limpia mediante m_borrarError() al salir de FALLA.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si CODIGOFALLA != 0; FALSE (0) cuando no hay fallas activas.
*/


int s_errorDetectado ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int e_displayError ( void )
*	\brief   Indica el vencimiento del temporizador de visualización de falla.
*	\details Evento generado al cumplirse los 5 segundos del temporizador t_displayError_005_S
*	         iniciado al ingresar al estado FALLA de la FSM Auto. Se descarta tras disparar
*	         la transición de retorno hacia APAGADO.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si venció el temporizador de 5 s; FALSE (0) mientras sigue contando o inactivo.
*/


int e_displayError ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_interrupcionSecuencia ( void )
*	\brief   Detecta la activación del pulsador de falla de la secuencia de combustión.
*	\details Evento originado en el pulsador de falla conectado a una interrupción externa
*	         (PINT) para simular una falla mecánica o electrónica. La ISR marca el evento y
*	         la FSM Motor lo evalúa junto con s_autoEnMarcha; se descarta tras cada evaluación
*	         para evitar falsas fallas en el siguiente arranque.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se registró la pulsación de falla en el ciclo; FALSE (0) en caso contrario.
*/


int s_interrupcionSecuencia ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_ordenEncendido ( void )
*	\brief   Detecta la recepción de la orden de encendido desde el tablero (UI).
*	\details Evento de un solo ciclo generado al recibir una trama UART válida $PWR,1 desde
*	         la interfaz Bluetooth HC-05. Se descarta tras cada evaluación de la FSM Auto,
*	         haya o no transición, de modo que una orden rechazada no quede pendiente.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si llegó la orden de encendido en el ciclo actual; FALSE (0) en caso contrario.
*/


int s_ordenEncendido ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_ordenApagado ( void )
*	\brief   Detecta la recepción de la orden de apagado desde el tablero (UI).
*	\details Evento de un solo ciclo generado al recibir una trama UART válida $PWR,0 desde
*	         la interfaz Bluetooth HC-05. Se descarta después de cada evaluación de la FSM Auto
*	         de igual forma que s_ordenEncendido.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si llegó la orden de apagado en el ciclo actual; FALSE (0) en caso contrario.
*/


int s_ordenApagado ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_isReadyArranque ( void )
*	\brief   Verifica si se cumplen todas las condiciones de seguridad y estado para arrancar el auto.
*	\details Evento calculado de la FSM Auto que se evalúa en la pasada en que llega s_ordenEncendido.
*	         Retorna verdadero cuando MedidorCombustible está en CARGADO o RESERVA (medición válida,
*	         fuera de SIN_MEDIDA, VACIO y SOBRELLENADO), no existe falla activa (pulsador de falla
*	         liberado y CODIGOFALLA == 0), el freno está pisado (s_freno) y el acelerador en reposo
*	         (!s_acelerando, dentro de la banda muerta inferior). La selectora en N queda garantizada
*	         por la FSM TransmisionCaja al pasar de APAGADA a NEUTRO en cada arranque.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si el vehículo está listo para arrancar; FALSE (0) si alguna condición lo impide.
*/


int s_isReadyArranque ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_nivelAnomalo ( void )
*	\brief   Detecta una anomalía sostenida en la medición del nivel de combustible.
*	\details Evento generado por el módulo del sensor HC-SR04 tras registrar 5 lecturas
*	         consecutivas en las que el nivel supera en más de 3 puntos porcentuales al mínimo
*	         registrado desde el arranque (tanque sellado) o la lectura es inválida (sin eco o
*	         fuera de rango). Una lectura normal reinicia el contador; también se reinicia al
*	         arrancar el auto o ejecutar m_reiniciarMedicion().
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se alcanzó la racha de 5 lecturas anómalas; FALSE (0) en caso contrario.
*/


int s_nivelAnomalo ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_finPaso ( void )
*	\brief   Indica la finalización del intervalo de un paso en la secuencia de combustión.
*	\details Evento temporizado por el SysTick cuyo período corresponde a T_paso = 30000 / rpm ms
*	         (medio giro del cigüeñal, entre 2 s a 15 rpm y 0,2 s a 150 rpm). Permite a la FSM
*	         Motor avanzar cíclicamente por los estados ADMISION, COMPRESION, EXPLOSION y ESCAPE,
*	         y se limpia al detener o arrancar el motor.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si transcurrió el tiempo del paso actual; FALSE (0) en caso contrario.
*/


int s_finPaso ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_subirSelectora ( void )
*	\brief   Detecta la pulsación para mover la selectora de marchas hacia adelante (R -> N -> D).
*	\details Evento de un solo ciclo generado por el pulsador de ascenso de selectora
*	         (con antirrebote). Desde MARCHA_ATRAS desacopla hacia NEUTRO y desde NEUTRO
*	         engrana PRIMERA_VELOCIDAD si s_cajaDetenida y s_freno son verdaderos (tiene prioridad
*	         sobre s_bajarSelectora). Si no produce transición se descarta.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se presionó subir selectora en el ciclo; FALSE (0) en caso contrario.
*/


int s_subirSelectora ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_bajarSelectora ( void )
*	\brief   Detecta la pulsación para mover la selectora de marchas hacia atrás (D -> N -> R).
*	\details Evento de un solo ciclo generado por el pulsador de descenso de selectora
*	         (con antirrebote). Desde cualquier marcha en D (incluida CUARTA_CRUCERO) pasa a
*	         NEUTRO, y desde NEUTRO engrana MARCHA_ATRAS si s_cajaDetenida y s_freno son
*	         verdaderos. Si no produce transición en el ciclo, se descarta.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se presionó bajar selectora en el ciclo; FALSE (0) en caso contrario.
*/


int s_bajarSelectora ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_cajaDetenida ( void )
*	\brief   Indica si el motor paso a paso de la transmisión se encuentra detenido.
*	\details Evento calculado que resulta verdadero cuando la transmisión completó su rampa
*	         de frenado en NEUTRO y su velocidad es nula. Es condición obligatoria junto con
*	         s_freno para destrabar la selectora y pasar de NEUTRO a PRIMERA_VELOCIDAD o
*	         MARCHA_ATRAS.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si la transmisión está completamente detenida; FALSE (0) si continúa girando.
*/


int s_cajaDetenida ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_subirMarcha ( void )
*	\brief   Evalúa si corresponde realizar un cambio automático ascendente en D.
*	\details Evento calculado que es verdadero cuando las rpm del motor alcanzan 75 rpm o el
*	         90 % de las rpm pedidas por el acelerador (el mayor de ambos valores) y el pedal
*	         de freno no está pisado. Permite subir secuencialmente de 1.ª a 4.ª velocidad y no
*	         tiene efecto en CUARTA_VELOCIDAD, CUARTA_CRUCERO ni MARCHA_ATRAS.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se cumplen las condiciones para subir de marcha; FALSE (0) en caso contrario.
*/


int s_subirMarcha ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_bajarMarcha ( void )
*	\brief   Evalúa si corresponde realizar un cambio automático descendente en D.
*	\details Evento calculado que es verdadero cuando el régimen del motor cae por debajo de
*	         40 rpm (ya sea al frenar o al soltar el acelerador). Produce rebajes secuenciales
*	         desde 4.ª hasta 1.ª velocidad, no tiene efecto en PRIMERA_VELOCIDAD y además inhibe
*	         la activación de velocidad crucero.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si las rpm cayeron por debajo de 40 rpm; FALSE (0) en caso contrario.
*/


int s_bajarMarcha ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_activarCrucero ( void )
*	\brief   Detecta la orden del tablero (UI) para activar la velocidad crucero.
*	\details Evento de un solo ciclo generado al recibir una trama UART válida $CRU,1.
*	         La FSM TransmisionCaja solo lo acepta en CUARTA_VELOCIDAD cuando s_acelerando es
*	         verdadero, !s_freno y !s_bajarMarcha; en cualquier otra condición se descarta
*	         sin quedar retenido.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se recibió la orden de activar crucero en el ciclo; FALSE (0) en caso contrario.
*/


int s_activarCrucero ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_desactivarCrucero ( void )
*	\brief   Detecta la orden del tablero (UI) para desactivar la velocidad crucero.
*	\details Evento de un solo ciclo generado al recibir una trama UART válida $CRU,0.
*	         Cuando TransmisionCaja se encuentra en CUARTA_CRUCERO ejecuta m_cancelarCrucero()
*	         y retorna a CUARTA_VELOCIDAD restituyendo el control normal de los pedales. Se
*	         descarta tras evaluarse.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se recibió la orden de desactivar crucero en el ciclo; FALSE (0) en caso contrario.
*/


int s_desactivarCrucero ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_freno ( void )
*	\brief   Informa si el pedal de freno se encuentra presionado.
*	\details Evento calculado a partir del potenciómetro de freno leído por el ADC (con
*	         filtrado EMA y banda muerta inferior); es verdadero fuera de su zona de reposo.
*	         Tiene prioridad sobre el acelerador, cancela inmediatamente la velocidad crucero y
*	         es condición requerida para habilitar el arranque y mover la selectora desde NEUTRO.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si el freno está pisado fuera de la banda muerta; FALSE (0) en reposo.
*/


int s_freno ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/**
*	\fn      int s_acelerando ( void )
*	\brief   Informa si el pedal acelerador está pisado por encima del régimen de ralentí.
*	\details Evento calculado a partir del potenciómetro del acelerador leído por el ADC;
*	         es verdadero cuando las rpm solicitadas superan el umbral de ralentí (15 rpm, fuera
*	         de la banda muerta del extremo inferior). Se exige falso en s_isReadyArranque y
*	         verdadero para activar la velocidad crucero en CUARTA_VELOCIDAD.
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  int TRUE (1) si se superan las 15 rpm solicitadas; FALSE (0) si está en reposo.
*/


int s_acelerando ( void )
{
    int res = 0 ;

    // Coloque aqui su codigo

    return res ;
}

/*-------------------------------------------- ACCIONES ----------------------------------------------------*/

/*------------------------------------------TEMPORIZADORES -------------------------------------------------*/

/**
*	\fn      void t_displayError_005_S ( void )
*	\brief   Inicia el temporizador de 5 segundos para mostrar el código de falla en pantalla.
*	\details Arranca el temporizador asociado a la transición de EN_MARCHA hacia FALLA en la
*	         FSM Auto; al vencer el plazo configurado genera el evento e_displayError para
*	         limpiar la falla y regresar a APAGADO.
*	\details Tiempo: 005
*	\details Base: SEGUNDOS
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/


void t_displayError_005_S ( void )
{

    // Coloque aqui su codigo

    return ;
}

/**
*	\fn      void t_displayError_005_stop ( void )
*	\brief   Detiene el temporizador de visualización de falla antes de su vencimiento.
*	\details Función generada automáticamente por la herramienta de modelado para cancelar
*	         y reiniciar el temporizador t_displayError_005, evitando que genere el evento
*	         e_displayError si se requiere detenerlo manualmente.
*	\details Tiempo: 005
*	\details Base: SEGUNDOS
*	\author  Grupo 2
*	\date    28-11-2026 21:18:13
*   \param   void No recibe parámetros.
*	\return  void No retorna ningún valor.
*/


void t_displayError_005_stop ( void )
{

    // Coloque aqui su codigo

    return ;
}

