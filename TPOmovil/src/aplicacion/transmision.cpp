/*
 * aplicacion.cpp
 *
 *  Created on: 16 jun. 2025
 *      Author: Gabriel
 */

#include "main.h"

static uint8_t (*Transmision[]) (int) =
{
		Transmision_neutro,
		Transmision_primera,
		Transmision_segunda,
		Transmision_tercera,
		Transmision_cuarta,
		Transmision_reversa,
		Transmision_apagado
};

static uint8_t Transmision_neutro (uint8_t Estado)
{
	RecibirNivelCombustible();
	Desconectar();
	Estado= NEUTRO;
	if (s_crucero)
	{
		MedirVelocidad();
		RecibirNivelCombustible();
		MantenerVelocidad();
	}
	if ( s_CombustibleVacio )
	{
		ApagarMotor();
		Desconectar();
		Estado= APAGADO;
	}
	if ( !s_CombustibleVacio )
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= NEUTRO;
	}
	if ( s_Reversa && s_Menor20 )
	{
		Conectar();
		MedirVelocidad();
		RecibirNivelCombustible();
		Estado= REVERSA;
	}
	if ( s_PrimeraVelocidad && s_Menor20 )
	{
		Conectar();
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= PRIMERA;
	}
	if ( s_SegundaVelocidad && (!s_Menor20) && s_Menor40 )
	{
		Conectar();
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= SEGUNDA;
	}
	if ( s_TerceraVelocidad && (!s_Menor40) )
	{
		Conectar();
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= TERCERA;
	}
	return Estado;
}

static uint8_t Transmision_primera (uint8_t Estado)
{
	if (s_crucero)
	{
		MedirVelocidad();
		RecibirNivelCombustible();
		MantenerVelocidad();
	}
	if ( s_Neutro || (!s_Menor20) )
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Desconectar();
		Estado= NEUTRO;
	}
	if (!s_CombustibleVacio)
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= PRIMERA;
	}
	if (s_CombustibleVacio)
	{
		ApagoMotor();
		Desconectar();
		Estado= APAGADO;
	}
	return Estado;
}

static uint8_t Transmision_segunda (uint8_t Estado)
{
	if (s_crucero)
	{
		MedirVelocidad();
		RecibirNivelCombustible();
		MantenerVelocidad();
	}
	if ( s_Neutro || s_Menor20 || (!s_Menor40) )
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Desconectar();
		Estado= NEUTRO;
	}
	if (!s_CombustibleVacio)
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= SEGUNDA;
	}
	if (s_CombustibleVacio)
	{
		ApagoMotor();
		Desconectar();
		Estado= APAGADO;
	}
	return Estado;
}

static uint8_t Transmision_tercera (uint8_t Estado)
{
	if (s_crucero)
	{
		MedirVelocidad();
		RecibirNivelCombustible();
		MantenerVelocidad();
	}
	if ( s_Neutro || s_Menor40)
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Desconectar();
		Estado= NEUTRO;
	}
	if (!s_CombustibleVacio)
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= TERCERA;
	}
	if (s_CombustibleVacio)
	{
		ApagoMotor();
		Desconectar();
		Estado= APAGADO;
	}
	return Estado;
}

static uint8_t Transmision_reversa (uint8_t Estado)
{
	if (s_Neutro)
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Desconectar();
		Estado= NEUTRO;
	}
	if (!s_CombustibleVacio)
	{
		RecibirNivelCombustible();
		MedirVelocidad();
		Estado= REVERSA;
	}
	if (s_CombustibleVacio)
	{
		ApagoMotor();
		Desconectar();
		Estado= APAGADO;
	}
	return Estado;
}

static uint8_t Transmision_apagado (uint8_t Estado)
{
	Estado= APAGADO;
	return Estado;
}

void MaquinadeEstados (void)
{
	static uint8_t estados_transmision= NEUTRO;

	if (estados_transmision>APAGADO)
		estados_transmision=NEUTRO;

	estados_transmision= ( *(Transmision[estados_transmision]) ) (estados_transmision);

}
