# Revisión del firmware contra la especificación

Estado al 13/12/2026, rama `feature/test`. Compara `TPOmovil/src` con `documentacion/templateTPO_grupo1_R2001_2026.md` (la "spec").

Cómo leerlo:
- **Falta implementar**: funcionalidad que la spec pide y el código no tiene.
- **Defectos**: código que existe y no hace lo que dice la spec, agrupado por módulo.
- **Resuelto**: lo ya corregido. Cuando arreglen algo, muévanlo ahí.

Entre paréntesis van los tests de `tests/` que muestran cada punto. Se corren con `tests/run_tests.sh [filtro]` en la PC, sin la placa (ver `tests/README.md`). Hoy: 147 tests, 74 pasan, 73 fallan. Cuando un punto esté resuelto, sus tests tienen que pasar.

## Primero: lo que impide probar en la placa

1. **El freno no se lee**, así que el auto no arranca nunca (ver Defectos → ADC). (`pedal_freno_se_convierte_en_adc3`, `auto_arranque_ok`)
2. **La UART no usa los pines del HC-05** (ver Defectos → Hardware). Sin esto no hay tablero por Bluetooth.
3. **Después de una falla el auto no vuelve a arrancar** (`m_borrarError`, ver Defectos → Máquinas de estado).
4. **Los motores PAP no reciben pulsos de STEP** (ver Falta implementar → Motor PAP).

## Falta implementar

**Entradas analógicas** (spec: Motor, Freno)
- Leer los dos pedales: `AnalogInput` con varios canales en la secuencia (1 y 3). Las causas están en Defectos → ADC.
- Filtros: media móvil exponencial y banda muerta de los bits bajos, en los dos pedales. Hoy solo están las bandas de los extremos (cuentas 150 y 3950). (`pedal_*`)

**Motor PAP** (spec: Motor)
- Pulsos de STEP: nadie llama a `CTimer0_Config`, así que el CTIMER0 no tiene callback ni interrupción y STEP_MOTOR no se mueve. Al implementarlo, definir si el callback hace un pulso o un *toggle* por período: con *toggle*, el período de `18750 / rpm` µs da la mitad de las rpm. (`motor_pap_*`)
- Seguir al acelerador: llevar `rpmMotor` hacia `rpmPedidaAcelerador` con rampa (`rampaMotores.cpp` está vacío). Hoy `rpmMotor` queda fijo en 15. (`pedal_acelerador_*`)
- Freno sobre acelerador: con el freno pisado, el objetivo es ralentí. (`pedal_freno_lleva_el_motor_a_ralenti`)
- Velocidad crucero: fijar las rpm mientras está activa. La FSM ya tiene el estado y las tramas `$CRU`. (`caja_crucero_*`)

**Secuencia de combustión** (spec: Secuencia de combustión, FSM Motor)
- Integrar `LedCilindros`: instanciarla, multiplexar desde el SysTick, generar `s_finPaso` cada T_paso = 30000 / rpm ms, y usarla en `m_arrancarMotor` (paso 2), `m_avanzarPaso` y `m_detenerMotor`. Antes hay que corregir los defectos del módulo (ver Defectos → LedCilindros). (`motor_*`)

**Transmisión** (spec: Transmisión, Freno)
- Pulsos de STEP_CAJA: la caja necesita su propia base de tiempo (otro match del CTIMER o el SysTick). (`caja_step_pulsa_en_primera`)
- Modelo dinámico: `rpmTransmision = rpmMotor / relación` en forma continua. Hoy solo se calcula al engranar.
- Freno proporcional: hasta 60 rpm/s, motor arrastrado `max(15, rpmTransmisión × relación)`, convertidor de par que patina por debajo de ralentí, rampa al soltar y avance lento en 1.ª.
- Histéresis de los cambios automáticos (≥ 45 rpm después de subir, 60 a 67 después de bajar): verificarla cuando el motor siga al acelerador. (`caja_secuencia_automatica_*`)
- Velocidad del vehículo: km/h = rpm de transmisión × 0,12 (hoy usa × 0,8) y mostrarla en el LCD. (spec: Selectora, Display LCD)

**Comunicación con el tablero** (spec: Recepción y transmisión de tramas)
- Recepción: armar la trama en el lazo desde el buffer de RX, validar el checksum, resincronizar con `$`, descartar si pasan más de 100 ms entre bytes y descartar tramas de más de 32 caracteres o con cabecera o campos inválidos. Hoy `LeerQt` no valida nada y `RxMensaje(rx, 31)` corta a los 31 caracteres y acepta la trama. (`qt_checksum_*`, `qt_sincroniza_con_dolar`, `qt_trama_cortada_*`, `qt_trama_de_mas_de_32_*`)
- Eventos al momento: `$MAR` solo sale con la telemetría periódica; ninguna acción de la caja (`m_desacoplar`, `m_engranar*`, `m_subirMarcha`, `m_bajarMarcha`, crucero) la envía al cambiar.
- `m_inicializarAuto()` no envía `$PWR,0` (spec línea 173).
- Telemetría: ver Defectos → Máquinas de estado (período, `$COMB`, `$ERR`).
- Cerrar con la UI los 3 puntos de contrato de la spec: escala del velocímetro y signo en R, formato de `$ERR` y de los avisos de rechazo, valores de `$MAR` y resincronización al reconectar.

**LCD y avisos** (spec: FSM Auto, Display LCD)
- `m_avisarNoListo()` con el motivo concreto (6 casos) en el LCD y en el tablero. Hoy muestra el mismo texto para todos y además nunca se ejecuta (ver Defectos → Máquinas de estado). (`auto_no_listo_*`)

**Completo según la spec:** medición del nivel (`hcsr04` + `medidorNivel`) y FSM MedidorCombustible: transiciones, umbrales y calibración coinciden; 29 de 35 tests `nivel_*` pasan y los 6 restantes dependen de Auto y de la telemetría. En las 4 FSM, las 53 transiciones coinciden con las tablas de la spec en guardas, prioridades y destinos: los problemas están en las acciones y en los eventos.

## Defectos

### Hardware e inicialización (`inicializacion.cpp`)
- **UART en los pines del USB, no en los del HC-05.** `Uart uartUsb(0, 0, 25, 0, 24, ...)` pone TX en P0.25 y RX en P0.24, que es el puerto serie virtual de la BRK por USB. La spec (mapa de pines) y el esquemático piden TX en P0.24 (→ RXD del HC-05) y RX en P0.11 (← TXD del HC-05, *open-drain* con pull-up externo R32). Si la configuración actual es a propósito para probar por USB, conviene dejarlo indicado y tener lista la de la placa.
- **P0.10 sin configurar.** La spec pide dejarlo como salida en 0: es *open-drain* real, sin pull-up, y queda flotante.
- **Motores habilitados con el auto apagado y polaridad de `STEP`.** `m_inicializarAuto()` llama a `motorPrincipal.init(true)` y `motorCaja.init(true)`, que habilitan los drivers desde el reset (la spec los habilita en `m_arrancarMotor()`). Además, `pinStepMotor` y `pinStepTransmision` están declarados con actividad `Gpio::LOW` (`ClrPin()` los deja en alto en reposo), y como `ENABLE_SHIELD` (`P0.18`) es compartido, en `NEUTRO` `motorCaja` queda energizado con corriente de retención (zumbido/calentamiento normal del DRV8825: regular `Vref` al mínimo necesario y deshabilitar el shield con el auto apagado o en falla).

### Máquinas de estado (`MaquinasDeEstado.cpp`)
- **`m_displayError` compara con ids de estado** (líneas 308 y 313: `ERROR_COMBUSTION` y `ERROR_MEDICION` valen 6; los códigos de falla son 1 y 2). El LCD siempre muestra "FALLA GENERAL" en vez de E01 o E02. (`motor_falla_e01_se_informa_en_el_lcd`, `nivel_e02_*`, `auto_falla_muestra_codigo_5_s_y_vuelve_a_apagado`)
- **`m_borrarError` deja `CODIGOFALLA = EN_MARCHA` (2)** en lugar de 0 (línea 328): después de una falla el auto no vuelve a arrancar. (`auto_rearranca_despues_de_una_falla`, `motor_falla_se_borra_el_codigo_al_salir_de_falla`)
- **`m_avisarNoListo()` nunca se ejecuta** (líneas 642 y 647): el primer `if` consume `s_ordenEncendido()` y el `else if` lo ve en falso. Leer el evento una sola vez por pasada. (`auto_no_listo_*`)
- **Eventos de un solo ciclo que no se descartan.** `s_ordenApagado`/`s_ordenEncendido` en el estado que no los usa, `flagSubirSelectora`/`flagBajarSelectora` y `s_fallaSecuencia` con el auto apagado quedan pendientes y actúan en el próximo arranque. La spec dice que se descartan después de evaluarlos. (`auto_orden_de_*_se_descarta`, `caja_pulsacion_con_auto_apagado_se_descarta`, `caja_ambas_pulsaciones_en_neutro_priorizan_primera`, `auto_pulsacion_de_falla_con_auto_apagado_no_afecta_el_proximo_arranque`, `motor_pulsacion_con_auto_apagado_no_queda_pendiente`)
- **`e_displayError` envía `$ERR,1` y `$ERR,2` en cada pasada de FALLA.** Satura la cola de TX y corrompe todas las tramas de esos 5 s, incluido `$PWR,0`. Enviar una sola vez y solo el código activo. (`qt_err_se_informa_una_vez_y_solo_el_codigo_activo`, `motor_falla_e01_*_tablero`, `nivel_e02_se_informa_a_qt_*`)
- **Telemetría por cantidad de pasadas** (línea 235, cada 200 vueltas del lazo) en lugar de cada 200 ms: el período depende de la velocidad del lazo. Usar un `Timer`. (`qt_telemetria_cada_200_ms`, `nivel_fsm_qt_comb_cada_200ms`)
- **`$COMB` siempre informa estado 0.** `s_estadoCombustibleQt` (línea 144) nunca se actualiza, y su comentario declara otra codificación (0 vacío … 4 error), distinta de la spec (0 `SIN_MEDIDA`, 1 `SOBRELLENADO`, 2 `CARGADO`, 3 `RESERVA`, 4 `VACIO`, 5 `ERROR_MEDICION`). (`qt_comb_codifica_estado_fsm`, `nivel_fsm_qt_comb_informa_porcentaje_y_estado`)
- **Sin cambios automáticos ni crucero**, como consecuencia de `rpmMotor` fijo en 15 (ver Falta implementar → Motor PAP): `s_subirMarcha` pide ≥ 75 rpm. (`caja_secuencia_automatica_*`, `caja_crucero_*`, `motor_paso_dura_0_2s_a_150rpm`)
- **En N la caja no se detiene.** `m_desacoplar()` no baja `rpmTransmision` (la spec pide una rampa de ≈ 15 rpm/s), así que `s_cajaDetenida` nunca es verdadero después de 1.ª o R y no se puede volver a engranar. (`caja_vuelve_a_engranar_cuando_se_detiene`, `caja_reversa_invierte_el_giro_de_primera`)
- **`m_detenerMotor()` no detiene el PAP** (líneas 377-381): solo pone `rpmMotor = 0`. La spec pide detener el motor y la temporización de pasos; hoy `CTimer0_Stop()` solo está en `m_apagar()`.
- **`m_apagarCaja()` no detiene `motorCaja`** (líneas 405-412). No se nota mientras la caja no tenga pulsos.
- **`m_apagar()` envía siempre `$CRU,0`** (línea 290); si estaba en crucero, `m_cancelarCrucero()` lo envía de nuevo y el tablero lo recibe duplicado.
- **Textos del LCD que se cortan.**
  - Marcha: `"MARCHA: %-8s"` deja 8 caracteres; `"NEUTRO (N)"`, `"REVERSA (R)"` y `"4TA CRUCERO"` salen cortados.
  - Nivel: `bufNivel[11]` admite 10 caracteres; `"SOBRELL(%d%%)"` tiene 13 o más y `"RESERVA(%d%%)"` 11 o 12 (aviso de g++ `-Wformat-truncation`).
- **`m_reiniciarMedicion()` muestra "MIDIENDO"**, una etiqueta vieja: el estado de la spec es `SIN_MEDIDA`.

### Comunicación (`Uart`, `cola_circular`, `ComunicacionQt`)
- **`ColaCircular::push` no controla el lleno.** Con la cola llena, `inxIn` alcanza a `inxOut` y la cola queda "vacía" (se pierde todo); además solo entran `tam - 1`. Es lo que convierte la saturación de TX en tramas corruptas. En comunicaciones UART, al llenarse `push` debe descartar el byte nuevo y devolver `0` (no sobreescribir, porque cortaría tramas en curso y competiría con la ISR por `m_inxOut`). En RX conviene que `LeerQt` vacíe `m_rx` en un `while` en vez de sacar 1 byte por vuelta del lazo. (`drv_uart_tx_llena_exactamente_la_cola_no_pierde_datos`)
- **`Uart::RxMensaje` usa un contador `static`** compartido por todas las instancias de `Uart` y no termina el texto con `'\0'`. Si se llama con otro buffer o desde otra UART, sigue escribiendo donde quedó la anterior. (Visto al armar `pruebas/PruebaBluetooth`.)
- **`Uart::Transmit` y `m_flagTx`** (riesgo, sin comprobar): el lazo lee y escribe `m_flagTx` sin deshabilitar la interrupción de TX. Si la ISR vacía la cola y baja el flag entre la lectura y el `push`, la transmisión podría quedar detenida hasta el próximo `Transmit`. En el simulador no apareció.
- **`EnviarFalla` vs `trama[32]`** (`ComunicacionQt.cpp`): `EnviarFalla` admite hasta 30 bytes en `p[32]`, pero `EnviarTrama` suma 5 bytes (`$*XX\n`) en `trama[32]`; con `"COMBUSTION"` y `"SENSOR"` entra, pero un texto descriptivo más largo desbordaría el buffer.

### ADC (`Adc2025`, `Potenciometro`)
- **Solo el primer objeto `AnalogInput` configura el hardware.** La bandera `static m_inicializar` hace que el segundo (canal 3, freno, P0.23) no habilite su pin en la SWM ni se agregue a la secuencia A: el freno nunca se convierte. Separar lo que se hace una vez de lo que se hace por canal.
- **`CanalesEnUso[]` tiene 2 entradas** pero la ISR la indexa con el número de canal (0 a 11): el canal 3 escribe fuera de la tabla.
- **El filtro de la ISR es el de `g_adc`** (el primer objeto), no el de cada canal.
- **Cambiar canales con la secuencia habilitada.** El UM11029 (tabla 454, SEQA_CTRL) dice que CHANNELS solo puede cambiarse con SEQA_ENA (bit 31) en 0, aunque permite cambiarlo y poner el bit 31 en la misma escritura. Al agregar el canal 3, hay que deshabilitar la secuencia, cambiar los canales y volver a habilitarla.
- **Pull-up interno activo en las entradas analógicas.** El UM11029 (sección 10.5.16, PINENABLE0) indica que en modo analógico el pull-up interno debe deshabilitarse por IOCON (*must be disabled*). El driver nunca toca IOCON en P0.6 (acelerador) ni en P0.23 (freno), y al reset el MODE depende de la FAIM (de fábrica, pull-up). Con el pull-up (decenas de kΩ) activo, las resistencias de 100 kΩ a GND de la spec no llevan a 0 un pedal desconectado, y además desplazan la lectura. Poner MODE = 0 (inactivo) en IOCON para los dos pines.
- **`Calibrar`**: el `while` usa `&=` en lugar de `&` y escribe `CTRL` mientras espera.
- **`Get_resultado()`** devuelve una variable sin inicializar si el filtro no es CRUDO, PROMEDIO ni CALLBACK.
- **`Potenciometro`** (hoy no se instancia): configura los mismos registros que `AnalogInput` y el último que se construye pisa al otro; con dos canales lee `SEQ_GDAT` (solo la última conversión); y declara `static Potenciometro *s_pote` sin definirlo, así que si se instancia no enlaza. Conviene quedarse con un solo driver.

### LedCilindros
- **Tabla de pasos inconsistente.** Código: `{1,2,4,7},{4,7,1,2},{2,4,7,1},{7,1,2,4}`; spec (R=1, G=2, B=4, W=7): `{1,2,7,4},{2,4,1,7},{4,7,2,1},{7,1,4,2}`. El orden de explosión 1-3-4-2 coincide, pero cada cilindro recorre los colores en otro orden (cil 1: R→B→G→W, cil 2: R→G→W→B, cil 3: R→W→G→B, cil 4: R→B→W→G), así que un color no representa el mismo tiempo en todos los cilindros. La convención acordada es R G B W (explosión, escape, admisión, compresión): vale la tabla de la spec. (`motor_tabla_*`)
- **Base de tiempo.** `TimerStart(5, ..., Timer::DEC)` son 5 décimas = 500 ms por cilindro (spec: 4 ms). El `Timer` con `DEC` no baja de 100 ms: el multiplexado necesita resolución de 1 tick, por ejemplo como `PerifericoTemporizado`. (`motor_mux_*`)
- **Los `Timer` son de un solo disparo** y los callbacks no los reprograman: el barrido y la secuencia correrían una sola vez.
- **Los callbacks nunca se ejecutan**: `Timer::TmrEvent()` solo llama al handler si alguien lo invoca desde el lazo, y nadie lo hace.
- **`g_instanciaCilindros` nunca se asigna** en el constructor: los callbacks estáticos no hacen nada.
- **El paso avanza por su cuenta** con un período fijo pasado a `prueba()`. La spec pide que avance la FSM Motor con `m_avanzarPaso()` al recibir `s_finPaso`, y que al arrancar se cargue el paso 2 (ADMISION).
- **El primer barrido enciende el cilindro 2**: `m_cilindroActual` arranca en 0 y `barridoMultiplexacion()` lo incrementa antes de encender. Solo afecta al primer barrido. (Visto al armar `pruebas/PruebaLedCilindros`.)
- **Nombres invertidos.** `m_anodos` son los `EN_C1..4` y `m_catodos` los `LED_R/G/B`; según la spec y el esquemático, `EN_Cx` son los cátodos (LED cátodo común). La lógica (`true` = encendido) igual es correcta porque los dos lados son activos en alto.
- **Restos de edición**: comentarios `[cite: 2]` en la tabla y en `prueba()`.

### IntExt
Todo el TPO usa modo flanco, así que los defectos de modo nivel no afectan hoy.
- **Modo nivel: escribir `IST` invierte el nivel activo** en vez de limpiar el pedido (constructor y `PINT_IRQHandler`): llega una llamada de más cuando el pin sale del nivel activo. (`drv_intext_nivel_*`)
- **Modo nivel: polaridad invertida.** `IENF` elige el nivel activo (0 = bajo, 1 = alto); `set_nivel` escribe el enum tal cual y `ASCENDENTE_ALTO` vale 0, así que queda activo en bajo.
- **Modo nivel con `AMBOS_FLANCOS`**: `IENF |= (nivel << m_pint)` con nivel = 2 activa el bit del canal siguiente.
- **Escritura de IOCON en `set_flanco` (DESCENDENTE).** `IOCON->PIO[i] = ~0x18;` queda pisada por la línea siguiente, y `= Gpio::PULLUP << 3` reescribe el registro completo (borra histéresis, inversión, *open-drain*, filtro). Debería modificar solo el campo MODE.
- **Validación de puerto y pin.** `m_port > 2` debería ser `m_port > 1`, y no se valida pin > 31 en el puerto 0 (el pin 40 queda como P1.8). (`drv_intext_parametros_invalidos_no_habilitan_la_irq`)
- **RISE/FALL se pierden antes del callback**: `PINT_IRQHandler` limpia `IST` antes de llamarlo y, en modo flanco, eso borra también `RISE`/`FALL`. El callback no puede saber qué flanco llegó (el `hcsr04` lee el nivel del pin).
- **Probar en placa** `AMBOS_FLANCOS` e `IST =`: un botón en `AMBOS_FLANCOS` con un contador en la callback debe sumar 2 por pulsación.

### Lcd
- **Pulso de EN dentro de la ISR.** `Lcd::HandlerDelPeriferico()` corre en la ISR del SysTick y el ancho del pulso depende de la duración de las llamadas; no garantiza el mínimo del HD44780. Propuesta: subir EN en un tick y bajarlo en el siguiente (hay un `TODO` en el código).
- **`Lcd::Push` sin control de desborde**: si se encola más rápido de lo que sale (un carácter cada 6 ms), se pierde toda la cola. (`drv_lcd_desborde_del_buffer_no_corrompe_la_pantalla`)
- **`Lcd::Set` sin `default`** para una línea inválida: escribe donde esté el cursor. (`drv_lcd_linea_invalida_no_escribe`)

### Otros drivers
- **Tabla `IOCON_INDEX_PIO0/1` con índices repetidos** (`Gpio.h`): P0.8 tiene 4, que es el de P0.4 (MARCHA_UP); le corresponde 14. P1.2 tiene 3, que es el de P0.5; le corresponde 38. P0.29 y P0.30 tienen 0, que es el de P0.17; les corresponden 50 y 51. Los índices salen de la tabla de registros IOCON del UM11029 (desplazamiento / 4) y el resto de la tabla está bien. Desde PIO1 22 en adelante hay entradas para pines que no existen en el encapsulado. Hoy solo `SetPinModeIn` usa la tabla, y P0.8, P0.29 y P0.30 son salidas del LCD, así que el error no se manifiesta. Pero `SetPinModeIn` reescribe el registro completo, y si cualquiera de esos pines pasa a ser entrada, pisa el IOCON de otro pin. Configurar una entrada en P0.8 pisa el IOCON de MARCHA_UP. (`drv_gpio_tabla_iocon_*`, `drv_gpio_entrada_p0_8_configura_su_iocon`)
- **`Timer::TimerStop` borra el handler**: un `Timer(handler, base)` detenido y rearmado con `TimerStart(t)` ya no llama a su handler. (`drv_timer_stop_conserva_el_handler_del_constructor`)
- **CTIMER0 cuenta `MR0 + 1`**: `CTimer0_Config(100)` da 101 µs; cargar `MR[0] = periodo_us - 1`. (`drv_ctimer_periodo_en_microsegundos`)
- **`DRV8825::atenderInterrupcion` nunca baja STEP**: da un solo flanco en lugar de un pulso por llamada. (`drv_drv8825_*`)
- **`DRV8825::estaMoviendose` devuelve el nivel de STEP**, no si el motor gira: con *toggle* vale 1 la mitad del tiempo, y detenido depende de dónde quedó el pin.
- **`CTimer0_Stop` no reinicia TC y `CTimer0_Config` no lo controla.** Si se detiene con TC alto y se vuelve a configurar con un MR0 menor, TC pasa de largo y el primer match llega recién al dar la vuelta (2^32 µs, ~71 min). `CTimer0_SetPeriodo` sí lo corrige; `Config` o `Stop` deberían poner TC en 0. Además, mientras nadie llame a `CTimer0_Config`, `CTIMER0->MCR` queda en `0` (no genera interrupciones ni resetea `TC` al llegar a `MR0`). (Visto al armar `pruebas/PruebaMotores`.)
- **El constructor de `Gpio` no fija el nivel inicial de una salida**: el último parámetro es la *actividad* (qué nivel es "activo"), no el valor inicial, y el pin queda en 0 (valor de reset de GPIO). Así, ENABLE_SHIELD (P0.18, activo en bajo) habilita los DRV8825 apenas se construye el objeto, y el LED RGB de la BRK (activo en bajo) arranca encendido en blanco. Agregar un nivel inicial al constructor, o llamar a `ClrPin()` en la inicialización de cada salida. (Visto al armar `pruebas/PruebaMotores`.)
- **`AddPerifericoTemporizado` no controla el límite**: el objeto número 51 escribe fuera de `m_perifericosTemporizados[50]`. (`drv_perifericos_temporizados_lista_llena`)
- **`InicializarSysTick` puede desbordar** (postergado): `(FREQ_CLOCK/1000) * ms` desborda uint32 a partir de ~143 000 ms y el resultado chico pasa el control contra `MAX_TICKS`. Comparar antes de multiplicar (límite real ~559 ms a 30 MHz).
- **El firmware asume tick de 1 ms** (postergado): `CUENTAS_POR_MS` y `PERIODO_TRIGGER_MS` del `hcsr04`, y las bases de los `Timer`, dan por hecho 1 ms aunque `InicializarSysTick` acepta otro valor.
- **`int8_t` no tiene signo en la placa**: `tipos.h` define `typedef char int8_t;` y en ARM `char` es unsigned, así que -1 vale 255. Lo usan `Gpio::m_error` y `DigitalOutputs::set/clr/toggle`. Usar `signed char`.

### hcsr04 (riesgos a tener en cuenta)
- **Probar con el sensor real.** La lógica se probó en la PC con el sensor simulado (tests `nivel_*`).
- **Solo el `hcsr04` puede leer `SysTick->CTRL`**: leerlo borra `COUNTFLAG`, que `Timestamp()` usa para detectar un tick pendiente.
- **`Timestamp()` asume que el SysTick no interrumpe la ISR del PINT** (misma prioridad, la de fábrica). Si se cambian prioridades, revisar.
- **Diseño actual de `ECHO` (`P0.22`) con `Gpio` + `IntExt` + `s_instancia`**: no hay conflicto de hardware (actúan sobre bloques distintos y `m_echoPin` desactiva el pull-up interno sobre el divisor `1k/2.2k`), pero `s_instancia` limita a un solo `hcsr04`. Para quitar `s_instancia`, se puede agregar un método `virtual` en `IntExt` (patrón `PerifericoTemporizado`) o un callback con `void *ctx`, cuidando habilitar el `NVIC` recién al final del constructor.
- **Jitter por otras ISRs de igual prioridad**: si `ECHO` cambia mientras corre `SysTick_Handler` (`Lcd`, etc.), `CTIMER0` o `UART`, `PININT1` espera y suma latencia al timestamp ($8{,}7\text{ }\mu\text{s} \approx 1\,\%$).
- **Ventana no atómica en `SinRespuesta()`**: leer y limpiar `m_sinRespuesta` en el lazo sin sección crítica puede perder un evento si `SysTick_Handler` coincide justo en el medio.
- **Ruido en subida de `ECHO` y tensión del divisor**: un rebote en el flanco ascendente cierra `m_armado` y descarta el disparo; con `5 V` el divisor `1k/2.2k` da `~3,44 V`, pero si la línea de `5 V` sube a `5,25 V` queda cerca del límite de `3,6 V` del LPC845.
- **`ReiniciarMedidorNivel()`** no descarta una lectura o `SinRespuesta()` ya pendiente en `ultrasonido` (hoy no afecta porque `ActualizarMedidorNivel()` corre antes que `MedidorCombustible`).

### Documentación (tpomovil_cad)
- **Tabla vieja en DESIGN_REVIEW.md (líneas ~198-199)**: muestra PINT_FALLA en P0.4 y las marchas en P0.1/P0.0; contradice la tabla nueva y el netlist.

## Resuelto
- Spec actualizada (sección HC-SR04 y tabla de MedidorCombustible): TRIG de 1 tick, timeout de 5 ticks, `D_LLENO` = 50 mm y `D_VACIO` = 200 mm, espera de 5 muestras, mínimo de `MEDIDA` filtrada para la subida.
- Capa `medidorNivel` entre `hcsr04` y la MDE: cuentas → µs → % en enteros, validación (eco > 30 ms, < 2 cm, > `D_VACIO` + 2 cm; entre `D_VACIO` y +2 cm = 0), mediana de 5 lecturas válidas, `MEDIDA` definida ahí. `s_nivelAnomalo()` usa `NivelAnomalo()`; `m_reiniciarMedicion()` llama a `ReiniciarMedidorNivel()`; `MaquinaDeEstados()` llama a `ActualizarMedidorNivel()` antes de las MDE.
- `hcsr04`: si ECHO no sube en `TIMEOUT_SUBIDA_MS` (5) ticks desde el TRIGGER, se descarta el disparo y se marca `SinRespuesta()`.
- `hcsr04::Timestamp()` ya no usa el SCB: detecta el tick pendiente con `COUNTFLAG` de `SysTick->CTRL`.
- Los 3 botones leídos con `DigitalInputs` (antirrebote por tiempo, actividad `LOW`): falla en P0.0 (`PulsadorFallaPresionado()`), marchas en `botonesMarcha.cpp` (subir P0.4, bajar P0.1; antes los dos en P0.4). Evento al apretar.
- Pulsador de falla conectado a la MDE: la ISR marca `s_fallaSecuencia` y `s_interrupcionSecuencia()` llama a `HayFallaSecuencia()`.
- PINT_FALLA (P0.0) en `DESCENDENTE_BAJO`: un evento al apretar, pull-up interno, sin flanco falso al encender.
- `IntExt`: `AMBOS_FLANCOS` habilitaba solo el flanco ascendente; `IST |=` limpiaba los pedidos de otros canales (ahora `IST =` con el bit propio).
- `systick.cpp`: `Scheduler()` recorre los periféricos temporizados y se instala con `SysTick_InstalarCallback`; `InicializarSysTick` usa `ms` y rechaza 0; tipo de `pf_sysTickCallback` corregido.
- `src/archive/` borrada: duplicaba `main`, `PerifericoTemporizado` y `Timer` en el build.
- Pines de `IntExt` según el esquemático: PINT_FALLA P0.0, ECHO P0.22.
- Link a `LedCilindros` en la spec: apuntaba a `src/Modulos/LedCilindros/`; ahora a `src/aplicacion/LedCilindros/`.
- `hcsr04`: renombrado `m_cuentaTrigger` a `m_ticks` para mantener consistencia con `Lcd` (revisadas las 5 clases de `PerifericoTemporizado`: `Lcd` y `hcsr04` usan `m_ticks`; `Timer` conserva `m_TmrRun` y `DigitalInputs` `m_CountBounce` por convención propia de sus drivers).
