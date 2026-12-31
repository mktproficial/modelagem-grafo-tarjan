#ifndef TARJAN_H
#define TARJAN_H

#include "grafo.h"

typedef void (*SCC_Callback)(const int* vertices, int tamanho, void* user_data);

void tarjan_scc(const Grafo* g, SCC_Callback cb, void* user_data);

#endif
