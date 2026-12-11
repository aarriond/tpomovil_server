#include "main.h"

volatile uint8_t flagApp = 0;

void isrInterrupcion(void){
	flagApp = 0;
}