name: Bug report
about: Pedidos para arreglar algo que no funciona
title: "[BUG] "
labels: bug
assignees: ''

---

# Describe el error
Una descripción clara y concisa de en qué consiste el error (ej: el motor salta pasos, el LCD muestra caracteres extraños, fuga de memoria RAM, desbordamiento del timer).

# Para reproducirlo
Pasos secuenciales para reproducir el comportamiento o el fallo lógico:

1. Configura el estado inicial en "..." (ej: FSM en EN_MARCHA)
2. Modifica la entrada analógica o digital a "..." (ej: Acelerador al 100%)
3. Ejecuta la acción o interrupción "..." (ej: Presionar pulsador de falla)
4. Observa el comportamiento anómalo.

# Sintomas en el Hardware e Instrumental
Describe las anomalías observadas físicamente o mediante instrumental de medición:
* Comportamiento del prototipo: (ej: los LEDs titilan fuera de tiempo, el motor se calienta)
* Lecturas del osciloscopio / analizador logico: (ej: la señal de STEP pierde frecuencia, flancos ruidosos)

# Comportamiento esperado
Una descripción clara y concisa de lo que esperabas que sucediera según las especificaciones del TPO (ej: la rampa de velocidad debería amortiguar el cambio en 1.5 segundos).

# Analisis Tecnico y Codigo Involucrado
* Archivos fuentes / Clases afectadas: (ej: EmaFilter.cpp, StepperDriver.hpp)
* Pines, Registros o Perifericos asociados: (ej: Registro de comparación del SCTimer, Pin PIO0_12)
* Sospecha de la causa raiz: (ej: falta de inicialización de una variable privada, desbordamiento de un entero de 16 bits, carrera crítica en la interrupción).

# Criterio de Verificacion de la Solucion
Condiciones indispensables para dar el bug por solucionado y cerrar el issue:
- El parche soluciona el problema de raíz sin romper otras dependencias (regresión).
- Se verifica con instrumental de laboratorio o logs serie que el comportamiento físico es el correcto.
- El código modificado sigue las pautas de C++ moderno adoptadas por el equipo (encapsulamiento, tipos fijos).

# Capturas de pantalla y Archivos
Si es posible, añade capturas de pantalla de la UI en Qt, fotos del circuito, diagramas de flujo o capturas del osciloscopio para ayudar a explicar el problema.

# Contexto adicional
Añade cualquier otro contexto sobre el problema aquí.
