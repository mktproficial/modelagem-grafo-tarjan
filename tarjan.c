#include "tarjan.h"
#include <stdlib.h>

typedef struct {
    int* disc;      /* Tempo de descoberta de cada vertice (-1 = nao visitado) */
    int* low;       /* Menor tempo de descoberta alcancavel na subarvore DFS */
    int* stack;     /* Pilha de vertices ativos no caminho atual da DFS */
    int* in_stack;  /* Indica se o vertice esta presente na pilha */
    int* scc_buf;   /* Buffer reutilizavel para emitir cada componente */
    int num_vertices;
    int time_dfs;
    int top;
    SCC_Callback cb;
    void* user_data;
} TarjanCtx;

static void dfs(const Grafo* g, int u, TarjanCtx* ctx) {
    ctx->disc[u] = ctx->low[u] = ++ctx->time_dfs;
    ctx->stack[ctx->top++] = u;
    ctx->in_stack[u] = 1;

    int qtd = 0;
    int* viz = grafo_vizinhos(g, u, &qtd);

    for (int i = 0; i < qtd; i++) {
        int v = viz[i];
        if (v < 0 || v >= ctx->num_vertices) {
            continue;
        }

        if (ctx->disc[v] == -1) {
            dfs(g, v, ctx);
            if (ctx->low[v] < ctx->low[u]) {
                ctx->low[u] = ctx->low[v];
            }
        } else if (ctx->in_stack[v]) {
            /* Aresta de retorno para um vertice ainda na pilha fecha um ciclo */
            if (ctx->disc[v] < ctx->low[u]) {
                ctx->low[u] = ctx->disc[v];
            }
        }
    }

    free(viz);

    /* Quando low[u] == disc[u], u e a raiz de uma componente fortemente conectada */
    if (ctx->low[u] == ctx->disc[u]) {
        int v;
        int tamanho = 0;

        do {
            v = ctx->stack[--ctx->top];
            ctx->in_stack[v] = 0;
            ctx->scc_buf[tamanho++] = v;
        } while (v != u);

        /* Apenas SCCs com mais de um vertice indicam ciclo entre contas distintas */
        if (tamanho > 1) {
            ctx->cb(ctx->scc_buf, tamanho, ctx->user_data);
        }
    }
}

void tarjan_scc(const Grafo* g, SCC_Callback cb, void* user_data) {
    if (!g || !cb) {
        return;
    }

    int n = grafo_num_vertices(g);
    if (n <= 0) {
        return;
    }

    size_t tam = (size_t)n;
    TarjanCtx ctx = {
        .disc = malloc(tam * sizeof(*ctx.disc)),
        .low = malloc(tam * sizeof(*ctx.low)),
        .stack = malloc(tam * sizeof(*ctx.stack)),
        .in_stack = calloc(tam, sizeof(*ctx.in_stack)),
        .scc_buf = malloc(tam * sizeof(*ctx.scc_buf)),
        .num_vertices = n,
        .time_dfs = 0,
        .top = 0,
        .cb = cb,
        .user_data = user_data
    };

    if (!ctx.disc || !ctx.low || !ctx.stack || !ctx.in_stack || !ctx.scc_buf) {
        free(ctx.disc);
        free(ctx.low);
        free(ctx.stack);
        free(ctx.in_stack);
        free(ctx.scc_buf);
        return;
    }

    for (int i = 0; i < n; i++) {
        ctx.disc[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        if (ctx.disc[i] == -1) {
            dfs(g, i, &ctx);
        }
    }

    free(ctx.disc);
    free(ctx.low);
    free(ctx.stack);
    free(ctx.in_stack);
    free(ctx.scc_buf);
}
