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
| Mansilla, Federico Gabriel | 210239-0 | | |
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
* **Transmisión:** Representada por un segundo PAP independiente gobernado por una **selectora secuencial de marchas (R — N — 1 — 2 — 3 — 4)** y por el balance dinámico entre acelerador y **pedal de freno**, emulando las relaciones de desmultiplicación reales.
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
* **Transmisión:** Controla un segundo motor PAP independiente acoplado mediante la selectora secuencial de marchas (R — N — 1 — 2 — 3 — 4), modulando su velocidad de acuerdo con las relaciones de desmultiplicación y el balance entre acelerador y freno.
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

#### 2. FSM Tanque de Combustible y Bomba
Control de estados `BOMBA_APAGADA`, `MIDIENDO`, `RESERVA`, `CARGADO` y `ERROR_MEDICION`.

![FSM Tanque de Combustible](images/03_fsm_tanque_combustible.png)

#### 3. FSM Secuencia de Combustión de Cilindros (Ciclo Otto de 4 tiempos)
Control de estados `APAGADO`, `ADMISION`, `COMPRESION`, `EXPLOSION`, `ESCAPE` y `ERROR_COMBUSTION`.

![FSM Secuencia de Combustión](images/04_fsm_secuencia_combustion.png)

#### 4. FSM Transmisión (Caja de Cambios - Arquitectura básica)
Control de estados `APAGADA`, `PRIMERA_VELOCIDAD`, `SEGUNDA_VELOCIDAD`, `TERCERA_VELOCIDAD` y `MARCHA_ATRAS`.

![FSM Transmisión - Caja de Cambios](images/05_fsm_transmision_caja.png)

#### 5. FSM Transmisión y Acople de Velocidades
Control integral de relaciones y marcha crucero con estados `NEUTRO`, `PRIMERA`, `SEGUNDA`, `TERCERA`, `REVERSA` y `APAGADO`.

![FSM Transmisión y Acople](images/06_fsm_transmision_velocidades.png)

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
* Mientras el auto esté encendido, un aumento de nivel indica una falla en la medición, ya que se asume que el tanque está sellado. Emitir alerta y apagar el auto al estar detenido. Se aplican criteros para evitar que el incremento de nivel sea causado por ruido.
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

* **Multiplexado:** Los LEDs cátodo común son alimentados desde los 5V (mediante un par transistorizado PNP + NPN) con una base de tiempo fija de **5 ms** controlada mediante el systick para la conmutación entre dígitos, logrando persistencia retiniana sin parpadeo perceptible.
* **Control de color y velocidad:** Los cátodos se gobiernan a través de transistores NPN vinculados a un temporizador dinámico que oscila entre **3 s** (régimen de ralentí) y **0,2 s** (velocidad máxima). Este temporizador se modula en sincronismo con el potenciómetro y el giro del motor PAP. También es manejado mediante el systick.
* La cuenta entregada por el ADC se procesa para mantener la correspondencia exacta entre conmutación lumínica y régimen de giro:


    ### Esquema conceptual para Cátodo Común                                                                                                                                 
                                                                                                                                                                             
    ```text                                                                                                                                                                  
                   [ CONTROL DE COLOR (R, G, B) ]                                                                                                           
                                       +5V                                                                                                                                   
                                        |                                                                                                                                    
                     +------------------+------------------+                                                                                                                 
                     |                                     |                                                                                                                 
               [R_pullup (10k)]                     (3) Emisor                                                                                                               
                     |                                     |                                                                                                                 
                     +--------------------------------- (2) Base  [BC557 (PNP)]                                                                                              
                     |                                     |                                                                                                                 
              [R_base_PNP (1k)]                     (1) Colector                                                                                                             
                     |                                     |                                                                                                                 
               (3) Colector                          [R_LED: 220 / 120]                                                                                                      
                     |                                     |                                                                                                                 
               [2N5551 (NPN)]                              +-----> Bus de Ánodo de Color                                                                                     
                     |                                             (R, G o B a los 4 LEDs)                                                                                   
         (2) Base ---+                                                                                                                                                       
              |                                                                                                                                                              
        [R_base (2.2k)]                                                                                                                                                      
              |                                                                                                                                                              
        GPIO Color LPC845 (3.3V)                                                                                                                                             
              |                                                                                                                                                              
         (1) Emisor                                                                                                                                                          
              |                                                                                                                                                              
             GND                                                                                                                                                             
                                                                                                                                                                             
    --------------------------------------------------------------------------------------                                                                                   
                                                                                                                                                                             
               [ SELECCIÓN DE CILINDRO (1 por cada LED) ]                                                                                                    
                                                                                                                                                                             
               Pin 4 (Cátodo Común) del LED del Cilindro (D1 .. D4)                                                                                                          
                                        |                                                                                                                                    
                                   (3) Colector                                                                                                                              
                                        |                                                                                                                                    
                                   [2N5551 (NPN)]                                                                                                                            
                                        |                                                                                                                                    
                            (2) Base ---+                                                                                                                                    
                                 |                                                                                                                                           
                           [R_base (2.2k)]                                                                                                                                   
                                 |                                                                                                                                           
                           GPIO Cilindro LPC845 (3.3V)                                                                                                                       
                                 |                                                                                                                                           
                            (1) Emisor                                                                                                                                       
                                 |                                                                                                                                           
                                GND                                                                                                                                          
    ```                                                                                                                                                                      
                                                                                                                                                                             
    ### Selección de Color / Ánodos R, G, B                                                                                                              
                                                                                                                                                                             
    | Componente | Pin | Conectado a | Observaciones |                                                                                                                       
    | :--- | :--- | :--- | :--- |                                                                                                                                            
    | R base NPN | - | GPIO LPC845 a Base NPN | R de 2,2 kΩ para limitar corriente y proteger el pin del micro. |                                                            
    | Driver NPN (2N5551) | Pin 1 (Emisor) | GND | Referencia de masa. |                                                                                                     
    | Driver NPN (2N5551) | Pin 2 (Base) | Resistencia de 2,2 kΩ | Disparo por nivel alto (3,3V). |                                                                          
    | Driver NPN (2N5551) | Pin 3 (Colector) | Resistencia de 1 kΩ | Conmuta a masa para polarizar la base del PNP. |                                                        
    | R base PNP | - | Colector NPN a Base PNP | R de 1 kΩ: protección crítica, limita corriente y evita cortocircuito. |                                                    
    | R pull-up PNP | - | Base PNP a +5V | R de 10 kΩ: mantiene el corte total del PNP en reposo. |                                                                          
    | Potencia PNP (BC557) | Pin 3 (Emisor) | +5V | Línea de alimentación de potencia a 5V. |                                                                                
    | Potencia PNP (BC557) | Pin 2 (Base) | Unión de R 1 kΩ y R 10 kΩ | Disparo del transistor al saturar el NPN. |                                                          
    | Potencia PNP (BC557) | Pin 1 (Colector) | Resistencias de color | Entrega los +5V al color seleccionado. |                                                             
    | R LED Rojo | - | Colector PNP a Ánodos Rojos | R de 220 Ω (fija corriente a ~12 mA con VF = 2,0V). |                                                                   
    | R LED Verde/Azul | - | Colector PNP a Ánodos V/A | R de 120 Ω (fija corriente a ~12 mA con VF = 3,2V). |                                                               
                                                                                                                                                                             
    ### Selección de Cilindro / Cátodos Comunes                                                                                                             
                                                                                                                                                                             
    | Cilindro / Transistor | Pin | Conectado a | Observaciones |                                                                                                            
    | :--- | :--- | :--- | :--- |                                                                                                                                            
    | Q1 (Cilindro 1) | Pin 1 (Emisor) | GND | Masa del circuito. |                                                                                                          
    | Q1 (Cilindro 1) | Pin 2 (Base) | GPIO Cilindro 1 vía R 2,2 kΩ | Resistencia de 2,2 kΩ en serie con el micro. |                                                         
    | Q1 (Cilindro 1) | Pin 3 (Colector) | Pin 4 (Cátodo Común) de D1 | Cierra a masa para encender el Cilindro 1. |                                                         
    | Q2 (Cilindro 2) | Pin 1 (Emisor) | GND | Masa del circuito. |                                                                                                          
    | Q2 (Cilindro 2) | Pin 2 (Base) | GPIO Cilindro 2 vía R 2,2 kΩ | Resistencia de 2,2 kΩ en serie con el micro. |                                                         
    | Q2 (Cilindro 2) | Pin 3 (Colector) | Pin 4 (Cátodo Común) de D2 | Cierra a masa para encender el Cilindro 2. |                                                         
    | Q3 (Cilindro 3) | Pin 1 (Emisor) | GND | Masa del circuito. |                                                                                                          
    | Q3 (Cilindro 3) | Pin 2 (Base) | GPIO Cilindro 3 vía R 2,2 kΩ | Resistencia de 2,2 kΩ en serie con el micro. |                                                         
    | Q3 (Cilindro 3) | Pin 3 (Colector) | Pin 4 (Cátodo Común) de D3 | Cierra a masa para encender el Cilindro 3. |                                                         
    | Q4 (Cilindro 4) | Pin 1 (Emisor) | GND | Masa del circuito. |                                                                                                          
    | Q4 (Cilindro 4) | Pin 2 (Base) | GPIO Cilindro 4 vía R 2,2 kΩ | Resistencia de 2,2 kΩ en serie con el micro. |                                                         
    | Q4 (Cilindro 4) | Pin 3 (Colector) | Pin 4 (Cátodo Común) de D4 | Cierra a masa para encender el Cilindro 4. |  

##### Mapeo ADC vs. Velocidad PAP vs. Tiempo de Conmutación

| Cuenta del potenciómetro (ADC) | Velocidad del PAP | Tiempo de conmutación de colores | Porcentaje del acelerador |
| :---: | :---: | :---: | :---: |
| 0 | 15 rpm | 3,0 segundos | 0% (Ralentí) |
| 2000 | 80 rpm | 1,5 segundos | ~50% |
| 4095 | 150 rpm | 0,2 segundos | 100% (Acelerador a fondo) |

#### Falla de la secuencia:
* Se simula una falla mecánica o electrónica mediante un pulsador conectado a una **interrupción externa (PINT)**. Ante su detección, se aborta la secuencia y se suspende el funcionamiento del circuito.

#### Transmisión:
* Representada por un segundo motor PAP independiente del motor principal.
* Su régimen de giro depende de la marcha engranada y del balance entre acelerador y pedal de freno, respetando las relaciones de desmultiplicación.
* Transiciones de cambio gestionadas por software de forma secuencial y suave para proteger el motor y simular una transmisión automática automotriz.
* Pulsador selector para simular la selectora de marchas (marcha atrás, punto muerto o marcha hacia adelante).
* Control estricto del orden secuencial: **R — N — 1 — 2 — 3 — 4**.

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

Esquema de conexiones y pineado desarrollado en KiCad EDA (versión 9.0.6):

![Circuito Esquemático KiCad](images/08_circuito_kicad.png)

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
