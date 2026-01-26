/*
 * aplicacion.cpp
 *
 *  Created on: 7 ago. 2025
 *      Author: Gabriel
 */
#include "main.h"
#include "string.h"

extern volatile uint8_t flag_ms2;
extern volatile uint8_t flag_ms3000;

extern AnalogInput ADC;
extern Gpio CILINDRO1;
extern Gpio CILINDRO2;
extern Gpio CILINDRO3;
extern Gpio CILINDRO4;

extern Gpio ROJO;
extern Gpio VERDE;
extern Gpio AZUL;


#define E1			5
#define E2  		6
#define E3  		7
#define E4  		8

#define RESET		0
#define LED1  	    1
#define LED2	    2
#define LED3  	    3
#define LED4	    4

int estado2;

static int (*vector[]) (int)=
{
		MdeReset,
		MdeLED1,
		MdeLED2,
		MdeLED3,
		MdeLED4
};

void MdeLED (void)
{
	static int estado= RESET;
	if (estado > LED4)
	{
		estado= RESET;
	}
	estado= (*(vector[estado])) (estado);
	return;
}

void CambioE (void)
{
	if (flag_ms3000==1)
	{
		if (estado2==E1)
			estado2=E2;

		if (estado2==E2)
			estado2=E3;

		if (estado2==E3)
			estado2=E4;

		if (estado2==E4)
			estado2=E1;
	}
	flag_ms3000=0;
	return;
}

int MdeReset (int estado)
{
	ROJO.SetTogglePin();
	VERDE.SetTogglePin();
	AZUL.SetTogglePin();

	CILINDRO1.SetTogglePin();
	CILINDRO2.SetTogglePin();
	CILINDRO3.SetTogglePin();
	CILINDRO4.SetTogglePin();

	estado= RESET;
	estado2= E1;
	return estado;
}

int MdeLED1 (int estado)
{
	if (estado2==E1)
	{
		ROJO.ClrPin();
		VERDE.ClrPin();
		AZUL.ClrPin();
		CILINDRO4.SetPin();

		ROJO.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E2)
	{
		VERDE.ClrPin();
		CILINDRO4.SetPin();

		AZUL.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E3)
	{
		ROJO.ClrPin();
		CILINDRO4.SetPin();

		VERDE.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E4)
	{
		AZUL.ClrPin();
		CILINDRO4.SetPin();

		ROJO.SetPin();
		VERDE.SetPin();
		AZUL.SetPin();
		CILINDRO1.ClrPin();
	}
	if (flag_ms2==1)
		estado= LED2;
	flag_ms2=0;
	CambioE();
	return estado;
}

int MdeLED2 (int estado)
{
	if (estado2==E1)
	{
		ROJO.ClrPin();
		CILINDRO1.SetPin();

		VERDE.SetPin();
		CILINDRO2.ClrPin();
	}

	if (estado2==E2)
	{
		AZUL.ClrPin();
		CILINDRO4.SetPin();

		ROJO.SetPin();
		VERDE.SetPin();
		AZUL.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E3)
	{
		VERDE.ClrPin();
		CILINDRO4.SetPin();

		AZUL.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E4)
	{
		AZUL.ClrPin();
		VERDE.ClrPin();
		ROJO.ClrPin();
		CILINDRO4.SetPin();

		ROJO.SetPin();
		CILINDRO1.ClrPin();
	}
	if(flag_ms2==1)
		estado= LED3;
	flag_ms2=0;
	CambioE();
	return estado;
}

int MdeLED3 (int estado)
{
	if (estado2==E1)
	{
		VERDE.ClrPin();
		CILINDRO2.SetPin();

		AZUL.SetPin();
		CILINDRO3.ClrPin();
	}

	if (estado2==E2)
	{
		VERDE.ClrPin();
		AZUL.ClrPin();
		ROJO.ClrPin();
		CILINDRO4.SetPin();

		ROJO.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E3)
	{
		AZUL.ClrPin();
		CILINDRO4.SetPin();

		VERDE.SetPin();
		ROJO.SetPin();
		AZUL.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E4)
	{
		ROJO.ClrPin();
		CILINDRO4.SetPin();

		VERDE.SetPin();
		CILINDRO1.ClrPin();
	}
	if(flag_ms2==1)
		estado= LED4;
	flag_ms2=0;
	CambioE();
	return estado;
}

int MdeLED4 (int estado)
{
	if (estado2==E1)
	{
		AZUL.ClrPin();
		CILINDRO3.SetPin();

		ROJO.SetPin();
		AZUL.SetPin();
		VERDE.SetPin();
		CILINDRO4.ClrPin();
	}

	if (estado2==E2)
	{
		ROJO.ClrPin();
		CILINDRO4.SetPin();

		VERDE.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E3)
	{
		ROJO.ClrPin();
		VERDE.ClrPin();
		AZUL.ClrPin();
		CILINDRO4.SetPin();

		ROJO.SetPin();
		CILINDRO1.ClrPin();
	}

	if (estado2==E4)
	{
		VERDE.ClrPin();
		CILINDRO4.SetPin();

		AZUL.SetPin();
		CILINDRO1.ClrPin();
	}
	if(flag_ms2==1)
		estado= LED1;
	flag_ms2=0;
	CambioE();
	return estado;
}
