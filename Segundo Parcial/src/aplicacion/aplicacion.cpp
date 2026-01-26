/*
 * aplicacion.cpp
 *
 *  Created on: 16 jun. 2025
 *      Author: Gabriel
 */
#include "main.h"

extern DigitalInputs TL;
extern DigitalInputs TV;

extern DigitalOutputs V_AGUA;
extern DigitalOutputs V_A;
extern DigitalOutputs V_B;
extern DigitalOutputs V_DRAIN;
extern DigitalOutputs PUMP_EN;

extern Uart uart0;

extern AnalogInput ADC_cond;
extern AnalogInput ADC_temp;

extern Timer tA;
extern Timer tB;
extern Timer t_Muestreo;
extern Timer t_max_recirc;

extern IntExt EMERG;

#define ESPERA			0  //reset
#define VALIDAR			1
#define AGUA			2
#define VALVULA_A		3
#define VALVULA_B		4
#define RECIRCULACION	5
#define DRENAJE			6
#define EMERGENCIA		7

#define v_agua_off		V_AGUA.clr()
#define v_a_off			V_A.clr()
#define v_b_off			V_B.clr()
#define v_drain_off		V_DRAIN.clr()
#define v_pump_en_off	V_PUMP_EN.clr()

#define v_agua_on		V_AGUA.set()
#define v_a_on			V_A.set()
#define v_b_on			V_B.set()
#define v_drain_on		V_DRAIN.set()
#define v_pump_en_on	V_PUMP_EN.set()

uint8_t datosCOMRx[9];
uint8_t datosCOMTx[11];

uint16_t condicion=0;
uint16_t conductividad=0;
uint16_t promedio=0;
uint16_t dato=0;
uint16_t dato2=0;

uint16_t auxiliar=0; //flag para la trama
uint16_t auxiliar2=0; //flag para la trama2

bool validar=false;

static int (*vector[]) (int)=
{
		MdeE_espera,
		MdeE_validar,
		MdeE_agua,
		MdeE_valvula_a,
		MdeE_valvula_b,
		MdeE_recirculacion,
		MdeE_drenaje,
		MdeE_emergencia
};

#define ESPERA2  	    0  //reset
#define MUESTREO 	    1
#define TRAMA 	  	    2
#define TRAMA2		    3

static int (*vector2[]) (int)=
{
		MdeE2_espera2,
		MdeE2_muestreo,
		MdeE2_trama,
		MdeE2_trama2
};


void MdeETanque (void)
{
	static int estadoT= ESPERA;
	if (estadoT > EMERGENCIA)
	{
		estadoT= ESPERA;
	}
	estadoT= (*(vector[estadoT])) (estadoT);
	return;
}

static int MdeE_espera (int Estado)
{
	v_aguaoff();
	v_a_off();
	v_b_off();
	v_drain_off();
	v_pump_en_off();
	if (uart0.Rxmensaje(datosCOMRx,8)!=nullptr) //recibi mensaje
	{
		Estado= VALIDAR;
	}
	else
	{
		Estado= ESPERA;
	}
	return Estado;
}

static int MdeE_validar (int Estado)  //uso la funcion atoi
{
	auxiliar=1; // flag para hacer validar la trama en la otra MdeE
	if (validar==true)
	{
		auxiliar2=1; //flag para la otra MdeE
		tA= atoi(datosCOMRx[2],null,10);
		tB= atoi(datosCOMRx[3],null,10);
		condicion= atoi(datosCOMRx[4],null,10)+atoi(datosCOMRx[5],null,10);
		Estado= AGUA;
	}
	if (validar==false)
	{
		auxiliar2=2; //flag para la otra MdeE
		Estado= ESPERA;
	}
	return Estado;
}

static int MdeE_agua (int Estado)
{
	if (TL.get()) //leo sensor lleno
	{
		v_agua_off();
		v_a_on();
		tA= tiempoA;
		Estado= VALVULA_A;
	}
	return Estado;
}

static int MdeE_valvula_a (int Estado)
{
	if (!tA) //vencio tA
	{
		v_a_off();
		v_b_on();
		tB= tiempoB;
		Estado= VALVULA_B;
	}
	return Estado;
}

static int MdeE_valvula_b (int Estado)
{
	if (!tB) //vencio tB
	{
		v_boff();
		v_pump_en_on();
		Estado= RECIRCULACION;
	}
	return Estado;
}

static int MdeE_recirculacion (int Estado)
{
	if (condicion==conductividad) //la condicion de conductividad pedida
	{
		v_pump_en_off();
		v_drain_on();
		auxiliar2=3; //flag para la otra MdeE
		Estado= DRENAJE;
	}
	if (!t_max_recirc) //vencio el timer de recirculacion
	{
		v_pump_en_off();
		v_drain_on();
		auxiliar2=4; //flag para la otra MdeE
		Estado= DRENAJE;
	}
	return Estado;
}

static int MdeE_drenaje (int Estado)
{
	if (TV.get()) //leo sensor vacio
	{
		v_drain_off();
		v_agua_off();
		v_a_off();
		v_b_off();
		v_pump_en_off();
		Estado= ESPERA;
	}
	return Estado;
}

static int MdeE_Emergencia (int Estado)
{
	v_a_off();
	v_b_off();
	v_pump_en_off();
	v_agua_off();
	v_drain_on();
	if ( TV.get() ) //leo sensor vacio
	{
		v_drain_off();
		Estado= ESPERA;
	}
	return Estado;
}








void MdeEComunicacion (void)
{
	static int estadoC= ESPERA2;
	if (estadoC > TRAMA2)
	{
		estadoC= ESPERA2;
	}
	estadoC= (*(vector2[estadoC])) (estadoC);
	return;
}

static int MdeE2_espera2 (int Estado2)
{
	if (!t_Muestreo)
	{
		promedio= ADC_cond.Promedio();
		t_Muestreo= 3000;
		Estado2= MUESTREO;
	}
	if (auxiliar!=0)
	{
		Estado2=TRAMA;
	}
	if (auxiliar2!=0)
	{
		Estado2=TRAMA2;
	}
	return Estado2;
}

static int MdeE2_muestreo (int Estado2)
{
	dato= ADC_cond.Get_resultado();
	dato2= ADC_temp.Get_resultado();
	Conductividad(dato);
	Temperatura(dato2);
	if (temperatura>=25)
	{
		Transmit(4);
	}
	Estado2= ESPERA2;
	return Estado2;
}

static int MdeE2_trama (int Estado2)
{
	if ( (datosCOMRx[0]=='#') && (datosCOMRx[8]== '$') )
	{
		if ( (datosCOMRx[1]==OxAA) && (atoi(datosCOMRx[2],null,10)<=255) && (atoi(datosCOMRx[3],null,10)<=255) ) //2 elevado 8 (bits) es 256, verifico que 0xAA, tA, tB son correctos
		{
			if ( ( (atoi(datosCOMRx[4],null,10)+atoi(datosCOMRx[5],null,10) )<=2000) && ( (atoi(datosCOMRx[4],null,10)+atoi(datosCOMRx[5],null,10) )>=0) ) //verifico que la condicion este entre 0 y 2000
			{
				if ( ( ( (datosCOMRx[1] xor datosCOMRx[2]) xor datosCOMRx[3]) xor (datosCOMRx[4] xor datosCOMRx[5]) ) == datosCOMRx[6] ) //control de integridad XOR
				{
					validar=true;
					auxiliar=0; //limpio flag
					Estado2= ESPERA2;
				}
			}
		}
	}
	return Estado2;
}

static int MdeE2_trama2 (int Estado2)
{
	if (auxiliar2==1)
	{
		Transmitir(2);
	}
	if (auxiliar2==2)
	{
		Transmitir(3);
	}
	if (auxiliar2==3)
	{
		Transmitir(0);
	}
	if (auxiliar2==4)
	{
		Transmitir(1);
	}
	auxiliar2=0; //limpio flag
	Estado2= ESPERA2;
	return Estado2;
}

void Transmitir (uint16_t aux)
{
	if (aux==0) //Recirculacion punto b
	{
		strcpy(datosCOMTx,"#OK_COND$");
		uart0.Transmit(datosCOMTx,9);
	}
	if (aux==1) //Recirculacion punto c
	{
		strcpy(datosCOMTx, "#OK_TMAX$");
		uart0.Transmit(datosCOMTx,9);
	}
	if (aux==2) //trama valida
	{
		strcpy(datosCOMTx,"#OK_START$");
		uart0.Transmit(datosCOMTx,9);
	}
	if (aux==3) //trama invalida
	{
		strcpy(datosCOMTx,"#ERROR$");
		uart0.Transmit(datosCOMTx,7);
	}
	if (aux==4) //muestreo cada 3000ms
	{
		strcpy(datosCOMTx,"#25_");
		promedio= ADC_cond.Promedio();
		strcat(datosCOMTx,promedio);
		strcat(datosCOMTx,"$");
		uart0.Transmit(datosCOMTx,6);
	}
}

void Conductividad (int dato)
{
	conductividad= (dato * 2000) / 4095;
}

void Temperatura (int dato2)
{
	temperatura= (dato2 * 10000) / 4095;
}
