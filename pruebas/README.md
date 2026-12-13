# Pruebas por módulo

Proyectos de MCUXpresso chicos, uno por módulo, para mostrar que cada desarrollo funciona
por separado en la placa. Cada uno tiene una **copia** de las clases que usa (firmware de
la cátedra + los módulos del periférico), su inicialización y una rutina de prueba sencilla.
Si se corrige un módulo en `TPOmovil/src`, hay que copiarlo también acá.

## Importar en MCUXpresso

1. *File → Import → General → Existing Projects into Workspace*.
2. *Select root directory*: la carpeta `pruebas` del repositorio.
3. Marcar el proyecto (por ejemplo `PruebaMotores`) y **no** tildar *Copy projects into workspace*.
4. *Build* y *Debug* como el proyecto principal (LinkServer, LPC845).

## PruebaMotores

Los dos DRV8825 del CNC Shield, con los mismos pines que la especificación:

| Señal | Pin | Shield |
|---|---|---|
| STEP / DIR motor | P0.19 / P0.20 | eje X |
| STEP / DIR transmisión | P0.16 / P0.17 | eje Y |
| ENABLE (compartido, activo en bajo) | P0.18 | EN |

Ciclo que se repite: 1 s detenido, rampa de 15 a 150 rpm (2,7 s), 2 s en 150 rpm, rampa
de bajada, 2 s en 15 rpm, se detiene (ENABLE en 1) e invierte el sentido.
El LED de la BRK indica la fase: **verde** adelante, **azul** atrás, **rojo** detenido.
En el depurador, `g_rpmPrueba` muestra las rpm pedidas.

Antes de probar:

- Jumpers M0, M1 y M2 del shield puestos (micropasos 1/16). Si no están, el motor
  recibe 16 veces más pasos por vuelta de los que espera y no arranca: cambiar
  `MICROPASOS` en `pruebaMotores.h`.
- Shield alimentado con 12 V y corriente del DRV8825 ajustada antes de conectar los motores.
- Para probar un solo motor: `PROBAR_MOTOR` o `PROBAR_CAJA` en 0.

El CTIMER0 interrumpe cada medio período de STEP (625 µs a 15 rpm, 62 µs a 150 rpm) y el
callback invierte el pin; el SysTick de 1 ms da la base de tiempo de la rampa.
A 150 rpm el período se redondea a 62 µs en lugar de 62,5, y el motor gira a 151 rpm.

## PruebaHcsr04

El sensor de ultrasonido solo, con los mismos pines que la especificación:

| Señal | Pin | BRK |
|---|---|---|
| TRIGGER | P0.21 | pin 6 |
| ECHO (PINT1) | P0.22 | pin 7 |

El objeto `ultrasonido` dispara cada 100 ms y mide el ancho del ECHO por su cuenta
(SysTick + PINT). El modo se elige con `MODO_PRUEBA` en `pruebaHcsr04.h`:

- **`MODO_ECO`** (por defecto): lectura cruda, sin filtro. En el depurador (*Live Expressions*):
  `g_ecoUs` (ancho del ECHO en µs), `g_distanciaMm`, `g_lecturas` y `g_sinRespuesta`.
  LED **azul** sin lectura todavía, **verde** entre 20 y 220 mm, **rojo** sin respuesta o fuera
  de ese rango. Sirve para comparar con una regla.
- **`MODO_NIVEL`**: pasa por `medidorNivel` (mediana de 5 lecturas) y muestra `MEDIDA` en %.
  Esperado: 50 mm → 100 %, 125 mm → 50 %, 200 mm → 0 %. LED **azul** hasta juntar 5 lecturas
  válidas, **verde** con nivel válido, **rojo** con `NivelAnomalo()`.

En `MODO_NIVEL` la prueba simula el auto en marcha (`AUTO_EN_MARCHA`). Con el auto en marcha el
tanque está sellado y el nivel no puede subir: si el objeto se acerca más de 3 puntos por
encima del nivel mínimo registrado, a las 5 lecturas el LED pasa a rojo. Eso es lo esperado.
Para mostrar el nivel bajando, empezar con el objeto cerca (lleno) y alejarlo. Para que no se
detecten anomalías, poner `AUTO_EN_MARCHA` en `false`. Para empezar de cero, reiniciar la placa.

## PruebaLcd

El LCD 1602 solo (HD44780, modo 4 bits, R/W a GND), con los mismos pines que la especificación:

| Señal | Pin | BRK |
|---|---|---|
| D4 / D5 / D6 / D7 | P0.28 / P0.29 / P0.30 / P0.8 | pines 14 / 15 / 16 / 19 |
| RS | P0.26 | pin 12 |
| EN | P0.27 | pin 13 |

La línea 0 muestra siempre `TPOMovil LCD OK` y la línea 1 un contador de segundos
(`T:      12 s`). Cada 5 s la pantalla se reemplaza durante 2 s por un mensaje como los de la
especificación, alternando `VELOCIDAD: / 22 km/h` y `ERROR E01: / FALLA COMBUSTION`, y después
vuelve la normal con el contador al día. `Lcd::Set()` no bloquea: el SysTick vacía la cola de
a un nibble cada 3 ms (refrescar las dos líneas tarda unos 200 ms).

El LED **verde** de la BRK late a 1 Hz: indica que el programa corre aunque el LCD no muestre
nada. En el depurador: `g_segundos`, `g_pantalla` (0 normal, 1 velocidad, 2 falla) y
`g_cambiosPantalla`.

Antes de probar: ajustar el contraste (V0). Con el contraste mal el LCD parece apagado; si el
verde late, el programa anda y hay que revisar contraste y cableado.

## PruebaAdc

Los dos pedales (potenciómetros) leídos por el ADC, con los mismos pines que la especificación:

| Señal | Canal | Pin | BRK |
|---|---|---|---|
| Acelerador | ADC_1 | P0.6 | pin 33 |
| Freno | ADC_3 | P0.23 | pin 8 |

Los objetos `adcAcelerador` y `adcFreno` (`AnalogInput`, modo `PROMEDIO`) convierten solos por
interrupción; la rutina lee `Get_resultado()` en cada pasada. En el depurador: `g_acelerador` y
`g_freno` (cuenta 0..4095, lectura cruda, sin EMA ni bandas muertas) y `g_aceleradorPct` /
`g_frenoPct`. Esperado: reposo 0 %, mitad 50 %, a fondo 100 %.

LED: **rojo** si el freno pasa del 50 %, si no **verde** si el acelerador pasa del 50 %, si no
**azul** (el freno tiene prioridad).

**Ojo:** con el `AnalogInput` actual el freno no se convierte (solo el primer objeto configura el
ADC; ver ADC en `comentarios.md`), así que `g_freno` queda en 0 y el LED nunca pasa a rojo
hasta que se corrija la clase. El acelerador sí funciona.

## PruebaBotones

Los botones de marcha y el pulsador de falla, con los mismos pines que la especificación:

| Señal | Pin | BRK |
|---|---|---|
| MARCHA_UP (subir selectora; misma línea que el pulsador USER) | P0.4 | pin 35 |
| MARCHA_DOWN (bajar selectora) | P0.1 | pin 38 |
| PINT_FALLA (PINT0, flanco descendente) | P0.0 | pin 39 |

Los botones de marcha pasan por `DigitalInputs` (antirrebote de 10 ms con el SysTick) y la
rutina cuenta cada pulsación. El pulsador de falla entra por PINT0 y la ISR solo suma a un
contador. La velocidad crucero no tiene botón: la ordena el tablero.

En el depurador: `g_cuentaSubir`, `g_cuentaBajar` (una por pulsación), `g_cuentaPint` (una por
flanco descendente de P0.0), `g_estadoSubir` / `g_estadoBajar` y `g_ultimoBoton`
(0 ninguno, 1 subir, 2 bajar).

LED: apagado hasta el primer botón, **verde** = último fue MARCHA_UP, **azul** = MARCHA_DOWN.
Con una interrupción de falla parpadea en **rojo** 1 s y vuelve al color anterior.

MARCHA_UP se puede probar con el pulsador USER de la BRK. La PINT no tiene antirrebote por
software: si el pulsador rebota, `g_cuentaPint` puede sumar más de uno por pulsación (el filtro
R25 + C3 del PCB reduce los rebotes). Los contadores de marcha sí cuentan una vez.

## PruebaLedCilindros

La matriz de 4 LEDs RGB de los cilindros (cátodo común, multiplexada), con los mismos pines que
la especificación. Todo activo en alto:

| Señal | Pin |
|---|---|
| EN_C1 / EN_C2 / EN_C3 / EN_C4 | P0.15 / P0.14 / P0.13 / P0.9 |
| LED_R / LED_G / LED_B (compartidas por los 4 cilindros) | P1.2 / P1.0 / P1.1 |

El modo se elige con `MODO_PRUEBA` en `pruebaLedCilindros.h`:

- **`MODO_CABLEADO`** (por defecto): sin multiplexar, un cilindro por vez en un color fijo,
  cambiando cada 1 s: cilindro 1 en rojo, verde, azul y blanco, después el 2, el 3 y el 4
  (16 s y repite). Sirve para verificar que cada enable y cada color estén donde corresponde.
- **`MODO_CICLO_OTTO`**: la clase `LedCilindros` multiplexa (barrido cada 4 ms) y la secuencia
  avanza con el orden de encendido 1-3-4-2; el cilindro en explosión está en rojo. La velocidad
  cambia sola: 15 rpm (2 s por paso), 60 rpm (0,5 s) y 150 rpm (0,2 s); el paso dura
  30000 / rpm ms. Con `VARIAR_VELOCIDAD` en `false` queda fija en `RPM_FIJAS`.

En el depurador: `g_cilindroActivo`, `g_colorActivo` (1 R, 2 G, 4 B, 7 blanco),
`g_maxEnablesActivos` (tiene que ser 1), `g_cilindroExplosion`, `g_ordenExplosion`
(1342 = 1-3-4-2), `g_paso`, `g_rpm`, `g_tPasoMs` y `g_pasoCableado`.

El LED de la BRK usa las mismas líneas de color y se enciende con 0, así que muestra el
complemento del color de la matriz; hay que mirar los LEDs de los cilindros.

La rutina llama ella misma a `barridoMultiplexacion()` y `avanzarSecuencia()` con la base de
1 ms del SysTick, porque los `Timer` internos de `LedCilindros` no funcionan tal como están.
Los colores de cada tiempo salen con la tabla de la clase, que no coincide con la de la
especificación (el rojo de la explosión sí sigue el orden 1-3-4-2). Ambos puntos están en
LedCilindros, en `comentarios.md`.

## PruebaBluetooth

El USART0 con el HC-05 (clases `Uart` y `ColaCircular`) a 9600 baudios 8N1, con los pines del
esquemático:

| Señal | Pin | BRK |
|---|---|---|
| UART TX → RXD del HC-05 | P0.24 | pin 10 |
| UART RX ← TXD del HC-05 | P0.11 | pin 24 (*open-drain*, pull-up R32) |

Con `PINES_HC05` en 0 usa TX P0.25 y RX P0.24, como hoy el proyecto principal: es el puerto
serie virtual de la BRK por USB y sirve para probar con una terminal de la PC sin el HC-05.

Dos modos, con `MODO_PRUEBA` en `pruebaBluetooth.h`:

- **`MODO_ECO`** (por defecto): todo byte recibido vuelve tal cual. LED **verde** mientras
  llegan bytes, **azul** tras medio segundo sin recibir.
- **`MODO_PROTOCOLO`**: habla el protocolo del tablero (`$payload*XX\n`, XX = XOR del payload en
  hexadecimal) con un parser propio. Cada 500 ms envía telemetría rotando `$VEL`, `$RPM` y
  `$COMB` con valores que cambian. A `$PWR,0|1` y `$CRU,0|1` válidos responde con la
  confirmación. Descarta sin responder las tramas con checksum mal, cabecera o campos inválidos,
  más de 32 caracteres o cortadas (más de 100 ms entre bytes). LED **verde** última trama OK,
  **rojo** última rechazada, **azul** sin tráfico en 2 s.

En el depurador: `g_bytesRx`, `g_bytesTx`, `g_tramasOk`, `g_tramasMal`, `g_motivoMal`
(1 checksum, 2 largo, 3 cabecera o campos, 4 cortada, 5 formato), `g_ultimoPayload`,
`g_tramasEnviadas`, `g_encendido` y `g_crucero`.

Antes de probar: emparejar el HC-05 desde el celular (PIN `1234` o `0000`; viene a 9600 baudios
en modo datos). En el modo eco, abrir una terminal Bluetooth y escribir: tiene que volver lo
mismo. En el modo protocolo se puede mandar a mano `$PWR,1*XX` (XX = XOR de `PWR,1`) o
conectar el tablero de Qt.
