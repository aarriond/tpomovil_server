#include "Timer.h"

Timer::Timer()
    : PerifericoTemporizado(0),
      m_TmrRun(0),
      m_TmrEvent(false),
      m_TmrHandler(0),
      m_TmrStandBy(false),
      m_TmrBase(SEG) {
}

Timer::Timer(const bases_t base)
    : PerifericoTemporizado(0),
      m_TmrRun(0),
      m_TmrEvent(false),
      m_TmrHandler(0),
      m_TmrStandBy(false),
      m_TmrBase(static_cast<uint8_t>(base)) {
}

Timer::Timer(const Timer_Handler handler, const bases_t base)
    : PerifericoTemporizado(0),
      m_TmrRun(0),
      m_TmrEvent(false),
      m_TmrHandler(handler),
      m_TmrStandBy(false),
      m_TmrBase(static_cast<uint8_t>(base)) {
}

void Timer::TimerStart(uint32_t time, const Timer_Handler handler, const bases_t base) {
    m_TmrHandler = handler;
    m_TmrBase    = static_cast<uint8_t>(base);
    m_TmrStandBy = false;
    m_TmrEvent   = false;
    SetTimer(time);
}

void Timer::TimerStart(uint32_t time) {
    m_TmrStandBy = false;
    m_TmrEvent   = false;
    SetTimer(time);
}

void Timer::SetTimer(uint32_t time) {
    uint32_t factor = 1;
    if (m_TmrBase == DEC) {
        factor = DECIMAS;
    } else if (m_TmrBase == SEG) {
        factor = DECIMAS * SEGUNDOS;
    } else if (m_TmrBase == MIN) {
        factor = DECIMAS * SEGUNDOS * MINUTOS;
    }
    m_TmrRun = time * factor;
}

void Timer::GetTimer(uint32_t& time) const {
    time = m_TmrRun;
}

void Timer::StandByTimer(const standby_t accion) {
    m_TmrStandBy = (accion == PAUSE);
}

void Timer::TimerStop(void) {
    m_TmrRun     = 0;
    m_TmrEvent   = false;
    m_TmrStandBy = false;
}

void Timer::TmrEvent(void) {
    m_TmrEvent = true;
    if (m_TmrHandler != 0) {
        m_TmrHandler();
    }
}

void Timer::handlerDelPeriferico(void) {
    if (m_TmrStandBy) {
        return;
    }
    if (m_TmrRun > 0) {
        --m_TmrRun;
        if (m_TmrRun == 0) {
            TmrEvent();
        }
    }
}

Timer& Timer::operator=(uint32_t t) {
    TimerStart(t);
    return *this;
}

bool Timer::operator!(void) {
    return (m_TmrRun == 0);
}

bool Timer::operator==(uint32_t t) {
    return (m_TmrRun == t);
}

bool operator==(uint32_t t, Timer& T) {
    return (t == T.m_TmrRun);
}

Timer::operator bool(void) const {
    return (m_TmrRun > 0);
}