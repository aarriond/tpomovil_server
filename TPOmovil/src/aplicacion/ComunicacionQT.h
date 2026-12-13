/*
 * ComunicacionQT.h
 *
 *  Created on: 11 dic 2026
 *      Author: sofia
 */

#ifndef APLICACION_COMUNICACIONQT_H_
#define APLICACION_COMUNICACIONQT_H_

char HexDigito(uint8_t val);
uint8_t IntATexto(uint16_t num, char* buf);
void EnviarTrama(const char* payload);
void EnviarVelocidad(uint16_t kmh);
void EnviarRpm(uint16_t rpm);

void EnviarCombustible(uint8_t porc, uint8_t estado);

void EnviarMarcha(char marcha); // 'R', 'N', '1', '2', '3', '4'

void LeerQt(bool& flagEncendido, bool& flagApagado, bool& flagActCrucero, bool& flagDesactCrucero) ;
void EnviarFalla(uint8_t codigo, const char* desc);




#endif /* APLICACION_COMUNICACIONQT_H_ */
