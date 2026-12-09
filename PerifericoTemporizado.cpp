#include "PerifericoTemporizado.h"

std::vector<PerifericoTemporizado*> g_ListaDePerifericos;

PerifericoTemporizado::PerifericoTemporizado(void (*Callback)(void))
    : m_HandlerDelPeriferico(Callback) {
    g_ListaDePerifericos.push_back(this);
}