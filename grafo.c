#include "grafo.h"
#include <stdlib.h>

typedef struct Aresta {
    int destino;
    void* payload;
    struct Aresta* prox;
} Aresta;

struct Grafo {
    int num_vertices;
    Aresta** adj;
};

Grafo* grafo_criar(void) {
    Grafo* g = malloc(sizeof(*g));
    if (!g) {
        return NULL;
    }

    g->num_vertices = 0;
    g->adj = NULL;
    return g;
}

void grafo_destruir(Grafo* g) {
    if (!g) {
        return;
    }

    for (int i = 0; i < g->num_vertices; i++) {
        Aresta* a = g->adj[i];
        while (a) {
            Aresta* tmp = a;
            a = a->prox;
            free(tmp);
        }
    }

    free(g->adj);
    free(g);
}

int grafo_adicionar_vertice(Grafo* g) {
    if (!g) {
        return -1;
    }

    size_t novo_tamanho = (size_t)g->num_vertices + 1;
    Aresta** novo_adj = realloc(g->adj, novo_tamanho * sizeof(*novo_adj));
    if (!novo_adj) {
        return -1;
    }

    g->adj = novo_adj;
    g->adj[g->num_vertices] = NULL;
    return g->num_vertices++;
}

void grafo_adicionar_aresta(Grafo* g, int origem, int destino, void* payload) {
    if (!g || origem < 0 || origem >= g->num_vertices ||
        destino < 0 || destino >= g->num_vertices) {
        return;
    }

    Aresta* a = malloc(sizeof(*a));
    if (!a) {
        return;
    }

    a->destino = destino;
    a->payload = payload;
    a->prox = g->adj[origem];
    g->adj[origem] = a;
}

int grafo_num_vertices(const Grafo* g) {
    return g ? g->num_vertices : 0;
}

int* grafo_vizinhos(const Grafo* g, int v, int* qtd) {
    if (qtd) {
        *qtd = 0;
    }

    if (!g || !qtd || v < 0 || v >= g->num_vertices) {
        return NULL;
    }

    int count = 0;
    for (const Aresta* a = g->adj[v]; a; a = a->prox) {
        count++;
    }

    if (count == 0) {
        return NULL;
    }

    int* vet = malloc((size_t)count * sizeof(*vet));
    if (!vet) {
        return NULL;
    }

    int i = 0;
    for (const Aresta* a = g->adj[v]; a; a = a->prox) {
        vet[i++] = a->destino;
    }

    *qtd = count;
    return vet;
}

void* grafo_payload(const Grafo* g, int origem, int indice) {
    if (!g || origem < 0 || origem >= g->num_vertices || indice < 0) {
        return NULL;
    }

    const Aresta* a = g->adj[origem];
    for (int i = 0; i < indice && a; i++) {
        a = a->prox;
    }

    return a ? a->payload : NULL;
}
