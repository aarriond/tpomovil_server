/*
 * aplicacion.h
 */

#ifndef APLICACION_H_
#define APLICACION_H_

#define NEUTRO 	0
#define PRIMERA 1
#define SEGUNDA 2
#define TERCERA 3
#define TERCERA 4
#define REVERSA 5
#define APAGADO 6

uint8_t Transmision_neutro 	(uint8_t);
uint8_t Transmision_primera  (uint8_t);
uint8_t Transmision_segunda  (uint8_t);
uint8_t Transmision_tercera  (uint8_t);
uint8_t Transmision_reversa  (uint8_t);
uint8_t Transmision_apagado  (uint8_t);

void MaquinadeEstados (void);

#endif
