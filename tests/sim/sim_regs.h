/*
 * sim_regs.h
 *
 * Periféricos simulados del LPC845. Los registros con efectos al leerlos o escribirlos son
 * objetos "Reg": cada acceso llama al simulador (sim.cpp), que modela el comportamiento del
 * UM11029 (SET/CLR de GPIO, IST que se limpia escribiendo 1, COUNTFLAG que se borra al leer,
 * ISER que solo setea, etc.). El resto son variables comunes en RAM.
 *
 * Solo se modela lo que usa el firmware. Si el firmware empieza a usar otro registro o
 * periférico, agregarlo acá y en sim.cpp.
 */

#ifndef SIM_REGS_H_
#define SIM_REGS_H_

// Identificador de cada registro con efectos (lo usa sim.cpp)
enum SimRegId
{
	R_GPIO_B,      // índice: port * 32 + bit
	R_GPIO_W,      // índice: port * 32 + bit
	R_GPIO_DIR,    // índice: port
	R_GPIO_PIN,    // índice: port
	R_GPIO_SET,    // índice: port
	R_GPIO_CLR,    // índice: port
	R_GPIO_NOT,    // índice: port
	R_GPIO_DIRSET, // índice: port
	R_GPIO_DIRCLR, // índice: port
	R_GPIO_DIRNOT, // índice: port
	R_PINT_ISEL,
	R_PINT_IENR,
	R_PINT_SIENR,
	R_PINT_CIENR,
	R_PINT_IENF,
	R_PINT_SIENF,
	R_PINT_CIENF,
	R_PINT_RISE,
	R_PINT_FALL,
	R_PINT_IST,
	R_ST_CTRL,
	R_ST_RELOAD,
	R_ST_CURR,
	R_ST_CALIB,
	R_NVIC_ISER,
	R_NVIC_ICER,
	R_NVIC_ISPR,
	R_CT_IR,
	R_CT_TCR,
	R_CT_TC,
	R_CT_PR,
	R_CT_MCR,
	R_CT_MR, // índice: 0..3
	R_ADC_CTRL,
	R_ADC_SEQ_CTRL, // índice: 0..1
	R_ADC_SEQ_GDAT, // índice: 0..1
	R_ADC_DAT,      // índice: canal
	R_ADC_INTEN,
	R_U_CFG, // índice: número de USART
	R_U_STAT,
	R_U_INTENSET,
	R_U_INTENCLR,
	R_U_RXDAT,
	R_U_TXDAT,
	R_U_BRG,
	R_U_OSR,
};

// El índice de un registro dentro de su arreglo (port, canal, número de USART) lo calcula
// sim.cpp a partir de la dirección del objeto: así los periféricos simulados no necesitan
// constructor y ya están en cero antes de que corran los constructores globales del firmware.
uint32_t SimRead(SimRegId reg, const void *self);
void SimWrite(SimRegId reg, const void *self, uint32_t valor);

template <SimRegId R>
struct Reg
{
	char reservado;

	operator uint32_t() const
	{
		return SimRead(R, this);
	}
	Reg &operator=(uint32_t v)
	{
		SimWrite(R, this, v);
		return *this;
	}
	Reg &operator=(const Reg &o)
	{
		return *this = (uint32_t)o;
	}
	Reg &operator|=(uint32_t v)
	{
		return *this = (SimRead(R, this) | v);
	}
	Reg &operator&=(uint32_t v)
	{
		return *this = (SimRead(R, this) & v);
	}
	Reg &operator^=(uint32_t v)
	{
		return *this = (SimRead(R, this) ^ v);
	}
	Reg &operator+=(uint32_t v)
	{
		return *this = (SimRead(R, this) + v);
	}
	Reg &operator-=(uint32_t v)
	{
		return *this = (SimRead(R, this) - v);
	}
};

// ---------------- GPIO ----------------
struct SimGpioBank
{
	Reg<R_GPIO_B> B[2][32];
	Reg<R_GPIO_W> W[2][32];
	Reg<R_GPIO_DIR> DIR[2];
	Reg<R_GPIO_PIN> PIN[2];
	Reg<R_GPIO_SET> SET[2];
	Reg<R_GPIO_CLR> CLR[2];
	Reg<R_GPIO_NOT> NOT[2];
	Reg<R_GPIO_DIRSET> DIRSET[2];
	Reg<R_GPIO_DIRCLR> DIRCLR[2];
	Reg<R_GPIO_DIRNOT> DIRNOT[2];
	volatile uint32_t MASK[2];
	volatile uint32_t MPIN[2];
};

// ---------------- PINT ----------------
struct SimPint
{
	Reg<R_PINT_ISEL> ISEL;
	Reg<R_PINT_IENR> IENR;
	Reg<R_PINT_SIENR> SIENR;
	Reg<R_PINT_CIENR> CIENR;
	Reg<R_PINT_IENF> IENF;
	Reg<R_PINT_SIENF> SIENF;
	Reg<R_PINT_CIENF> CIENF;
	Reg<R_PINT_RISE> RISE;
	Reg<R_PINT_FALL> FALL;
	Reg<R_PINT_IST> IST;
	volatile uint32_t PMCTRL, PMSRC, PMCFG;
};

// ---------------- SysTick ----------------
struct SimSysTick
{
	Reg<R_ST_CTRL> CTRL;
	Reg<R_ST_RELOAD> RELOAD;
	Reg<R_ST_CURR> CURR;
	Reg<R_ST_CALIB> CALIB;
};

// ---------------- NVIC ----------------
struct SimNvic
{
	Reg<R_NVIC_ISER> ISER[1];
	Reg<R_NVIC_ICER> ICER[1];
	Reg<R_NVIC_ISPR> ISPR[1];
	volatile uint32_t IP[8];
};

// ---------------- CTIMER0 ----------------
struct SimCtimer
{
	Reg<R_CT_IR> IR;
	Reg<R_CT_TCR> TCR;
	Reg<R_CT_TC> TC;
	Reg<R_CT_PR> PR;
	volatile uint32_t PC;
	Reg<R_CT_MCR> MCR;
	Reg<R_CT_MR> MR[4];
	volatile uint32_t CCR;
	volatile uint32_t CR[4];
	volatile uint32_t EMR;
	volatile uint32_t CTCR;
	volatile uint32_t PWMC;
};

// ---------------- ADC0 ----------------
struct SimAdc
{
	Reg<R_ADC_CTRL> CTRL;
	Reg<R_ADC_SEQ_CTRL> SEQ_CTRL[2];
	Reg<R_ADC_SEQ_GDAT> SEQ_GDAT[2];
	Reg<R_ADC_DAT> DAT[12];
	volatile uint32_t THR0_LOW, THR1_LOW, THR0_HIGH, THR1_HIGH, CHAN_THRSEL;
	Reg<R_ADC_INTEN> INTEN;
	volatile uint32_t FLAGS, TRM;
};

// ---------------- USART ----------------
struct SimUsart
{
	Reg<R_U_CFG> CFG;
	volatile uint32_t CTL;
	Reg<R_U_STAT> STAT;
	Reg<R_U_INTENSET> INTENSET;
	Reg<R_U_INTENCLR> INTENCLR;
	Reg<R_U_RXDAT> RXDAT;
	volatile uint32_t RXDATSTAT;
	Reg<R_U_TXDAT> TXDAT;
	Reg<R_U_BRG> BRG;
	volatile uint32_t INTSTAT;
	Reg<R_U_OSR> OSR;
	volatile uint32_t ADDR;
};

extern SimGpioBank sim_GPIO;
extern SimPint sim_PINT;
extern SimSysTick sim_SysTick;
extern SimNvic sim_NVIC;
extern SimCtimer sim_CTIMER0;
extern SimAdc sim_ADC0;
extern SimUsart sim_USART[5];
extern SYSCON_Type sim_SYSCON;
extern IOCON_Type sim_IOCON;

#undef GPIO
#define GPIO (&sim_GPIO)
#undef PINT
#define PINT (&sim_PINT)
#undef SysTick
#define SysTick (&sim_SysTick)
#undef NVIC
#define NVIC (&sim_NVIC)
#undef CTIMER0
#define CTIMER0 (&sim_CTIMER0)
#undef ADC0
#define ADC0 (&sim_ADC0)
#undef USART0
#define USART0 (&sim_USART[0])
#undef USART1
#define USART1 (&sim_USART[1])
#undef USART2
#define USART2 (&sim_USART[2])
#undef USART3
#define USART3 (&sim_USART[3])
#undef USART4
#define USART4 (&sim_USART[4])
#undef USART_BASE_PTRS
#define USART_BASE_PTRS {USART0, USART1, USART2, USART3, USART4}
#define USART_Type SimUsart
#undef SYSCON
#define SYSCON (&sim_SYSCON)
#undef IOCON
#define IOCON (&sim_IOCON)
// SWM0 queda con su dirección real: sim.cpp reserva memoria en 0x40000000 (ver ReservaMemoriaFija)
#undef SYSTICK // SysTick con campos de bits: el firmware no lo usa
#undef SCB

#endif /* SIM_REGS_H_ */
