# Tests de TPOmovil en la PC

Compilan **el firmware sin modificaciones** junto con un simulador del LPC845 y de la placa, y
verifican el comportamiento contra la especificación
(`documentacion/templateTPO_grupo1_R2001_2026.md`). No hace falta conectar nada.

```
./run_tests.sh            # compila y corre todos
./run_tests.sh hcsr04     # solo los tests cuyo nombre contiene "hcsr04"
```

Requiere el g++ de MSYS2 (`C:\msys64\ucrt64\bin`). Cada test corre en su propio proceso. El log
de cada uno queda en `out/<test>.log` y el resumen en `out/resumen.txt`.

## Cómo funciona

- `sim/sim_prelude.h` se incluye antes que todo (`-include`). Reemplaza `tipos.h` por
  `<stdint.h>`, incluye el `LPC845.h` original y redefine `GPIO`, `PINT`, `SysTick`, `NVIC`,
  `CTIMER0`, `ADC0`, `USARTn`, `SYSCON` e `IOCON` para que apunten a periféricos simulados.
- `sim/sim_regs.h`: los registros con efectos (SET/CLR/NOT, IST, COUNTFLAG, ISER, TXDAT...) son
  objetos que llaman a `sim/sim.cpp` en cada acceso.
- `sim/sim.cpp` modela el UM11029 y los dispositivos de la placa:
  - **Tiempo** en ciclos de 30 MHz. Avanza con `sim::AvanzarUs/Ms`, y 2 ciclos por cada acceso a
    un registro (así terminan las esperas activas y pasa tiempo dentro de una ISR).
  - **Interrupciones**: todas con la misma prioridad, de a una, por número de IRQ; el SysTick
    primero. Nunca se interrumpen entre sí ni interrumpen al código del test en medio de una
    sentencia: se atienden solo al avanzar el tiempo.
  - **HC-SR04** (TRIG P0.21, ECHO P0.22): ante un pulso de TRIG ≥ 10 µs sube ECHO 450 µs
    después de la bajada, durante `mm × 5,8 µs`. Modos: distancia, sin eco (38 ms), muerto.
  - **LCD HD44780** en 4 bits: decodifica el bus al bajar EN; `sim::Lcd(linea)` da el texto.
  - **Botones** con pull-up: `sim::Apretar/Soltar` con rebotes opcionales.
  - **ADC**: `sim::SetAnalogico(canal, cuenta)`; ~10 µs por conversión.
  - **UART**: `sim::UartRx` inyecta bytes a la velocidad configurada; `sim::UartTx` da lo enviado.
  - **CTIMER0**: período de `MR0 + 1` cuentas con reset en el match.
- `framework/placa.h`: pines del esquemático y ayudas (`placa::Correr(ms)` ejecuta
  `MaquinaDeEstados()` cada 100 µs; `placa::EnviarDesdeQt("ON")` arma la trama `$..*XX`).

## Log de pines

Cada cambio de nivel queda con su tiempo, por ejemplo:

```
[     100.010 ms] P0.21 TRIG        0 -> 1  (salida)
[     101.460 ms] P0.22 ECHO        0 -> 1  (externo)
[     144.011 ms] LCD[1] = "COMB: MIDIENDO  "
```

Los pines de alta frecuencia (bus del LCD, STEP de los motores) están silenciados por defecto
(`sim::SilenciarPin`); igual se cuentan sus flancos (`sim::Flancos`).

## Qué no detecta

Problemas eléctricos (polaridad, pull-ups, divisores, transistores), tiempos reales de CPU,
prioridades distintas en el NVIC ni anidamiento de interrupciones. El modelo de cada periférico
sale de la lectura del UM11029: si está mal interpretado, el test pasa y la placa falla igual.

## Escribir un test

```cpp
#include "test.h"
#include "placa.h"
#include "main.h"

TEST(hcsr04_mide_100mm)
{
	SPEC("Medición del nivel con el HC-SR04");
	sim::Hcsr04Distancia(100);
	placa::Correr(700);
	CHECK_EQ(MEDIDA, 66);
}
```

`placa::Arrancar()` (que llama a `inicializacion()`) ya se ejecutó antes de cada test. Los
objetos globales del firmware se construyen al iniciar el proceso, como en la placa.
