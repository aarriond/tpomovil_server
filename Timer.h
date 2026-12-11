#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>
#include "PerifericoTemporizado.h"

typedef void (*Timer_Handler)(void);

class Timer : public PerifericoTemporizado {
protected:
    volatile uint32_t m_TmrRun;
    volatile bool     m_TmrEvent;
    Timer_Handler     m_TmrHandler;
    volatile bool     m_TmrStandBy;
    volatile uint8_t  m_TmrBase;

public:
    enum bases_t {
        DEC,
        SEG,
        MIN
    };

    enum ticks_t {
        DECIMAS  = 100,
        SEGUNDOS = 10,
        MINUTOS  = 60
    };

    enum erroresTimers_t {
        errorTimer,
        OKtimers
    };

    enum standby_t {
        RUN   = 0,
        PAUSE = 1
    };

    Timer();
    explicit Timer(const bases_t base);
    Timer(const Timer_Handler handler, const bases_t base);

    void TimerStart(uint32_t time, const Timer_Handler handler, const bases_t base);
    void TimerStart(uint32_t time);
    void SetTimer(uint32_t time);
    void GetTimer(uint32_t& time) const;
    void StandByTimer(const standby_t accion);
    void TimerStop(void);
    void TmrEvent(void);
    void handlerDelPeriferico(void) override;

    Timer& operator=(uint32_t t);
    bool operator!(void);
    bool operator==(uint32_t t);
    friend bool operator==(uint32_t t, Timer& T);
    explicit operator bool(void) const;

    virtual ~Timer() = default;
};

#endif /* TIMER_H */