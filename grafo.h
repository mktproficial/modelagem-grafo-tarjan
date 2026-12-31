#ifndef GRAFO_H
#define GRAFO_H

typedef struct Grafo Grafo;

Grafo* grafo_criar(void);
void grafo_destruir(Grafo* g);

int grafo_adicionar_vertice(Grafo* g);
void grafo_adicionar_aresta(Grafo* g, int origem, int destino, void* payload);

int grafo_num_vertices(const Grafo* g);

int* grafo_vizinhos(const Grafo* g, int v, int* qtd);
void* grafo_payload(const Grafo* g, int origem, int indice);

#endif
