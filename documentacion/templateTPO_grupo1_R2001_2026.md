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
   - [3.2 Máquinas de estados](#32-máquinas-de-estados)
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
     - [Circuito](#circuito)
     - [Mapa de pines y restricciones de hardware](#mapa-de-pines-y-restricciones-de-hardware)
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
* **Interfaz gráfica (GUI / Tablero virtual):** Tablero de control e instrumentación conectado inalámbricamente vía **Bluetooth (HC-05)**, que permite visualizar tacómetro, velocímetro, nivel de combustible y comandar el encendido global y modo crucero.

---

## 2. Introducción

### 2.1 Objetivos

* Diseñar e implementar **Máquinas de Estados Finitas (FSMs)** sincronizadas para modelar de forma modular el estado global del vehículo, la transmisión, el tanque de combustible y el ciclo de combustión.
* Realizar la adquisición y procesamiento de pulsos mediante el sensor de ultrasonido (**HC-SR04**) para la estimación de nivel de líquido en el tanque de combustible y detección de anomalías.
* Configurar y utilizar el periférico de interrupciones externas (**PINT**) para la detección inmediata de fallas críticas (mecánicas/eléctricas) simuladas mediante pulsador.
* Gestionar entradas analógicas mediante el conversor **ADC**, implementando algoritmos de filtrado digital (media móvil exponencial / EMA) y zonas muertas (*deadbands*) sobre las lecturas de los pedales de aceleración y freno.
* Generar secuencias de pulsos y temporización precisa mediante **CTimer** y **SysTick** para el gobierno de los actuadores paso a paso (drivers DRV8825) y la multiplexación de la matriz de LEDs RGB de 4 tiempos.
* Desarrollar una interfaz de comunicación serie asincrónica (**USART**) vinculada al módulo Bluetooth (**HC-05**) para la telemetría bidireccional en tiempo real hacia el tablero virtual.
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

> [!NOTE]
> La imagen `images/01_bloques_proyecto_general.png` corresponde a una versión preliminar (rotulada con `HC-06` y un único pulsador de selectora). La arquitectura vigente se encuentra actualizada en [mermaid_diagrama_de_flujo.txt](mermaid_diagrama_de_flujo.txt).

---

### 3.2 Máquinas de estados

#### 1. FSM Auto: Estado general del sistema
Control de estados `APAGADO`, `EN_MARCHA` y `FALLA`.

![FSM Sistema General](images/02_fsm_general.png)

> [!NOTE]
> Los PNG de las cuatro FSM (`02_...` a `05_...`) reflejan un exportado previo y están pendientes de regeneración desde [TPO.umf](TPO.umf) en uModelFactory. Las tablas y reglas de esta sección son la especificación vigente.

Es la máquina principal: es la única que enciende y apaga el auto. Las demás máquinas no apagan por su cuenta; informan la condición (combustible vacío, falla) y reaccionan a `s_autoEnMarcha`.

**Orden de evaluación:** el lazo principal evalúa las máquinas siempre en este orden: `MedidorCombustible → Motor → Auto → TransmisionCaja` (independiente del orden `<maquina0..3>` de definición en `TPO.umf`). Las máquinas que informan fallas van antes de la que decide, de modo que `Auto` ve en la misma pasada una falla ocurrida junto con una orden de apagado y la falla tiene prioridad. Con otro orden, una falla detectada después de que `Auto` pasó a `APAGADO` quedaría cargada sin mostrarse ni borrarse, y provocaría una `FALLA` falsa en el próximo arranque. La caja va después de `Auto` para reaccionar al apagado o al encendido en la misma pasada (`0` ciclos de retardo); `Motor` y `MedidorCombustible` ven los cambios de `s_autoEnMarcha` en la pasada siguiente (`1` ciclo de retardo).

**Enlace con el tablero (UI):** la inicialización configura la UART hacia el módulo Bluetooth HC-05 (puente serie transparente; la conexión la inicia el tablero), que es necesario para recibir órdenes remotas de encendido y apagado. Si la conexión se pierde con el auto en marcha, el microcontrolador no lo detecta ni cambia su comportamiento: el auto continúa funcionando hasta que el tablero se reconecte y ordene el apagado, o hasta que se agote el combustible o se detecte una falla. La pérdida de conexión se registra solo del lado del tablero.

**Convención de nombres:** `s_` evento, `e_<nombre>` evento de vencimiento del temporizador `t_<nombre>`, `m_` acción, `t_<nombre>_<tiempo>_<unidad>` arranque del temporizador (`S` = segundos) y `t_<nombre>_<tiempo>_stop` su detención (generada automáticamente por la herramienta aunque no se invoque en las transiciones), MAYÚSCULAS = variable.

**Transiciones (en orden de prioridad)**

| Estado origen | Prioridad | Evento / Guardia | Acciones | Estado destino |
| :--- | :---: | :--- | :--- | :--- |
| *(Inicio)* | — | — | `m_inicializarAuto()` | `APAGADO` |
| `APAGADO` | 1 | `s_ordenEncendido && s_isReadyArranque` | `m_arrancar()` | `EN_MARCHA` |
| `APAGADO` | 2 | `s_ordenEncendido && !s_isReadyArranque` | `m_avisarNoListo()` | `APAGADO` |
| `EN_MARCHA` | 1 | `!s_errorDetectado && (s_ordenApagado \|\| s_combustibleVacio)` | `m_apagar()` | `APAGADO` |
| `EN_MARCHA` | 2 | `s_errorDetectado` | `t_displayError_005_S()`, `m_displayError()`, `m_apagar()` | `FALLA` |
| `FALLA` | 1 | `e_displayError` | `m_borrarError()` | `APAGADO` |

*(Si llega `s_ordenEncendido` durante los 5 s de `FALLA`, se descarta en silencio porque el código de falla ya está visible en pantalla).*

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_ordenEncendido` | Tablero (UI) | Pulsación del botón *Encender*. Es un evento de un solo ciclo: se descarta después de cada evaluación de la FSM, haya o no transición. Así, una orden rechazada (auto no listo) no queda pendiente ni arranca el auto más tarde. |
| `s_ordenApagado` | Tablero (UI) | Pulsación del botón *Apagar*. Se descarta igual que `s_ordenEncendido`. |
| `s_isReadyArranque` | Calculado | Verdadero si se cumplen todas las condiciones de arranque: `MedidorCombustible` está en `CARGADO` o `RESERVA` (hay medición válida, no está en `SIN_MEDIDA`, `VACIO` ni `SOBRELLENADO`), no hay una falla de combustión activa (pulsador de falla liberado ni `CODIGOFALLA != 0`), el freno está pisado (`s_freno`) y el acelerador está en reposo (`!s_acelerando`, dentro de la banda muerta del extremo inferior). Se evalúa solo en la pasada en que llega `s_ordenEncendido`. La selectora siempre está en N con el auto apagado: lo garantiza la FSM `TransmisionCaja`, que pasa de `APAGADA` a `NEUTRO` en cada arranque. |
| `s_combustibleVacio` | MedidorCombustible | Verdadero mientras `MedidorCombustible` está en `VACIO`. |
| `s_errorDetectado` | Calculado | Verdadero si `CODIGOFALLA` es distinto de 0. `Motor` y `MedidorCombustible` informan una falla cargando su código en `CODIGOFALLA`, solo si está en 0: mientras dura `FALLA` se mantiene la primera falla (`MedidorCombustible` precede a `Motor` en el lazo) y las siguientes se ignoran. Al borrarse el código (`m_borrarError()`) el evento deja de ser verdadero, sin una bandera aparte que limpiar. |
| `e_displayError` | Temporizador | Vencimiento de `t_displayError_005_S` (5 s en `FALLA`). Se descarta tras disparar la transición. |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_inicializarAuto()` | Estado inicial: `s_autoEnMarcha = 0`, `CODIGOFALLA = 0` (sin falla), descarta órdenes pendientes, deja el LCD en reposo e informa al tablero que el auto está apagado. |
| `m_arrancar()` | `s_autoEnMarcha = 1` e informa al tablero que el auto está en marcha. Con esto el motor pasa a ralentí y la caja a `NEUTRO`. |
| `m_avisarNoListo()` | Arranque rechazado (`s_ordenEncendido` con `s_isReadyArranque` falso): informa en el LCD y en el tablero la condición que lo impide (sin medición válida `SIN_MEDIDA`, tanque `VACIO`, `SOBRELLENADO`, falla de combustión activa, freno sin pisar o acelerador pisado). En `APAGADO` nunca puede haber `ERROR_MEDICION` porque al apagarse pasa a `SIN_MEDIDA`. El auto sigue en `APAGADO`. |
| `m_apagar()` | `s_autoEnMarcha = 0` e informa al tablero que el auto está apagado (sin borrar `CODIGOFALLA` ni el mensaje del LCD si proviene de `FALLA`). Con esto se detienen el motor y la secuencia de cilindros, y la caja pasa a `APAGADA`. `Auto` no toca la selectora: la caja vuelve a N sola en el próximo arranque. |
| `m_displayError()` | Muestra `CODIGOFALLA` en el LCD y lo envía al tablero con el mismo formato (`E01`, `E02`). |
| `m_borrarError()` | Al salir de `FALLA`: borra el código del LCD y del tablero y deja `CODIGOFALLA = 0`. |
| `t_displayError_005_S()` | Arranca el temporizador de 5 s que mantiene el auto en `FALLA`; al vencer genera `e_displayError`. |

**Variables**

| Variable | Significado |
| :--- | :--- |
| `CODIGOFALLA` | Código de falla activo (`0` = sin falla, `E01` = falla de combustión, `E02` = error de medición). Lo escriben `Motor` y `MedidorCombustible` solo si vale `0`, y lo limpia `Auto` en `m_inicializarAuto()` y `m_borrarError()`. |
| `s_autoEnMarcha` | Señal booleana de marcha global (`0` / `1`). Escrita exclusivamente por `Auto` (`m_arrancar()`, `m_apagar()`, `m_inicializarAuto()`) y declarada como evento compartido para `MedidorCombustible`, `Motor` y `TransmisionCaja`. |

**Códigos de falla (`CODIGOFALLA`)**

| Código | Falla | Generada por |
| :---: | :--- | :--- |
| `E01` | Interrupción de la secuencia de combustión (pulsador PINT) | Motor |
| `E02` | Error de medición del nivel de combustible | MedidorCombustible |

#### 2. FSM MedidorCombustible: Nivel del tanque de combustible
Control de estados `SIN_MEDIDA`, `SOBRELLENADO`, `CARGADO`, `RESERVA`, `VACIO` y `ERROR_MEDICION`.

![FSM Tanque de Combustible](images/03_fsm_tanque_combustible.png)

> [!NOTE]
> Imagen pendiente de regeneración desde [TPO.umf](TPO.umf) (la versión embebida conserva estados preliminares ya reemplazados).

Cada estado es un nivel del tanque. La máquina no mide: el módulo del HC-SR04 mide en forma periódica, con el auto encendido o apagado, filtra las lecturas y mantiene actualizada `MEDIDA`. La máquina solo clasifica ese valor y detecta la falla de medición. No apaga el auto: el apagado lo decide la FSM `Auto` a partir de `s_combustibleVacio` y `s_errorDetectado`.

* Desde `SIN_MEDIDA` se pasa al nivel que corresponda con la primera lectura válida (`MEDIDA >= 0`); mientras `MEDIDA == -1` (o `< 0`), permanece en `SIN_MEDIDA`.
* Entre niveles solo se pasa al vecino (`SOBRELLENADO` ↔ `CARGADO` ↔ `RESERVA` ↔ `VACIO`), con histéresis para que el ruido de la medición no haga oscilar el estado. Una recarga desde `VACIO` pasa por `RESERVA` antes de llegar a `CARGADO` (ante un salto brusco de más de una banda, atraviesa los estados intermedios a razón de uno por pasada).
* Con el auto encendido, una anomalía en `SOBRELLENADO`, `CARGADO` o `RESERVA` lleva a `ERROR_MEDICION` (`s_nivelAnomalo && s_autoEnMarcha`). La condición de auto encendido figura en la transición y no solo dentro del evento: así, con el auto apagado, no puede entrar en `ERROR_MEDICION`. Desde `ERROR_MEDICION`, al apagarse el auto (`!s_autoEnMarcha`) se vuelve a `SIN_MEDIDA` y se descarta la medición anterior (`m_reiniciarMedicion()`), de modo que el nivel se vuelve a clasificar con lecturas nuevas y no con el valor tomado durante la anomalía. Los demás niveles se mantienen con el auto apagado, porque la medición continúa.

**Transiciones (en orden de prioridad)**

| Estado origen | Prioridad | Evento / Guardia | Acciones | Estado destino |
| :--- | :---: | :--- | :--- | :--- |
| *(Inicio)* | — | — | `m_reiniciarMedicion()` | `SIN_MEDIDA` |
| `SIN_MEDIDA` | 1 | `MEDIDA > 100` | `m_informarNivel()` | `SOBRELLENADO` |
| `SIN_MEDIDA` | 2 | `MEDIDA >= 20 && MEDIDA <= 100` | `m_informarNivel()` | `CARGADO` |
| `SIN_MEDIDA` | 3 | `MEDIDA > 0 && MEDIDA < 20` | `m_informarNivel()` | `RESERVA` |
| `SIN_MEDIDA` | 4 | `MEDIDA == 0` | `m_informarNivel()` | `VACIO` |
| `SOBRELLENADO` | 1 | `s_nivelAnomalo && s_autoEnMarcha` | `m_avisarErrorMedicion()` | `ERROR_MEDICION` |
| `SOBRELLENADO` | 2 | `MEDIDA <= 95` | `m_informarNivel()` | `CARGADO` |
| `CARGADO` | 1 | `s_nivelAnomalo && s_autoEnMarcha` | `m_avisarErrorMedicion()` | `ERROR_MEDICION` |
| `CARGADO` | 2 | `MEDIDA > 100` | `m_informarNivel()` | `SOBRELLENADO` |
| `CARGADO` | 3 | `MEDIDA < 20` | `m_informarNivel()` | `RESERVA` |
| `RESERVA` | 1 | `s_nivelAnomalo && s_autoEnMarcha` | `m_avisarErrorMedicion()` | `ERROR_MEDICION` |
| `RESERVA` | 2 | `MEDIDA >= 25` | `m_informarNivel()` | `CARGADO` |
| `RESERVA` | 3 | `MEDIDA <= 0` | `m_informarNivel()` | `VACIO` |
| `VACIO` | 1 | `MEDIDA >= 5` | `m_informarNivel()` | `RESERVA` |
| `ERROR_MEDICION` | 1 | `!s_autoEnMarcha` | `m_reiniciarMedicion()` | `SIN_MEDIDA` |

**Umbrales (`MEDIDA` en % del tanque; `100 %` = marca de lleno; `-1` = sin lectura)**

| Nivel | Desde `SIN_MEDIDA` | Desde estado vecino | Sale hacia vecino |
| :--- | :--- | :--- | :--- |
| `SOBRELLENADO` | `MEDIDA > 100` | `> 100` (desde `CARGADO`) | `<= 95` → `CARGADO` |
| `CARGADO` | `20 <= MEDIDA <= 100` | `<= 95` (desde `SOBRELLENADO`) o `>= 25` (desde `RESERVA`) | `> 100` → `SOBRELLENADO`; `< 20` → `RESERVA` |
| `RESERVA` | `0 < MEDIDA < 20` | `< 20` (desde `CARGADO`) o `>= 5` (desde `VACIO`) | `>= 25` → `CARGADO`; `<= 0` → `VACIO` |
| `VACIO` | `MEDIDA == 0` | `<= 0` (desde `RESERVA`) | `>= 5` → `RESERVA` |

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_nivelAnomalo` | Módulo HC-SR04 | Con el auto en marcha, 5 lecturas consecutivas en las que el nivel supera en más de 3 puntos porcentuales al mínimo registrado desde el arranque (el tanque está sellado y no puede subir), o en las que la lectura es inválida (sin eco o fuera de rango). Una lectura normal reinicia la cuenta, así que el ruido aislado no genera la falla. No queda retenido: deja de ser verdadero solo, porque la cuenta y el mínimo se reinician al arrancar el auto y con `m_reiniciarMedicion()`. |
| `s_autoEnMarcha` | FSM Auto | Ver FSM Auto. |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_informarNivel()` | Actualiza el estado del nivel en el tablero y en el LCD al cambiar a un nivel válido (no se invoca al entrar a `ERROR_MEDICION` ni al volver a `SIN_MEDIDA`). La telemetría continua de porcentaje y estado (`$COMB`) se envía periódicamente por UART cada 200 ms. |
| `m_reiniciarMedicion()` | Pide al módulo del HC-SR04 que descarte la medición: deja `MEDIDA` en -1 y reinicia el filtro y la detección de anomalías (cuenta de lecturas anómalas y mínimo registrado), de modo que el próximo valor y el próximo `s_nivelAnomalo` salgan solo de lecturas nuevas. Se ejecuta al iniciar y al volver de `ERROR_MEDICION` a `SIN_MEDIDA`. La máquina no escribe `MEDIDA` directamente. |
| `m_avisarErrorMedicion()` | Si `CODIGOFALLA` es 0 lo carga con `E02`, con lo que `s_errorDetectado` pasa a verdadero. |

**Variables**

| Variable | Significado |
| :--- | :--- |
| `MEDIDA` | Nivel filtrado en % (0 a más de 100). La escribe solo el módulo del HC-SR04; la máquina solo la lee. El módulo la deja en -1 (sin lectura válida todavía) al iniciar y cada vez que la máquina pide `m_reiniciarMedicion()`, y entrega cada lectura válida limitada a 0 como mínimo: una lectura con ruido por debajo de la marca de vacío (por ejemplo -2 %) se informa como 0. Así -1 significa únicamente "sin lectura" y la máquina no queda detenida en `SIN_MEDIDA` con un tanque vacío. La máquina lee `MEDIDA` una sola vez por pasada, para que todas sus condiciones usen el mismo valor aunque el módulo la actualice en medio de la evaluación. |

#### 3. FSM Motor: Secuencia de Combustión de Cilindros (Ciclo Otto de 4 tiempos)
Control de estados `APAGADO`, `ADMISION`, `COMPRESION`, `EXPLOSION`, `ESCAPE` y `ERROR_COMBUSTION`.

![FSM Secuencia de Combustión](images/04_fsm_secuencia_combustion.png)

> [!NOTE]
> Imagen pendiente de regeneración desde [TPO.umf](TPO.umf).

Cada estado es el tiempo en que se encuentra el cilindro 1; los otros tres cilindros quedan determinados por la tabla de secuencia de conmutación (ver Secuencia de combustión): `EXPLOSION` = paso 0, `ESCAPE` = paso 1, `ADMISION` = paso 2 y `COMPRESION` = paso 3. El orden de los estados es fijo, por lo que un único evento (`s_finPaso`) avanza la secuencia. La velocidad del motor PAP (acelerador, rampas, velocidad crucero) la controla el módulo del motor en forma continua y no forma parte de esta máquina.

* Al ponerse en marcha el auto se arranca el motor en ralentí y la secuencia comienza en `ADMISION`.
* En cada tiempo se evalúa primero la falla con el auto en marcha (`s_interrupcionSecuencia && s_autoEnMarcha`), luego el apagado del auto (`!s_autoEnMarcha`) y por último el fin del paso (`s_finPaso`). Exigir `s_autoEnMarcha` en la falla evita que, tras un apagado de `Auto` en la misma vuelta (1 ciclo antes de que `Motor` vea `!s_autoEnMarcha`), una pulsación tardía cargue `E01` con `Auto` ya en `APAGADO`.
* Ante la interrupción de la secuencia se detienen de inmediato el motor y los LEDs y se informa la falla `E01`. La máquina queda retenida en `ERROR_COMBUSTION` hasta la pasada siguiente, en que ve `!s_autoEnMarcha` (puesto a `0` por `Auto` al entrar a `FALLA`) y regresa a `APAGADO` sin acciones adicionales (el motor ya fue detenido al entrar a `ERROR_COMBUSTION`).

**Transiciones (en orden de prioridad)**

| Estado origen | Prioridad | Evento / Guardia | Acciones | Estado destino |
| :--- | :---: | :--- | :--- | :--- |
| *(Inicio)* | — | — | `m_detenerMotor()` | `APAGADO` |
| `APAGADO` | 1 | `s_autoEnMarcha` | `m_arrancarMotor()` | `ADMISION` |
| `ADMISION` | 1 | `s_interrupcionSecuencia && s_autoEnMarcha` | `m_detenerMotor()`, `m_avisarFallaCombustion()` | `ERROR_COMBUSTION` |
| `ADMISION` | 2 | `!s_autoEnMarcha` | `m_detenerMotor()` | `APAGADO` |
| `ADMISION` | 3 | `s_finPaso` | `m_avanzarPaso()` | `COMPRESION` |
| `COMPRESION` | 1 | `s_interrupcionSecuencia && s_autoEnMarcha` | `m_detenerMotor()`, `m_avisarFallaCombustion()` | `ERROR_COMBUSTION` |
| `COMPRESION` | 2 | `!s_autoEnMarcha` | `m_detenerMotor()` | `APAGADO` |
| `COMPRESION` | 3 | `s_finPaso` | `m_avanzarPaso()` | `EXPLOSION` |
| `EXPLOSION` | 1 | `s_interrupcionSecuencia && s_autoEnMarcha` | `m_detenerMotor()`, `m_avisarFallaCombustion()` | `ERROR_COMBUSTION` |
| `EXPLOSION` | 2 | `!s_autoEnMarcha` | `m_detenerMotor()` | `APAGADO` |
| `EXPLOSION` | 3 | `s_finPaso` | `m_avanzarPaso()` | `ESCAPE` |
| `ESCAPE` | 1 | `s_interrupcionSecuencia && s_autoEnMarcha` | `m_detenerMotor()`, `m_avisarFallaCombustion()` | `ERROR_COMBUSTION` |
| `ESCAPE` | 2 | `!s_autoEnMarcha` | `m_detenerMotor()` | `APAGADO` |
| `ESCAPE` | 3 | `s_finPaso` | `m_avanzarPaso()` | `ADMISION` |
| `ERROR_COMBUSTION` | 1 | `!s_autoEnMarcha` | *(ninguna)* | `APAGADO` |

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_finPaso` | SysTick | Transcurrió el tiempo de un paso de la secuencia: $T_{paso} = 30000 / \text{rpm}$ ms. Al igual que `s_interrupcionSecuencia`, se limpia al detener/arrancar el motor y se descarta si la máquina no está en un tiempo activo. |
| `s_interrupcionSecuencia` | Pulsador de falla (PINT) | Se presionó el pulsador que simula la falla mecánica o electrónica. La interrupción solo marca el evento, y la máquina lo descarta tras cada evaluación, haya o no transición: una pulsación con el motor apagado no provoca una falla en el próximo arranque. Que el pulsador siga presionado se controla aparte, leyendo el pin en `s_isReadyArranque`. |
| `s_autoEnMarcha` | FSM Auto | Ver FSM Auto. |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_arrancarMotor()` | Habilita el motor PAP en ralentí (15 rpm), arranca la temporización de pasos (limpiando pasos pendientes) y carga en los LEDs el paso 2 (`ADMISION`). |
| `m_avanzarPaso()` | Carga en los LEDs el paso siguiente de la tabla de secuencia. |
| `m_detenerMotor()` | Detiene el motor PAP y la temporización de pasos (descartando `s_finPaso` pendiente) y apaga los LEDs. Solo actúa sobre las salidas de esta máquina; el apagado del auto lo decide la FSM `Auto`. |
| `m_avisarFallaCombustion()` | Si `CODIGOFALLA` es 0 lo carga con `E01`, con lo que `s_errorDetectado` pasa a verdadero. |

#### 4. FSM TransmisionCaja: Transmisión automática de 4 marchas
Control de estados `APAGADA`, `NEUTRO`, `MARCHA_ATRAS`, `PRIMERA_VELOCIDAD`, `SEGUNDA_VELOCIDAD`, `TERCERA_VELOCIDAD`, `CUARTA_VELOCIDAD` y `CUARTA_CRUCERO`.

![FSM Transmisión - Caja automática](images/05_fsm_transmision_caja.png)

> [!NOTE]
> Imagen pendiente de regeneración desde [TPO.umf](TPO.umf) (aún no incluye `CUARTA_CRUCERO`, los bloqueos de `NEUTRO` ni las salidas directas a `APAGADA`).

El estado de la máquina es la posición de la selectora: R = `MARCHA_ATRAS`, N = `NEUTRO` y D = cualquiera de las cuatro velocidades (`CUARTA_CRUCERO` es la 4.ª con velocidad crucero). Las marchas dentro de D las elige la máquina según el régimen del motor (ver la sección Transmisión). No hay un registro aparte de la posición de la selectora.

* `APAGADA` indica que el auto está apagado: los pulsadores de la selectora no actúan. Al ponerse en marcha el auto se pasa siempre a `NEUTRO`, por lo que todo arranque parte de N.
* La selectora se mueve de a una posición, en orden estricto R ↔ N ↔ D. Desde N solo se pasa a R o a D con la transmisión detenida y el freno pisado (bloqueo de la selectora, como en una caja automática real); desde R o desde cualquier velocidad de D se vuelve a N. Si en `NEUTRO` coinciden ambas pulsaciones en la misma pasada, `s_subirSelectora` (1.ª) tiene prioridad sobre `s_bajarSelectora` (R).
* En cada estado se evalúa primero el apagado del auto, luego la selectora, después la velocidad crucero (activación en `CUARTA_VELOCIDAD`, cancelación en `CUARTA_CRUCERO`) y por último el cambio automático. La caja no detecta fallas propias: ante cualquier falla la FSM `Auto` apaga el auto y la caja pasa a `APAGADA` desde el estado en que esté.
* **Velocidad crucero:** como solo opera en 4.ª, se modela como un estado más de la caja. Desde `CUARTA_VELOCIDAD`, la orden del tablero la activa solo con el acelerador pisado (`s_acelerando`), sin freno (`!s_freno`) y sin condición de rebaje (`!s_bajarMarcha`); fija las rpm del motor en el valor de ese momento y el acelerador deja de actuar. En `CUARTA_CRUCERO` no hay cambios automáticos: con el motor fijo en 4.ª no se dan las condiciones para bajar, y el freno primero la cancela. La orden de activación en cualquier otro estado, sin acelerar, frenando o por debajo de 40 rpm se descarta: la caja no depende de que el tablero deshabilite el botón. Pisar el freno o bajar la selectora la cancela, igual que la orden del tablero, y toda salida de `CUARTA_CRUCERO` (incluso por apagado) ejecuta `m_cancelarCrucero()`.
* **Tablero:** cada cambio de posición o de marcha se informa al tablero (`$MAR`), que habilita el botón de velocidad crucero solo en 4.ª. El tablero muestra la velocidad crucero como activa recién cuando la caja lo confirma (`$CRU`), por lo que toda activación y cancelación también se informa.

**Transiciones (en orden de prioridad)**

| Estado origen | Prioridad | Evento / Guardia | Acciones | Estado destino |
| :--- | :---: | :--- | :--- | :--- |
| *(Inicio)* | — | — | `m_apagarCaja()` | `APAGADA` |
| `APAGADA` | 1 | `s_autoEnMarcha` | `m_desacoplar()` | `NEUTRO` |
| `NEUTRO` | 1 | `!s_autoEnMarcha` | `m_apagarCaja()` | `APAGADA` |
| `NEUTRO` | 2 | `s_subirSelectora && s_cajaDetenida && s_freno` | `m_engranarPrimera()` | `PRIMERA_VELOCIDAD` |
| `NEUTRO` | 3 | `s_bajarSelectora && s_cajaDetenida && s_freno` | `m_engranarReversa()` | `MARCHA_ATRAS` |
| `MARCHA_ATRAS` | 1 | `!s_autoEnMarcha` | `m_apagarCaja()` | `APAGADA` |
| `MARCHA_ATRAS` | 2 | `s_subirSelectora` | `m_desacoplar()` | `NEUTRO` |
| `PRIMERA_VELOCIDAD` | 1 | `!s_autoEnMarcha` | `m_apagarCaja()` | `APAGADA` |
| `PRIMERA_VELOCIDAD` | 2 | `s_bajarSelectora` | `m_desacoplar()` | `NEUTRO` |
| `PRIMERA_VELOCIDAD` | 3 | `s_subirMarcha` | `m_subirMarcha()` | `SEGUNDA_VELOCIDAD` |
| `SEGUNDA_VELOCIDAD` | 1 | `!s_autoEnMarcha` | `m_apagarCaja()` | `APAGADA` |
| `SEGUNDA_VELOCIDAD` | 2 | `s_bajarSelectora` | `m_desacoplar()` | `NEUTRO` |
| `SEGUNDA_VELOCIDAD` | 3 | `s_bajarMarcha` | `m_bajarMarcha()` | `PRIMERA_VELOCIDAD` |
| `SEGUNDA_VELOCIDAD` | 4 | `s_subirMarcha` | `m_subirMarcha()` | `TERCERA_VELOCIDAD` |
| `TERCERA_VELOCIDAD` | 1 | `!s_autoEnMarcha` | `m_apagarCaja()` | `APAGADA` |
| `TERCERA_VELOCIDAD` | 2 | `s_bajarSelectora` | `m_desacoplar()` | `NEUTRO` |
| `TERCERA_VELOCIDAD` | 3 | `s_bajarMarcha` | `m_bajarMarcha()` | `SEGUNDA_VELOCIDAD` |
| `TERCERA_VELOCIDAD` | 4 | `s_subirMarcha` | `m_subirMarcha()` | `CUARTA_VELOCIDAD` |
| `CUARTA_VELOCIDAD` | 1 | `!s_autoEnMarcha` | `m_apagarCaja()` | `APAGADA` |
| `CUARTA_VELOCIDAD` | 2 | `s_bajarSelectora` | `m_desacoplar()` | `NEUTRO` |
| `CUARTA_VELOCIDAD` | 3 | `s_activarCrucero && s_acelerando && !s_freno && !s_bajarMarcha` | `m_activarCrucero()` | `CUARTA_CRUCERO` |
| `CUARTA_VELOCIDAD` | 4 | `s_bajarMarcha` | `m_bajarMarcha()` | `TERCERA_VELOCIDAD` |
| `CUARTA_CRUCERO` | 1 | `!s_autoEnMarcha` | `m_cancelarCrucero()`, `m_apagarCaja()` | `APAGADA` |
| `CUARTA_CRUCERO` | 2 | `s_bajarSelectora` | `m_cancelarCrucero()`, `m_desacoplar()` | `NEUTRO` |
| `CUARTA_CRUCERO` | 3 | `s_desactivarCrucero \|\| s_freno` | `m_cancelarCrucero()` | `CUARTA_VELOCIDAD` |

**Eventos**

| Evento | Origen | Significado |
| :--- | :--- | :--- |
| `s_subirSelectora` | Pulsador de marcha | Pulsación del botón que mueve la selectora hacia D (R → N → D). Es un evento de un solo ciclo, igual que `s_ordenEncendido`: si no produce transición (por ejemplo, ya en D o con el auto apagado) se descarta. |
| `s_bajarSelectora` | Pulsador de marcha | Pulsación del botón que mueve la selectora hacia R (D → N → R). Se descarta igual que `s_subirSelectora`. |
| `s_cajaDetenida` | Calculado | Verdadero si el motor PAP de la transmisión está detenido (terminó su rampa de frenado en N). |
| `s_subirMarcha` | Calculado | Verdadero si las rpm del motor alcanzan 75 o el 90 % de las rpm pedidas por el acelerador, el mayor de los dos, y el freno no está pisado. No tiene efecto en 4.ª. |
| `s_bajarMarcha` | Calculado | Verdadero si las rpm del motor caen por debajo de 40 (por freno o al soltar el acelerador). No tiene efecto en 1.ª. |
| `s_activarCrucero` | Tablero (UI) | Orden de activar la velocidad crucero (botón en estado desactivado). Se descarta igual que `s_ordenEncendido`. |
| `s_desactivarCrucero` | Tablero (UI) | Orden de desactivar la velocidad crucero (botón en estado activo). Se descarta igual que `s_ordenEncendido`. |
| `s_acelerando` | Calculado | Verdadero si el acelerador está pisado por encima de ralentí: las rpm pedidas superan 15, fuera de la banda muerta del extremo inferior del potenciómetro. |
| `s_freno` | Calculado | Verdadero si el pedal de freno está pisado, fuera de la banda muerta de su posición de reposo. Cualquier accionamiento cancela la velocidad crucero, y es condición para sacar la selectora de N. |
| `s_autoEnMarcha` | FSM Auto | Ver FSM Auto. |

**Acciones**

| Acción | Efecto |
| :--- | :--- |
| `m_apagarCaja()` | Detiene el motor PAP de la transmisión y deja la caja desacoplada. |
| `m_desacoplar()` | Punto muerto: la transmisión se desacopla y frena hasta detenerse con su propia rampa; el motor sigue al acelerador sin moverla. |
| `m_engranarPrimera()` | Entra en D: aplica la relación de 1.ª (3,0) con giro hacia adelante. |
| `m_engranarReversa()` | Entra en R: aplica la relación de 1.ª (3,0) con el sentido de giro invertido. En R no hay cambios automáticos. |
| `m_subirMarcha()` | Aplica la relación de la marcha siguiente y lleva las rpm del motor a $\text{rpm} \times \text{relación}_{nueva} / \text{relación}_{anterior}$, para que la velocidad de la transmisión no salte. |
| `m_bajarMarcha()` | Igual que `m_subirMarcha()`, con la marcha anterior. |
| `m_activarCrucero()` | Fija como objetivo del motor las rpm actuales, deja de seguir al acelerador e informa al tablero que la velocidad crucero está activa. |
| `m_cancelarCrucero()` | Restituye el control normal de pedales sobre el motor (acelerador con su rampa, o ralentí si el freno está pisado) e informa al tablero que la velocidad crucero está desactivada. |

---

### 3.3 Boceto UI

Propuesta de distribución del panel de instrumentos (tablero virtual) con vinculación Bluetooth:

![Boceto de Interfaz de Usuario](images/07_boceto_ui.png)

> [!NOTE]
> El boceto conservado en `images/07_boceto_ui.png` muestra etiquetas previas (`HC-06` y estado `MIDIENDO`). La interfaz vigente utiliza **HC-05** y los 6 estados actuales de `MedidorCombustible` (`SIN_MEDIDA` como estado inicial).

---

### 3.4 Especificaciones del sistema

#### Tanque de combustible:
* Un recipiente que mide el nivel de líquido utilizando el sensor de ultrasonido **HC-SR04**.
* El nivel se envía a la interfaz gráfica en tiempo real.
* El nivel de líquido se irá drenando del recipiente para reproducir la baja de nivel.
* Mientras el auto esté encendido, un aumento de nivel indica una falla en la medición, ya que se asume que el tanque está sellado. Se emite alerta (código `E02`), la FSM `Auto` apaga el auto y permanece 5 s en `FALLA` mostrando el código. Se aplican criterios para evitar que el incremento de nivel sea causado por ruido.
* Se establecen 4 niveles principales (además de `SIN_MEDIDA` y `ERROR_MEDICION`):
  * **Sobrellenado:** Alerta por rebasado - el auto no debe arrancar.
  * **Cargado:** Funcionamiento normal del vehículo.
  * **Reserva:** Aviso de poco combustible en el tablero y el LCD hasta reponer nivel. No modifica el estado actual del auto.
  * **Vacío:** Causa el apagado normal del sistema.

#### Motor:
El motor está representado por dos bloques funcionales:
1. **Motor PAP:** Controlado mediante el periférico **CTimer** que gira simulando un acelerador gobernado mediante un mecanismo de pedal (potenciómetro).
   * Se establece una velocidad mínima (**ralentí: 15 rpm**) y una velocidad máxima (**150 rpm**).
   * La velocidad varía de acuerdo con el valor del potenciómetro que representa al acelerador - utilización del ADC para realizar esta conversión.
   * Para una representación fidedigna, se aplican los siguientes filtros digitales para mitigar el ruido de conversión:
     * Una media móvil exponencial aplicada al valor obtenido.
     * Una banda muerta (*deadband*) para evitar errores por oscilaciones en los bits menos significativos y otra en cada uno de los extremos del potenciómetro para que marquen exactamente 15 y 150 rpm, evitando el ruido que puede causar la tolerancia mecánica del mismo.
   * **Freno sobre acelerador:** mientras el freno está pisado se ignora el acelerador y el objetivo del motor pasa a ralentí (ver Freno en la sección Transmisión).
   * Los cambios de velocidad se ejecutan mediante una rampa de aceleración/desaceleración para asemejarse a la inercia de un motor real y no generar cambios bruscos en los motores.
   * **Velocidad crucero:** El motor puede configurarse en una velocidad fija mediante una instrucción enviada desde el tablero virtual. Este modo solo se activa en el cambio máximo (`4.ª`) con el acelerador pisado (`s_acelerando`), sin freno (`!s_freno`) y sin condición de rebaje (`!s_bajarMarcha`); se desactiva por orden del tablero, al pisar el freno, al bajar la selectora a N o al apagarse el auto.
2. **Secuencia de combustión:** Representación luminosa del ciclo Otto de 4 tiempos mediante 4 LEDs RGB multiplexados, sincronizados con el régimen del motor PAP (detallada a continuación).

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
* Se simula una falla mecánica o electrónica mediante un pulsador conectado a una **interrupción externa (PINT)**. Ante su detección con el auto en marcha, se detienen de inmediato el motor PAP y los LEDs, se informa el código `E01` y la FSM `Auto` apaga el vehículo permaneciendo 5 s en `FALLA`.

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
| 2 | 1,8 | 75 → 135 rpm *(81 rpm tras el salto desde 1.ª a fondo)* | 41,7 → 75 rpm *(45 rpm al subir desde 1.ª a fondo)* |
| 3 | 1,2 | 90 → 135 rpm | 75 → 112 rpm |
| 4 | 0,8 | 90 → 150 rpm | 112 → 187 rpm |

El alcance de la transmisión (≈ 5 a 190 rpm, de 270 a 10 000 pasos/s con micropasos 1/16) queda dentro de lo que el motor 17HS2408 mueve sin carga a 12 V. Si a máxima velocidad pierde pasos, la relación de 4.ª se lleva a 1,0 (tope de 150 rpm).

##### Cambios automáticos (en D)
* **Continuidad:** al cambiar de marcha, la velocidad de la transmisión no salta; lo que salta es el régimen del motor, como la aguja del tacómetro en un auto real:

  $$\text{rpm}_{motor\,nueva} = \text{rpm}_{motor} \times \frac{\text{relación}_{nueva}}{\text{relación}_{anterior}}$$

  Después del salto, la rampa del motor vuelve a llevarlo hacia el valor que pide el acelerador. Así los cambios son suaves y secuenciales.
* **Subir de marcha:** cuando el motor alcanza **75 rpm o el 90 % del régimen pedido por el acelerador** (el mayor de los dos), salvo en 4.ª y salvo con el freno pisado. Al soltar el acelerador sin frenar sí puede subir, como en una caja automática real. Con el pedal a fondo sube a 135 rpm; con el pedal a la mitad, a 75 rpm; con el pedal suave (por debajo de 75 rpm pedidas) se queda en 1.ª.
* **Bajar de marcha:** cuando el motor cae por debajo de **40 rpm** (por freno o al soltar el acelerador), salvo en 1.ª.
* **Histéresis:** después de subir, el motor queda en al menos 45 rpm (por encima de 40); después de bajar, queda entre 60 y 67 rpm (por debajo de 75). Así no se producen cambios repetidos de ida y vuelta.
* **Ejemplo, acelerador a fondo:** motor 15 → 135 rpm en 1.ª; pasa a 2.ª y cae a 81; sube a 135; pasa a 3.ª y cae a 90; sube a 135; pasa a 4.ª y cae a 90; sube a 150. La transmisión sube 5 → 45 → 75 → 112 → 187 rpm sin escalones.

##### Selectora y casos especiales
* **N (punto muerto):** la transmisión se desacopla y frena hasta detenerse con su propia rampa; el motor sigue al acelerador sin mover la transmisión.
* **Bloqueo de la selectora:** para pasar de N a R o a D la transmisión debe estar detenida y el freno pisado. Si falta alguna de las dos condiciones, la pulsación se descarta.
* **R (marcha atrás):** solo se entra desde N. Usa la relación de 1.ª con el sentido de giro invertido y no hace cambios automáticos.
* **Velocidad crucero:** solo en 4.ª, como se indica en la sección del motor.
* **Velocidad del vehículo** (LCD y tablero): se obtiene de las rpm de la transmisión con un factor fijo. Con una rueda virtual de 2 m de circunferencia: km/h = rpm × 0,12 (a 187 rpm, ≈ 22 km/h).

##### Freno
El freno es un potenciómetro leído por el ADC con los mismos filtros que el acelerador (media móvil exponencial y bandas muertas). Su efecto es proporcional a cuánto se pisa y tiene prioridad sobre el acelerador. El motor nunca se detiene por frenar: entre el motor y la caja se modela un convertidor de par que patina, como en una caja automática real.

* **Prioridad:** con el freno pisado se ignora el acelerador y el objetivo del motor es ralentí (15 rpm). Pisar el freno cancela la velocidad crucero.
* **Sin freno (motor acoplado):** el motor sigue su objetivo con su rampa y la transmisión gira a $\text{rpm}_{motor} / \text{relación}_{marcha}$, como hasta ahora.
* **Con freno:** la transmisión desacelera en forma proporcional al freno, hasta **60 rpm/s** con el pedal a fondo (de ≈ 187 rpm a 0 en unos 3 s). El motor queda arrastrado por la transmisión:

  $$\text{rpm}_{motor} = \max(15,\ \text{rpm}_{transmisión} \times \text{relación}_{marcha})$$

  Mientras el motor baja se aplican los cambios automáticos (bajar de marcha por debajo de 40 rpm). Cuando $\text{rpm}_{transmisión} \times \text{relación}$ queda por debajo de 15, el convertidor patina: el motor se mantiene en ralentí y la transmisión sigue frenando hasta detenerse. El motor no se apaga.
* **Al soltar el freno:** la transmisión vuelve con una rampa limitada a $\text{rpm}_{motor} / \text{relación}$. Detenido en 1.ª, el auto vuelve a avanzar lento en ralentí (5 rpm de transmisión), como una caja automática real.
* **En N:** el freno se suma a la rampa de frenado propia de la transmisión (≈ 15 rpm/s), por lo que se detiene antes.
* **En R:** igual que en 1.ª, con el sentido de giro invertido.

#### Display LCD:
El display alfanumérico LCD (16×2) refleja la siguiente información:
* Velocidad instantánea actual (`km/h`).
* Detalle de fallas operativas / código de error (`E01`, `E02` durante `FALLA`).
* Avisos de arranque rechazado (`m_avisarNoListo()`) y estado/alertas del tanque (`m_informarNivel()`).

---

### 3.5 Descripción del Hardware utilizado

#### Componentes

* Microcontrolador: **LPC845-BRK** (NXP Semiconductors)
* Sensor de distancia: **HC-SR04** (Ultrasonido)
* Controladores de motor: Driver bipolar **DRV8825** (2 unidades)
* Actuadores paso a paso: Motor paso a paso NEMA 17 **17HS2408** (2 unidades, micropasos 1/16)
* Módulo de comunicación inalámbrica: **HC-05** (Bluetooth UART)
* Pedales: potenciómetros lineales de **10 kΩ** (2 unidades: acelerador y freno, leídos por el ADC)
* Pulsadores: **3 unidades** (falla por interrupción externa PINT, subir y bajar la selectora)
* Interfaz de potencia / shield: **CNC Shield Arduino**
* Display alfanumérico: **LCD 1602B**
* Indicadores ópticos: **LED RGB** de cátodo común (4 unidades)
* Etapas de conmutación: Transistores NPN (**2N5551**) y PNP (**BC557**) con sus respectivas resistencias para limitación de corriente.

#### Circuito

Diagrama en bloques de la hoja principal del esquemático (KiCad EDA 9.0.6): cada bloque es una hoja del circuito y las líneas son las señales que la conectan con la LPC845-BRK. El detalle de cada hoja está en el repositorio del CAD.

![Circuito en bloques - KiCad](images/08_circuito_bloques.png)

#### Mapa de pines y restricciones de hardware

Según la revisión actual del esquemático en el repositorio de hardware (`tpomovil_cad`):

| Pin LPC845 | Señal / Función | Restricción / Precaución para firmware |
| :--- | :--- | :--- |
| `PIO0_0` | `PINT_FALLA` (pulsador de falla) | Pull-up interno; el capacitor `C3` (100 nF) arranca descargado en reset (`0` por varios ms): configurar `PINT` por **flanco de bajada** o habilitar tras ~20 ms. |
| `PIO0_1` | `MARCHA_DOWN` (bajar selectora) | Habilitar pull-up interno; aplicar antirrebote para evitar saltos dobles `D → N → R`. |
| `PIO0_4` | `MARCHA_UP` (subir selectora) | Comparte línea con pulsador `USER` y pull-up de 10 kΩ de la BRK; aplicar antirrebote. |
| `PIO0_6` / `PIO0_23` | `ADC_ACEL` (`ADC_1`) / `ADC_FRENO` (`ADC_3`) | Pull-downs de 100 kΩ a GND evitan lecturas flotantes si un pedal está desconectado. |
| `PIO0_8` / `PIO0_9` | `LCD_D7` / `EN_C4` | Corresponden a `XTALIN`/`XTALOUT` (sin cristal soldado): **no** habilitarlos en `PINENABLE0` de SWM. |
| `PIO0_10` | *(Sin uso)* | Pin *open-drain* real sin pull-up interno: configurar como salida en bajo (`0`) para no dejarlo flotante. |
| `PIO0_11` / `PIO0_24` | `UART RX` (`HC-05 TXD`) / `UART TX` (`HC-05 RXD`) | `PIO0_11` es *open-drain* real con pull-up externo `R32` de 10 kΩ. (`PIO0_30` y `PIO0_31` están puenteados por `R19`). |
| `PIO0_13`..`PIO0_15`, `PIO0_9` | `EN_C3`..`EN_C1`, `EN_C4` | Cátodos multiplexados de los 4 cilindros (pull-downs en base evitan destellos en reset). |
| `PIO1_2` / `PIO1_0` / `PIO1_1` | `LED_R` / `LED_G` / `LED_B` | Coinciden en color con el LED RGB integrado de la BRK (activo alto en los cilindros). |
| `PIO0_16` / `PIO0_17` | `STEP_TRANSMISION` / `DIR_TRANSMISION` | Eje Y del CNC Shield. |
| `PIO0_19` / `PIO0_20` | `STEP_MOTOR` / `DIR_MOTOR` | Eje X del CNC Shield. |
| `PIO0_18` | `ENABLE_SHIELD` | **Compartido entre ambos DRV8825** (el shield puede tener pull-up a 5 V: no usar como `ADC_8` ni alimentar shield con la BRK apagada). Al detener un solo motor, frenar los pulsos STEP sin apagar el shield si el otro motor sigue activo. |
| `PIO0_21` / `PIO0_22` | `HC-SR04 TRIG` / `ECHO` | `ECHO` con divisor resistivo 1k/2.2k (`~3,44 V`); medir ancho por `PINT` en ambos flancos. |
| `PIO0_26`..`PIO0_30` | `LCD_RS`, `LCD_E`, `LCD_D4`..`LCD_D6` | `R/W` cableado a GND; LCD alimentado a 5 V con lógica de 3,3 V. |

#### Enlace a hojas de datos

* [Sensor de ultrasonido HC-SR04](https://www.alldatasheet.com/datasheet-pdf/pdf/1132204/ETC2/HCSR04.html)
* [Módulo Bluetooth HC-05](https://components101.com/sites/default/files/component_datasheet/HC-05%20Datasheet.pdf)
* [Driver para motor PAP DRV8825 (Texas Instruments)](https://www.alldatasheet.com/datasheet-pdf/pdf/432263/TI/DRV8825.html)
* [Módulo CNC Shield para drivers PAP](https://www.handsontec.com/dataspecs/cnc-3axis-shield.pdf)
* [Motor paso a paso bipolar NEMA 17 (17HS2408)](https://www.alldatasheet.com/datasheet-pdf/pdf/1796346/NINGBO/17HS2408.html)
* [Display LCD 1602B (Vishay / estándar alfanumérico)](https://www.vishay.com/docs/37484/lcd016n002bcfhet.pdf)

---

## 4. Problemas encontrados a lo largo del desarrollo del TPO

### Puesta en marcha
* *(Documentar dificultades experimentadas durante la integración de las placas, tensiones de alimentación compartidas de 5V y potencia de motores, ruidos parásitos).*

### Algoritmos
* *(Detalles sobre el filtrado del conversor ADC, rampas de aceleración del CTimer y sincronismo de las FSMs).*

#### Recepción y transmisión de tramas del tablero (UART)
No se modela como FSM: es la capa de comunicación y no forma parte del comportamiento del auto. Las decisiones de diseño son:

* **Formato:** `$<CABECERA>,<campos>*<XX>\n`, donde `XX` es el XOR de todos los caracteres entre `$` y `*`, en dos dígitos hexadecimales en mayúscula (como en NMEA). Es el mismo cálculo que usa el tablero. Se acepta `\r\n` como fin de trama.
* **Enlace:** 9600 baudios, 8N1 (velocidad de datos por defecto del módulo Bluetooth HC-05).
* **Recepción:** la interrupción de la UART solo guarda cada byte en un buffer circular; el armado y la validación de la trama se hacen en el lazo principal.
* **Sincronización:** un `$` en cualquier momento inicia una trama nueva y descarta la que estaba a medio recibir. Los bytes que llegan antes de un `$` se ignoran.
* **Tramas inválidas:** se descartan sin respuesta las tramas con checksum incorrecto o ausente, de más de 32 caracteres, con cabecera desconocida o con campos inválidos (por ejemplo `$CRU,2`). El tablero no reintenta: como su estado se actualiza solo con lo que informa el firmware, una orden perdida se ve en pantalla y se repite a mano.
* **Trama cortada:** si pasan más de 100 ms entre dos bytes de una misma trama, se descarta lo recibido. A 9600 baudios una trama completa tarda unos 10 ms.
* **Órdenes (UI → MCU):** cada trama válida genera el evento correspondiente (`$PWR,1` → `s_ordenEncendido`, `$PWR,0` → `s_ordenApagado`, `$CRU,1` → `s_activarCrucero`, `$CRU,0` → `s_desactivarCrucero`). Son eventos de una sola pasada: la FSM que los lee los descarta tras evaluarlos.
* **Telemetría y confirmaciones (MCU → UI):** los valores continuos (`$VEL,<kmh>`, `$RPM,<rpm>`, `$COMB,<porcentaje>,<estado_fsm>`) se envían en forma periódica cada 200 ms; los cambios de estado (`$PWR,<1/0>`, `$CRU,<1/0>`, `$MAR,<marcha>`, `$ERR,<codigo>,<texto>`) se envían en el momento en que ocurren. El envío usa un buffer y la interrupción de la UART, para no detener el lazo principal.
* **Codificación de `<estado_fsm>` en `$COMB`:** `0` = `SIN_MEDIDA`, `1` = `SOBRELLENADO`, `2` = `CARGADO`, `3` = `RESERVA`, `4` = `VACIO`, `5` = `ERROR_MEDICION`.
* **Puntos de contrato UART ↔ UI a cerrar antes de integrar:**
  1. **Escala del velocímetro:** la UI grafica `0..120 km/h`, pero el cálculo físico del servidor (`km/h = rpm × 0,12` hasta `187 rpm`) alcanza `~22 km/h`; definir si se ajusta el dial de la UI o el factor de rueda virtual, y si `$VEL` en `MARCHA_ATRAS` va en magnitud o con signo.
  2. **Trama `$ERR` y avisos de rechazo/borrado:** alinear el parser de la UI para aceptar código texto (`E01`, `E02`), definir cómo se limpia el error al salir de `FALLA` (`m_borrarError()`) y definir la trama o código para comunicar los 6 motivos de `m_avisarNoListo()`.
  3. **Valores de `$MAR` y resincronización:** formalizar el código enviado en `APAGADA` vs `NEUTRO` y `CUARTA_CRUCERO` vs `4`, y definir envío periódico o trama de sincronización para recuperar `$PWR`, `$CRU` y `$MAR` si el tablero se reconecta con el auto ya en marcha.

#### Medición del nivel con el HC-SR04
No se modela como FSM: es la adquisición del dato que clasifica la FSM MedidorCombustible. Las decisiones de diseño son:

* **Período:** una medición cada 100 ms, con el auto encendido o apagado. La hoja de datos pide al menos 60 ms entre disparos para que no se mezclen ecos.
* **Disparo y eco:** un pulso de 10 µs en TRIG; el ancho del pulso en ECHO se mide con una interrupción externa (PINT) en ambos flancos: en cada flanco la ISR solo guarda el valor de un contador con resolución de microsegundos (el SysTick de 1 ms no alcanza: 1 cm equivale a 58 µs) y, en el flanco de bajada, marca la lectura como lista. El cálculo se hace fuera de la ISR. Distancia en cm = ancho en µs / 58.
* **Sin eco:** si ECHO no sube dentro de los 5 ms posteriores al disparo, o si dura más de 30 ms (el sensor lo extiende a unos 38 ms cuando no recibe eco), la lectura es inválida.
* **Calibración:** dos constantes medidas sobre el recipiente real: `D_LLENO` (distancia a la marca de lleno) y `D_VACIO` (distancia al fondo). El nivel es $	ext{MEDIDA} = (D_{VACIO} - d) / (D_{VACIO} - D_{LLENO}) 	imes 100$; por encima de la marca de lleno da más de 100 (sobrellenado).
* **Fuera de rango:** la lectura es inválida si la distancia es menor que 2 cm (zona ciega del sensor) o mayor que `D_VACIO` + 2 cm. Entre `D_VACIO` y `D_VACIO` + 2 cm se toma como tanque vacío: `MEDIDA` = 0 (ver la limitación a 0 en la tabla de variables de MedidorCombustible).
* **Filtrado:** `MEDIDA` es la mediana de las últimas 5 lecturas válidas (ventana de 500 ms). La mediana descarta un eco falso aislado sin promediarlo con las demás lecturas, cosa que una media móvil no hace. Una lectura inválida no entra a la ventana ni modifica `MEDIDA`. *(A definir en implementación: si tras `SIN_MEDIDA` se calcula mediana parcial desde la 1.ª lectura válida o se esperan las 5 muestras iniciales).*
* **Anomalías:** con el auto en marcha, cada lectura inválida y cada lectura que supera en más de 3 puntos el mínimo registrado cuentan para `s_nivelAnomalo` (5 seguidas, pudiendo combinarse ambos tipos dentro de la racha); una lectura normal reinicia la cuenta. Así, un error aislado lo absorbe la mediana y uno sostenido (5 lecturas sin poder medir) lleva a `ERROR_MEDICION` y al apagado por falla.
* **Simplificación:** el tanque se vacía a mano, por lo que no hay una velocidad de consumo con la cual comparar. No se detecta una caída del nivel más rápida de lo físicamente posible: una caída sostenida se toma como consumo real. Con un actuador de descarga (por ejemplo, un tercer motor PAP sobre una válvula) se podría agregar ese control.

### Falta de información
* Los pines conflictivos del LPC845 ya se encuentran relevados en [Mapa de pines y restricciones de hardware](#mapa-de-pines-y-restricciones-de-hardware); restan fijar las constantes empíricas de calibración (`D_LLENO`, `D_VACIO`, $\alpha$ de EMA, anchos de *deadband* y pendientes de rampas).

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
