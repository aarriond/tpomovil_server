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
int main(void) {
    inicializacion();
    motorX.init(true);

    CTimer0_Init(F_CPU_MHZ);
    CTimer0_Config(periodoMarcha[marchaActual], HandlerPasoMotor);
    CTimer0_Start();                            // arranca en 1

    bool ultimo = true;

    while (1) {
        bool actual = btnUsr.GetPin();

        if (ultimo && !actual) {
            marchaActual++;
            if (marchaActual >= CANT_MARCHAS) {
                marchaActual = 0;
            }
            CTimer0_SetPeriodo(periodoMarcha[marchaActual]);

            for (volatile int d = 0; d < 400000; d++);
        }
        ultimo = actual;
    }
}
