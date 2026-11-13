#include <cr_section_macros.h>
#include "main.h"

// TODO: insert other definitions and declarations here

#define F_CPU_MHZ 12

#define CANT_MARCHAS 5

void HandlerPasoMotor(void) {
	motorX.moverPasos();
	motorY.moverPasos();
}

int marchaActual = 0;
const uint32_t periodoMarcha[CANT_MARCHAS] = {
    3000,   // 1ª  -> 6 ms por paso
    2500,   // 2ª  -> 4 ms por paso
    2000,   // 3ª  -> 2,8 ms por paso
    1500,   // 4ª  -> 2 ms por paso
     1000    // 5ª  -> 1,6 ms por paso
};

extern LedCilindros* g_instanciaCilindros;
Gpio cil1(Gpio::PORT0, 15, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio cil2(Gpio::PORT0, 14, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio cil3(Gpio::PORT0, 13, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio cil4(Gpio::PORT0, 9, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);

// 2. Definir pines de Cátodos (Colores compartidos R, G, B)
Gpio pinR(Gpio::PORT1, 2, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio pinG(Gpio::PORT1, 0, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);
Gpio pinB(Gpio::PORT1, 1, Gpio::PUSHPULL, Gpio::OUTPUT, Gpio::LOW);


int main(void) {
inicializacion();
    Gpio* anodos[4]  = { &cil1, &cil2, &cil3, &cil4 };
    Gpio* catodos[3] = { &pinR, &pinG, &pinB };

    LedCilindros motorCilindros(anodos, catodos);
    g_instanciaCilindros = &motorCilindros;

    // Iniciar prueba con un tiempo de 750ms por paso
    motorCilindros.prueba(750);

    while (1) {
        // El bucle principal puede encargarse del botón o lectura del ADC/potenciómetro
    }
}
