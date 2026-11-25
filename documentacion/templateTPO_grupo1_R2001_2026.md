# Universidad Tecnológica Nacional
## Facultad Regional Buenos Aires — Departamento de Electrónica
### Informática II — Plan 2023 | Ciclo Lectivo 2026

---

# TPO: Trabajo Práctico Obligatorio
## Simulación Electrónica del Funcionamiento de un Automóvil

![Logo UTN.BA](images/logo_utnba.png)

---

### Datos Generales y Calificaciones

| Campo | Detalle |
| :--- | :--- |
| **Título del Proyecto** | Simulación electrónica del funcionamiento de un automóvil. |
| **Ciclo Lectivo** | 2026 |
| **Curso** | R2001 |
| **Grupo N°** | 2 |
| **Profesor** | Giura, Marcelo |
| **Auxiliares Docente** | Soccodato, Gabriel |

#### Integrantes del Grupo

| Apellido y Nombres | Legajo | Calificación Individual | Fecha |
| :--- | :---: | :---: | :---: |
| Arriondo, Alexis Damian | 138052-7 | | |
| Flores, Tomás Manuel | 177799-3 | | |
| Núñez, Sofía Fiamma | 233290-5 | | |

| Instancia | Calificación Grupal | Fecha |
| :--- | :---: | :---: |
| **Evaluación Final / Grupal** | | |

#### Observaciones Docentes

* **Observaciones primera entrega:**
  > *(Comentarios y observaciones del equipo docente)*

* **Observaciones segunda entrega:**
  > *(Comentarios y observaciones del equipo docente)*

---

## Contenidos Mínimos del TPO

### Índice

1. [Desarrollo de la idea fuerza](#1-desarrollo-de-la-idea-fuerza)
2. [Introducción](#2-introducción)
   - [2.1 Objetivos](#21-objetivos)
   - [2.2 Diagramas en bloques](#22-diagramas-en-bloques)
3. [Descripción Detallada](#3-descripción-detallada)
   - [3.1 Bloques – Proyecto general](#31-bloques--proyecto-general)
   - [3.2 Máquinas de estados (versión inicial)](#32-máquinas-de-estados-versión-inicial)
   - [3.3 Boceto UI](#33-boceto-ui)
   - [3.4 Especificaciones del sistema](#34-especificaciones-del-sistema)
     - [Tanque de combustible](#tanque-de-combustible)
     - [Motor](#motor)
     - [Secuencia de combustión y ciclo de 4 tiempos](#secuencia-de-combustión-y-ciclo-de-4-tiempos)
     - [Falla de la secuencia](#falla-de-la-secuencia)
     - [Transmisión](#transmisión)
     - [Display LCD](#display-lcd)
   - [3.5 Descripción del Hardware utilizado](#35-descripción-del-hardware-utilizado)
     - [Componentes](#componentes)
     - [Circuito (versión inicial)](#circuito-versión-inicial)
     - [Enlace a hojas de datos](#enlace-a-hojas-de-datos)
4. [Problemas encontrados a lo largo del desarrollo del TPO](#4-problemas-encontrados-a-lo-largo-del-desarrollo-del-tpo)
5. [Beneficios encontrados a lo largo del desarrollo del TPO](#5-beneficios-encontrados-a-lo-largo-del-desarrollo-del-tpo)
6. [Valoración del TPO expresado por los integrantes del grupo](#6-valoración-del-tpo-expresado-por-los-integrantes-del-grupo)
7. [Elementos a agregar o quitar para el desarrollo del TPO](#7-elementos-a-agregar-o-quitar-para-el-desarrollo-del-tpo)
8. [Conclusiones](#8-conclusiones)
9. [Bibliografía, links, etc.](#9-bibliografía-links-etc)

---

## 1. Desarrollo de la idea fuerza

Simulación simplificada del funcionamiento de un automóvil usando el microcontrolador **LPC845** para simular el encendido, gobierno y funcionamiento integral de un auto con motor de combustión interna. Al ser un modelo simplificado, el sistema se enfoca en los siguientes componentes y subsistemas:

* **Tanque de combustible:** Medición del nivel de líquido en un recipiente mediante un sensor de ultrasonido (**HC-SR04**), simulando las etapas de **sobrellenado, cargado, reserva y vacío**, además de detectar fallas por fluctuaciones anómalas con el motor encendido.
* **Motor:** Representado por un motor paso a paso (PAP) comandado por **CTimer**, cuya velocidad responde al pedal acelerador (analógico vía ADC) con filtros digitales, rampas de inercia y soporte para **velocidad crucero**.
* **Transmisión:** Representada por un segundo PAP independiente que simula una **caja automática de 4 marchas** con **selectora R — N — D**. En D las marchas se eligen solas según el régimen del motor y el balance dinámico entre acelerador y **pedal de freno**, emulando las relaciones de desmultiplicación reales.
* **Secuencia de combustión dentro del motor:** Representación visual del ciclo Otto de 4 tiempos y orden de encendido (1-3-4-2) mediante una matriz de 4 LEDs RGB multiplexados temporizados por **SysTick**, sincronizados con el régimen de giro.
* **Simulación de fallas y seguridad:** Detección de fallas críticas (mecánicas/eléctricas) mediante un pulsador conectado a una **interrupción externa (PINT)** que aborta la secuencia activa y detiene el vehículo.
* **Display LCD:** Instrumento de cabina encargado de reflejar la velocidad instantánea actual y los códigos/mensajes de fallas operativas del sistema.
* **Interfaz gráfica (GUI / Tablero virtual):** Tablero de control e instrumentación conectado inalámbricamente vía **Bluetooth (HC-06)**, que permite visualizar tacómetro, velocímetro, nivel de combustible y comandar el encendido global y modo crucero.

---

## 2. Introducción

### 2.1 Objetivos

* Diseñar e implementar **Máquinas de Estados Finitas (FSMs)** sincronizadas para modelar de forma modular el estado global del vehículo, la transmisión, el tanque de combustible y el ciclo de combustión.
* Realizar la adquisición y procesamiento de pulsos mediante el sensor de ultrasonido (**HC-SR04**) para la estimación de nivel de líquido en el tanque de combustible y detección de anomalías.
* Configurar y utilizar el periférico de interrupciones externas (**PINT**) para la detección inmediata de fallas críticas (mecánicas/eléctricas) simuladas mediante pulsador.
* Gestionar entradas analógicas mediante el conversor **ADC**, implementando algoritmos de filtrado digital (media móvil / EMA) y zonas muertas (*deadbands*) sobre las lecturas de los pedales de aceleración y freno.
* Generar secuencias de pulsos y temporización precisa mediante **CTimer** y **SysTick** para el gobierno de los actuadores paso a paso (drivers DRV8825) y la multiplexación de la matriz de LEDs RGB de 4 tiempos.
* Desarrollar una interfaz de comunicación serie asincrónica (**USART**) vinculada al módulo Bluetooth (**HC-06**) para la telemetría bidireccional en tiempo real hacia el tablero virtual.
* Controlar un display alfanumérico **LCD 1602** como instrumento de cabina para la visualización de velocidad instantánea y códigos de diagnóstico de fallas.

### 2.2 Diagramas en bloques

A fines de estructurar el sistema, el proyecto se divide en cuatro bloques funcionales principales:

* **Tanque de combustible:** Adquisición de nivel mediante ultrasonido HC-SR04, discretización en cuatro estados operativos (sobrellenado, cargado, reserva y vacío) y supervisión contra variaciones de nivel anómalas durante la marcha.
* **Motor:** Gobernado por la lectura del potenciómetro acelerador (ADC), genera el régimen de giro del motor PAP principal a través del CTimer, aplicando filtros digitales, rampas de inercia y control de velocidad crucero.
* **Transmisión:** Controla un segundo motor PAP independiente mediante una selectora R — N — D y una caja automática de 4 marchas, modulando su velocidad de acuerdo con las relaciones de desmultiplicación y el balance entre acelerador y freno.
* **Secuencia de combustión (Ciclo Otto):** Multiplexación temporal mediante SysTick de 4 LEDs RGB cátodo común, emulando los tiempos de admisión, compresión, explosión y escape de los 4 cilindros con orden de encendido real (1-3-4-2).

---

## 3. Descripción Detallada

### 3.1 Bloques – Proyecto general

A continuación se detalla la interconexión general entre sensores, entradas analógicas/digitales, el microcontrolador LPC845, la interfaz de usuario y los actuadores:

![Diagrama en Bloques del Proyecto General](images/01_bloques_proyecto_general.png)

---

### 3.2 Máquinas de estados (versión inicial)

#### 1. FSM General del Sistema y Motor
Control de estados `APAGADO`, `EN_MARCHA` y `FALLA`.

![FSM Sistema General](images/02_fsm_general.png)

Es la máquina principal: es la única que enciende y apaga el auto. Las demás máquinas no apagan por su cuenta; informan la condición (combustible vacío, falla) y reaccionan a `s_autoEnMarcha`.

**Enlace con el tablero (UI):** la inicialización establece el enlace Bluetooth con el tablero, que es necesario para arrancar y apagar el auto. Si la conexión se pierde con el auto en marcha, el microcontrolador no lo detecta ni cambia su comportamiento: el auto continúa funcionando hasta que el tablero se reconecte y ordene el apagado, o hasta que se agote el combustible o se detecte una falla. La pérdida de conexión se registra solo del lado del tablero.

**Convención de nombres:** `s_` evento, `e_<nombre>` evento de vencimiento del temporizador `t_<nombre>`, `m_` acción, `t_<nombre>_<tiempo>_<unidad>` arranque del temporizador (`S` = segundos) y `t_<nombre>_<tiempo>_stop` su detención (generada automáticamente), MAYÚSCULAS = variable.

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_ordenEncendido` | Tablero (UI) | Pulsación del botón *Encender*. Es un evento de un solo ciclo: se descarta después de cada evaluación de la FSM, haya o no transición. Así, una orden rechazada (auto no listo) no queda pendiente ni arranca el auto más tarde. |
| `s_ordenApagado` | Tablero (UI) | Pulsación del botón *Apagar*. Se descarta igual que `s_ordenEncendido`. |
| `s_isReadyArranque` | Calculado | Verdadero si se cumplen todas las condiciones de arranque: MedidorCombustible está en `CARGADO` o `RESERVA` (hay medición válida, no está vacío ni sobrellenado), no hay una falla de combustión activa (pulsador de falla liberado) y la selectora está en N. |
| `s_combustibleVacio` | MedidorCombustible | Verdadero mientras MedidorCombustible está en `VACIO`. |
| `s_errorDetectado` | Motor / MedidorCombustible | Otra máquina detectó una falla. La máquina que lo genera carga antes el código en `CODIGOFALLA`, solo si está en 0: mientras dura `FALLA` se mantiene la primera falla y las siguientes se ignoran. |
| `e_displayError` | Temporizador | Vencimiento de `t_displayError_005_S` (5 s en `FALLA`). |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_inicializarAuto()` | Estado inicial: `s_autoEnMarcha = 0`, `CODIGOFALLA = 0` (sin falla), selectora en N, descarta órdenes pendientes y deja el LCD en reposo. |
| `m_arrancar()` | `s_autoEnMarcha = 1`. Con esto el motor pasa a ralentí, la caja a `NEUTRO` y el medidor de combustible comienza a medir. |
| `m_avisarNoListo()` | Arranque rechazado (`s_ordenEncendido` con `s_isReadyArranque` falso): informa en el LCD y en el tablero la condición que lo impide (sin combustible, sobrellenado, error de medición o falla activa). El auto sigue en `APAGADO`. |
| `m_apagar()` | `s_autoEnMarcha = 0` y la selectora vuelve a N. Con esto se detienen el motor y la secuencia de cilindros, y la caja pasa a `APAGADA`. Con el auto apagado los pulsadores de la selectora no actúan, por lo que el próximo arranque siempre parte de N. |
| `m_displayError()` | Muestra `CODIGOFALLA` en el LCD y lo envía al tablero. |
| `m_borrarError()` | Al salir de `FALLA`: borra el código del LCD y del tablero y deja `CODIGOFALLA = 0`. |
| `t_displayError_005_S()` | Arranca el temporizador de 5 s que mantiene el auto en `FALLA`; al vencer genera `e_displayError`. |

**Códigos de falla (`CODIGOFALLA`)**

| Código | Falla | Generada por |
| :---: | :--- | :--- |
| `E01` | Interrupción de la secuencia de combustión (pulsador PINT) | Motor |
| `E02` | Error de medición del nivel de combustible | MedidorCombustible |

#### 2. FSM Tanque de Combustible
Control de estados `SIN_MEDIDA`, `SOBRELLENADO`, `CARGADO`, `RESERVA`, `VACIO` y `ERROR_MEDICION`.

![FSM Tanque de Combustible](images/03_fsm_tanque_combustible.png)

Cada estado es un nivel del tanque. La máquina no mide: el módulo del HC-SR04 mide en forma periódica, con el auto encendido o apagado, filtra las lecturas y mantiene actualizada `MEDIDA`. La máquina solo clasifica ese valor y detecta la falla de medición. No apaga el auto: el apagado lo decide la FSM Auto a partir de `s_combustibleVacio` y `s_errorDetectado`.

* Desde `SIN_MEDIDA` se pasa al nivel que corresponda con la primera lectura válida.
* Entre niveles solo se pasa al vecino (`SOBRELLENADO` ↔ `CARGADO` ↔ `RESERVA` ↔ `VACIO`), con histéresis para que el ruido de la medición no haga oscilar el estado. Una recarga desde `VACIO` pasa por `RESERVA` antes de llegar a `CARGADO`.
* Con el auto encendido, una anomalía en `CARGADO` o `RESERVA` lleva a `ERROR_MEDICION`. Al apagarse el auto se vuelve a `SIN_MEDIDA`, de modo que el próximo arranque parte de una medición nueva.

**Umbrales (`MEDIDA` en % del tanque; 100 % = marca de lleno)**

| Nivel | Se entra con | Se sale con |
| :--- | :--- | :--- |
| `SOBRELLENADO` | `MEDIDA > 100` | `MEDIDA <= 95` → `CARGADO` |
| `CARGADO` | `20 <= MEDIDA <= 100` (desde `SIN_MEDIDA`) | `> 100` → `SOBRELLENADO`; `< 20` → `RESERVA` |
| `RESERVA` | `MEDIDA < 20` | `>= 25` → `CARGADO`; `<= 0` → `VACIO` |
| `VACIO` | `MEDIDA <= 0` | `>= 5` → `RESERVA` |

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_nivelAnomalo` | Módulo HC-SR04 | Con el auto en marcha, 5 lecturas consecutivas en las que el nivel supera en más de 3 puntos porcentuales al mínimo registrado desde el arranque (el tanque está sellado y no puede subir), o en las que la lectura es inválida (sin eco o fuera de rango). Una lectura normal reinicia la cuenta, así que el ruido aislado no genera la falla. |
| `s_autoEnMarcha` | FSM Auto | Ver FSM Auto. |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_informarNivel()` | Envía al tablero y al LCD el nivel actual. El tablero muestra el aviso que corresponde mientras dure el estado: sobrellenado, reserva o vacío. |
| `m_avisarErrorMedicion()` | Si `CODIGOFALLA` es 0 lo carga con `E02` y genera `s_errorDetectado`. |

**Variables**

| Variable | Significado |
| :--- | :--- |
| `MEDIDA` | Nivel filtrado en % (0 a más de 100). Vale -1 hasta la primera lectura válida. |

#### 3. FSM Secuencia de Combustión de Cilindros (Ciclo Otto de 4 tiempos)
Control de estados `APAGADO`, `ADMISION`, `COMPRESION`, `EXPLOSION`, `ESCAPE` y `ERROR_COMBUSTION`.

![FSM Secuencia de Combustión](images/04_fsm_secuencia_combustion.png)

Cada estado es el tiempo en que se encuentra el cilindro 1; los otros tres cilindros quedan determinados por la tabla de secuencia de conmutación (ver Secuencia de combustión): `EXPLOSION` = paso 0, `ESCAPE` = paso 1, `ADMISION` = paso 2 y `COMPRESION` = paso 3. El orden de los estados es fijo, por lo que un único evento (`s_finPaso`) avanza la secuencia. La velocidad del motor PAP (acelerador, rampas, velocidad crucero) la controla el módulo del motor en forma continua y no forma parte de esta máquina.

* Al ponerse en marcha el auto se arranca el motor en ralentí y la secuencia comienza en `ADMISION`.
* En cada tiempo se evalúa primero la falla, luego el apagado del auto y por último el fin del paso, de modo que una falla nunca se pierde por coincidir con otro evento.
* Ante la interrupción de la secuencia se detienen de inmediato el motor y los LEDs y se informa la falla `E01`. La máquina queda en `ERROR_COMBUSTION` hasta que la FSM Auto apaga el auto.

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_finPaso` | SysTick | Transcurrió el tiempo de un paso de la secuencia: $T_{paso} = 30000 / 	ext{rpm}$ ms. |
| `s_interrupcionSecuencia` | Pulsador de falla (PINT) | Se presionó el pulsador que simula la falla mecánica o electrónica. |
| `s_autoEnMarcha` | FSM Auto | Ver FSM Auto. |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_arrancarMotor()` | Habilita el motor PAP en ralentí (15 rpm), arranca la temporización de pasos y carga en los LEDs el paso 2 (`ADMISION`). |
| `m_avanzarPaso()` | Carga en los LEDs el paso siguiente de la tabla de secuencia. |
| `m_detenerMotor()` | Detiene el motor PAP y la temporización de pasos y apaga los LEDs. Solo actúa sobre las salidas de esta máquina; el apagado del auto lo decide la FSM Auto. |
| `m_avisarFallaCombustion()` | Si `CODIGOFALLA` es 0 lo carga con `E01` y genera `s_errorDetectado`. |

#### 4. FSM Transmisión (Caja automática)
Control de estados `APAGADA`, `NEUTRO`, `MARCHA_ATRAS`, `PRIMERA_VELOCIDAD`, `SEGUNDA_VELOCIDAD`, `TERCERA_VELOCIDAD` y `CUARTA_VELOCIDAD`. `APAGADA` indica que la caja no es accionable (motor apagado); al encenderse el motor se pasa a `NEUTRO`. Las posiciones de la selectora corresponden a estados: R = `MARCHA_ATRAS`, N = `NEUTRO` y D = cualquiera de las cuatro velocidades, entre las que se pasa automáticamente según el régimen del motor (ver la sección Transmisión). Desde cualquier marcha, el punto muerto o el apagado del motor llevan a `NEUTRO`, y si el motor está apagado se continúa a `APAGADA`.

![FSM Transmisión - Caja automática](images/05_fsm_transmision_caja.png)

---

### 3.3 Boceto UI

Propuesta de distribución del panel de instrumentos (tablero virtual) con vinculación Bluetooth:

![Boceto de Interfaz de Usuario](images/07_boceto_ui.png)

---

### 3.4 Especificaciones del sistema

#### Tanque de combustible:
* Un recipiente que mide el nivel de líquido utilizando el sensor de ultrasonido **HC-SR04**.
* El nivel se envía a la interfaz gráfica en tiempo real.
* El nivel de líquido se irá drenando del recipiente para reproducir la baja de nivel.
* Mientras el auto esté encendido, un aumento de nivel indica una falla en la medición, ya que se asume que el tanque está sellado. Emitir alerta (código `E02`) y apagar el auto de inmediato. Se aplican criteros para evitar que el incremento de nivel sea causado por ruido.
* Se establecen 4 niveles principales:
  * **Sobrellenado:** Alerta por rebasado - el auto no debe arrancar.
  * **Cargado:** Funcionamiento normal del vehículo.
  * **Reserva:** Aviso de poco combustible en la UI hasta reponer nivel. No modifica el estado actual del auto.
  * **Vacío:** Causa el apagado del sistema.

#### Motor:
El motor está representado por dos bloques:
1. **Motor PAP:** Controlado mediante el periférico **CTimer** que gira simulando un acelerador gobernado mediante un mecanismo de pedal (potenciómetro).
   * Se establece una velocidad mínima (**ralentí: 15 rpm**) y una velocidad máxima (**150 rpm**).
   * La velocidad varía de acuerdo con el valor del potenciómetro que representa al acelerador - utilización del ADC para realizar esta conversión.
   * Para una representación fidedigna, se aplican los siguientes filtros digitales para mitigar el ruido de conversión:
     * Una media móvil exponencial aplicada al valor obtenido.
     * Una banda muerta (*deadband*) para evitar errores por oscilaciones en los bits menos significativos y otra en cada uno de los extremos del potenciómetro para que marquen exactamente 15 y 150 rpm, evitando el ruido que puede causar la tolerancia mecánica del mismo.
   * Los cambios de velocidad se ejecutan mediante una rampa de aceleración/desaceleración para asemejarse a la inercia de un motor real y no generar cambios bruscos en los motores.
   * **Velocidad crucero:** El motor puede configurarse en una velocidad fija mediante una instrucción enviada desde el tablero virtual. Este modo solo opera en el cambio máximo y se desactiva tanto por orden del tablero como ante la detección del accionamiento del pedal de freno.

#### Secuencia de combustión y ciclo de 4 tiempos:
* Circuito de 4 LEDs RGB multiplexados comandados por GPIO y temporizados por el **SysTick**, representando los 4 cilindros con el orden real de encendido: **1 - 3 - 4 - 2**.
* Convención de colores para cada tiempo del motor:
  * **R (Rojo):** Explosión
  * **G (Verde):** Escape
  * **B (Azul):** Admisión
  * **W (Blanco):** Compresión

##### Tabla de secuencia de conmutación de cilindros

| Paso | LED 1 (Cilindro 1) | LED 2 (Cilindro 2) | LED 3 (Cilindro 3) | LED 4 (Cilindro 4) | Cilindro en explosión |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **0** | **R** | G | W | B | **1** |
| **1** | G | B | **R** | W | **3** |
| **2** | B | W | G | **R** | **4** |
| **3** | W | **R** | B | G | **2** |

##### Codificación binaria de colores y máscaras de bits (Software)

Para el gobierno de la secuencia en el firmware ([`LedCilindros`](../TPOmovil/src/Modulos/LedCilindros/LedCilindros.h)), los estados de conmutación de cada cilindro se representan mediante **máscaras de bits (bitmasks)** binarias de 1 byte y no mediante números de paso (los pasos de la secuencia corresponden únicamente a los índices de fila 0, 1, 2 y 3):

| Color | Tiempo del motor | Canal / Bit | Valor decimal ($2^n$) | Valor binario (`B3 B2 B1 B0`) |
| :---: | :---: | :---: | :---: | :---: |
| **Rojo (R)** | Explosión | Bit 0 | **1** | `0 0 0 1` |
| **Verde (G)** | Escape | Bit 1 | **2** | `0 0 1 0` |
| **Azul (B)** | Admisión | Bit 2 | **4** | `0 1 0 0` |
| **Blanco (W)** | Compresión | Bit 3 | **8** | `1 0 0 0` |

> [!NOTE]
> **Origen del valor 8 y relación de hardware (RGB vs. RGBW):**
> El número **8** ($2^3$) corresponde a la activación del **Bit 3**, utilizado en la abstracción del módulo `LedCilindros` que asigna 4 salidas digitales independientes por cilindro (RGBW: R, G, B y un canal W dedicado). En caso de utilizar físicamente LEDs RGB estándar de 3 canales de color (como figura en el circuito esquemático), el color blanco no utiliza una línea física propia de valor 8, sino que se genera mediante la síntesis aditiva activando los tres canales en simultáneo:
> $$\text{Rojo} + \text{Verde} + \text{Azul} = 1 + 2 + 4 = \mathbf{7} \quad (\text{binario } 0111_2)$$

* **Multiplexado:** Los LEDs cátodo común son alimentados desde los 5V (mediante un par transistorizado PNP + NPN) con una base de tiempo fija de **4 ms** por cilindro, controlada mediante el systick para la conmutación entre cilindros. El barrido completo de los 4 LEDs dura 16 ms (≈ 62,5 Hz), logrando persistencia retiniana sin parpadeo perceptible.
* **Control de color y velocidad:** Cada paso de la secuencia (una fila de la tabla) dura medio giro del cigüeñal: $T_{paso} = 30000 / \text{rpm}$ ms. El tiempo oscila entre **2 s** (ralentí, 15 rpm) y **0,2 s** (velocidad máxima, 150 rpm). Se calcula a partir de las mismas rpm (ya filtradas y con rampa) que gobiernan el motor PAP, por lo que la secuencia queda sincronizada con su giro, incluso durante las rampas y en velocidad crucero. También es manejado mediante el systick.
* La cuenta entregada por el ADC se procesa para mantener la correspondencia exacta entre conmutación lumínica y régimen de giro:

##### Mapeo ADC vs. Velocidad PAP vs. Tiempo de Conmutación

| Cuenta del potenciómetro (ADC) | Velocidad del PAP | Tiempo de conmutación de colores | Porcentaje del acelerador |
| :---: | :---: | :---: | :---: |
| 0 | 15 rpm | 2,0 segundos | 0% (Ralentí) |
| 2000 | 80 rpm | 0,375 segundos | ~50% |
| 4095 | 150 rpm | 0,2 segundos | 100% (Acelerador a fondo) |

El tiempo de conmutación de colores es la duración de cada paso de la secuencia: $T_{paso} = 30000 / \text{rpm}$ ms (medio giro del cigüeñal). El ciclo completo de 4 pasos equivale a 2 vueltas del motor.

#### Falla de la secuencia:
* Se simula una falla mecánica o electrónica mediante un pulsador conectado a una **interrupción externa (PINT)**. Ante su detección, se aborta la secuencia y se suspende el funcionamiento del circuito.

#### Transmisión:
* Representada por un segundo motor PAP independiente del motor principal, que simula una **caja automática de 4 marchas**.
* **Selectora R — N — D**, manejada con los pulsadores de marcha (subir / bajar), en orden estricto R ↔ N ↔ D. Las marchas 1 a 4 dentro de D las elige el software.
* El giro de la transmisión depende de la marcha engranada:

  $$\text{rpm}_{transmisión} = \frac{\text{rpm}_{motor}}{\text{relación}_{marcha}}$$

  Con relación mayor que 1 (primeras marchas) la transmisión gira más lento que el motor; con relación menor que 1 (cuarta, *overdrive*) gira más rápido.

##### Tabla de relaciones de desmultiplicación

| Marcha | Relación | Motor | Transmisión |
| :---: | :---: | :---: | :---: |
| R | 3,0 (sentido inverso) | 15 → 150 rpm | 5 → 50 rpm |
| N | desacoplada | libre | se detiene |
| 1 | 3,0 | 15 → 135 rpm | 5 → 45 rpm |
| 2 | 1,8 | 75 → 135 rpm | 45 → 75 rpm |
| 3 | 1,2 | 90 → 135 rpm | 75 → 112 rpm |
| 4 | 0,8 | 90 → 150 rpm | 112 → 187 rpm |

El alcance de la transmisión (≈ 5 a 190 rpm, de 270 a 10 000 pasos/s con micropasos 1/16) queda dentro de lo que el motor 17HS2408 mueve sin carga a 12 V. Si a máxima velocidad pierde pasos, la relación de 4.ª se lleva a 1,0 (tope de 150 rpm).

##### Cambios automáticos (en D)
* **Continuidad:** al cambiar de marcha, la velocidad de la transmisión no salta; lo que salta es el régimen del motor, como la aguja del tacómetro en un auto real:

  $$\text{rpm}_{motor\,nueva} = \text{rpm}_{motor} \times \frac{\text{relación}_{nueva}}{\text{relación}_{anterior}}$$

  Después del salto, la rampa del motor vuelve a llevarlo hacia el valor que pide el acelerador. Así los cambios son suaves y secuenciales.
* **Subir de marcha:** cuando el motor alcanza **75 rpm o el 90 % del régimen pedido por el acelerador** (el mayor de los dos), salvo en 4.ª. Con el pedal a fondo sube a 135 rpm; con el pedal a la mitad, a 75 rpm; con el pedal suave (por debajo de 75 rpm pedidas) se queda en 1.ª.
* **Bajar de marcha:** cuando el motor cae por debajo de **40 rpm** (por freno o al soltar el acelerador), salvo en 1.ª. No se baja si el motor quedaría por encima de 150 rpm.
* **Histéresis:** después de subir, el motor queda en al menos 45 rpm (por encima de 40); después de bajar, queda entre 60 y 67 rpm (por debajo de 75). Así no se producen cambios repetidos de ida y vuelta.
* **Ejemplo, acelerador a fondo:** motor 15 → 135 rpm en 1.ª; pasa a 2.ª y cae a 81; sube a 135; pasa a 3.ª y cae a 90; sube a 135; pasa a 4.ª y cae a 90; sube a 150. La transmisión sube 5 → 45 → 75 → 112 → 187 rpm sin escalones.

##### Selectora y casos especiales
* **N (punto muerto):** la transmisión se desacopla y frena hasta detenerse con su propia rampa; el motor sigue al acelerador sin mover la transmisión.
* **R (marcha atrás):** solo se entra desde N y con la transmisión detenida. Usa la relación de 1.ª con el sentido de giro invertido y no hace cambios automáticos.
* **Velocidad crucero:** solo en 4.ª, como se indica en la sección del motor.
* **Velocidad del vehículo** (LCD y tablero): se obtiene de las rpm de la transmisión con un factor fijo. Con una rueda virtual de 2 m de circunferencia: km/h = rpm × 0,12 (a 187 rpm, ≈ 22 km/h).

#### Display LCD:
El display alfanumérico LCD refleja la siguiente información:
* Detalle de fallas operativas / código de error.
* Velocidad instantánea actual.

---

### 3.5 Descripción del Hardware utilizado

#### Componentes

* Microcontrolador: **LPC845-BRK** (NXP Semiconductors)
* Sensor de distancia: **HC-SR04** (Ultrasonido)
* Controladores de motor: Driver bipolar **DRV8825** (2 unidades)
* Actuadores paso a paso: Motor paso a paso NEMA 17 **17HS2408** (2 unidades)
* Módulo de comunicación inalámbrica: **HC-06** (Bluetooth UART)
* Interfaz de potencia / shield: **CNC Shield Arduino**
* Display alfanumérico: **LCD 1602B**
* Indicadores ópticos: **LED RGB** de cátodo común (4 unidades)
* Etapas de conmutación: Transistores NPN (**2N5551**) y PNP (**BC557**) con sus respectivas resistencias para limitación de corriente.

#### Circuito (versión inicial)

Diagrama en bloques de la hoja principal del esquemático (KiCad EDA 9.0.6): cada bloque es una hoja del circuito y las líneas son las señales que la conectan con la LPC845-BRK. El detalle de cada hoja está en el repositorio del CAD.

![Circuito en bloques - KiCad](images/08_circuito_bloques.png)

#### Enlace a hojas de datos

* [Sensor de ultrasonido HC-SR04](https://www.alldatasheet.com/datasheet-pdf/pdf/1132204/ETC2/HCSR04.html)
* [Módulo Bluetooth HC-06](https://www.alldatasheet.com/datasheet-pdf/download/1179032/ETC1/HC-06.html)
* [Driver para motor PAP DRV8825 (Texas Instruments)](https://www.alldatasheet.com/datasheet-pdf/pdf/432263/TI/DRV8825.html)
* [Módulo CNC Shield para drivers PAP](https://www.handsontec.com/dataspecs/cnc-3axis-shield.pdf)
* [Motor paso a paso bipolar NEMA 17 (17HS2408)](https://www.alldatasheet.com/datasheet-pdf/pdf/1796346/NINGBO/17HS2408.html)
* [Display LCD 1602B (Vishay / estándar alfanumérico)](https://www.vishay.com/docs/37484/lcd016n002bcfhet.pdf)

---

## 4. Problemas encontrados a lo largo del desarrollo del TPO

### Puesta en marcha
* *(Documentar dificultades experimentadas durante la integración de las placas, tensiones de alimentación compartidas de 5V y potencia de motores, ruidos parásitos).*

### Algoritmos
* *(Detalles sobre el filtrado del conversor ADC, rampas de aceleración del SCTimer y sincronismo de las FSMs).*

### Falta de información
* *(Documentación de pines conflictivos del LPC845, registros o librerías del fabricante).*

### Etc.
* *(Otros aspectos relevantes).*

---

## 5. Beneficios encontrados a lo largo del desarrollo del TPO

* *(Aspectos formativos, integración hardware-software, dominio de máquinas de estado finitas y periféricos del LPC845).*

---

## 6. Valoración del TPO expresado por los integrantes del grupo

* *(Opinión crítica y balance técnico del equipo de trabajo sobre la experiencia de diseño y laboratorio).*

---

## 7. Elementos a agregar o quitar para el desarrollo del TPO

* *(Propuestas de mejora pedagógicas, técnicas o de instrumental para futuras iteraciones del trabajo).*

---

## 8. Conclusiones

* *(Conclusiones técnicas alcanzadas respecto al cumplimiento de los objetivos y el desempeño del prototipo).*

---

## 9. Bibliografía, links, etc.

* *NXP Semiconductors*, UM11029: LPC84x User manual.
* *Texas Instruments*, DRV8825 Stepper Motor Controller IC Datasheet.
* Cátedra de Informática II, Guías de Trabajos Prácticos y Material de Laboratorio, UTN FRBA.

---

### Cátedra de Informática II
**Universidad Tecnológica Nacional — Facultad Regional Buenos Aires**
