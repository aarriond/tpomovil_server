#ifndef PERIFERICO_TEMPORIZADO_H
#define PERIFERICO_TEMPORIZADO_H

#include <vector>

class PerifericoTemporizado {
private:
    void (*m_HandlerDelPeriferico)(void);

public:
    explicit PerifericoTemporizado(void (*Callback)(void) = 0);

    virtual void handlerDelPeriferico(void) {
        if (m_HandlerDelPeriferico != 0) {
            m_HandlerDelPeriferico();
        }
    }

    virtual ~PerifericoTemporizado() = default;
};

extern std::vector<PerifericoTemporizado*> g_ListaDePerifericos;

#endif /* PERIFERICO_TEMPORIZADO_H */