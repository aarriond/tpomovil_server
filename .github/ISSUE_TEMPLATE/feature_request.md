name: Feature request
about: Pedidos e ideas nuevas
title: "[REQUEST] "
labels: enhancement
assignees: ''

---

# ¿Tu solicitud de función está relacionada con un problema? Por favor, descríbelo.
*Una descripción clara y concisa de cuál es el problema. Ejemplo: Siempre me frustra cuando [...]*

# Describe la solución que te gustaría
*Una descripción clara y concisa de lo que quieres que ocurra.*

# Describe las alternativas que has considerado
*Una descripción clara y concisa de cualquier solución o funcionalidad alternativa que hayas considerado.*

# Requisitos de C++ y Arquitectura
*Describir qué conceptos del lenguaje o restricciones de diseño se deben aplicar aquí (ej: evitar el uso de variables globales, aplicar RAII, usar `enum class`, no utilizar memoria dinámica `new`/`malloc`, estructuras de datos estáticas, etc.).*

# Periféricos y Hardware Involucrados
*Especificar qué componentes del hardware o bloques internos del microcontrolador se ven afectados:*
* **Periféricos LPC845:** *(ej: SCTimer, SysTick, ADC, UART, GPIO)*
* **Componentes externos:** *(ej: HC-SR04, DRV8825, LED RGB multiplexado, LCD 1602B)*
* **Pines / Registros clave:** *(ej: PIO0_24 para TX, registros de comparación, etc.)*

# Criterios de Aceptación (Definition of Done)
*Lista de verificación obligatoria para dar el issue por cerrado y aprobado:*
- [ ] El código compila de forma limpia en el entorno sin warnings (`-Wall -Wextra`).
- [ ] La lógica pura fue testeada mediante simulación o pruebas unitarias en PC.
- [ ] [Hardware] Se verifican las señales correctas utilizando instrumental de laboratorio (osciloscopio / analizador lógico) o el prototipo físico.
- [ ] El comportamiento responde de forma correcta a las condiciones límite (edge cases).

# Contexto adicional
*Añade cualquier otro contexto, diagramas de la máquina de estados, esquemáticos del CAD o capturas de pantalla sobre la solicitud de función aquí.*
