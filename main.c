#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"
#include "tarjan.h"

#define MAX_NOME 64
#define MAX_LINHA 256

typedef struct {
    char nome[MAX_NOME];
} Conta;

typedef struct {
    Conta* contas;
    int total_contas;
    FILE* arquivo_saida;
} ContextoAplicacao;

/* Remove espacos e quebras de linha no inicio e no fim da string */
static char* trim_linha(char* str) {
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }

    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }

    return str;
}

/* Descarta caracteres excedentes caso uma linha ultrapasse o tamanho do buffer */
static void descartar_resto_linha(FILE* f, const char* buf) {
    if (strchr(buf, '\n') == NULL) {
        int ch;
        while ((ch = fgetc(f)) != '\n' && ch != EOF) {
            /* consome o restante da linha */
        }
    }
}

/* Busca o ID da conta pelo nome ou cadastra uma nova conta e seu vertice no grafo */
static int obter_ou_criar_id(ContextoAplicacao* ctx, Grafo* g, const char* nome) {
    char nome_normalizado[MAX_NOME];
    snprintf(nome_normalizado, sizeof(nome_normalizado), "%s", nome);

    for (int i = 0; i < ctx->total_contas; i++) {
        if (strcmp(ctx->contas[i].nome, nome_normalizado) == 0) {
            return i;
        }
    }

    size_t novo_total = (size_t)ctx->total_contas + 1;
    Conta* novas_contas = realloc(ctx->contas, novo_total * sizeof(*novas_contas));
    if (!novas_contas) {
        return -1;
    }

    ctx->contas = novas_contas;

    int id_vertice = grafo_adicionar_vertice(g);
    if (id_vertice < 0) {
        return -1;
    }

    snprintf(ctx->contas[ctx->total_contas].nome, MAX_NOME, "%s", nome_normalizado);
    return ctx->total_contas++;
}

static void escrever_ciclo(const int* scc, int tamanho, void* user_data) {
    const ContextoAplicacao* ctx = (const ContextoAplicacao*)user_data;

    fprintf(ctx->arquivo_saida, "CICLO DETECTADO:\n");
    for (int i = 0; i < tamanho; i++) {
        fprintf(ctx->arquivo_saida, "%s -> ", ctx->contas[scc[i]].nome);
    }
    fprintf(ctx->arquivo_saida, "%s\n\n", ctx->contas[scc[0]].nome);
}

int main(int argc, char* argv[]) {
    const char* caminho_entrada = (argc > 1) ? argv[1] : "entrada.txt";
    const char* caminho_saida = (argc > 2) ? argv[2] : "saida.txt";

    FILE* entrada = fopen(caminho_entrada, "r");
    if (!entrada) {
        fprintf(stderr, "Erro ao abrir %s\n", caminho_entrada);
        return 1;
    }

    FILE* saida = fopen(caminho_saida, "w");
    if (!saida) {
        fprintf(stderr, "Erro ao criar %s\n", caminho_saida);
        fclose(entrada);
        return 1;
    }

    Grafo* g = grafo_criar();
    if (!g) {
        fprintf(stderr, "Erro ao alocar grafo\n");
        fclose(entrada);
        fclose(saida);
        return 1;
    }

    ContextoAplicacao ctx = {
        .contas = NULL,
        .total_contas = 0,
        .arquivo_saida = saida
    };

    char linha[MAX_LINHA];
    int erro = 0;
    int em_transferencias = 0;

    /* Leitura da secao de contas */
    while (fgets(linha, sizeof(linha), entrada)) {
        descartar_resto_linha(entrada, linha);
        char* texto = trim_linha(linha);

        if (texto[0] == '\0' || strcmp(texto, "#CONTAS") == 0) {
            continue;
        }

        if (strcmp(texto, "#TRANSFERENCIAS") == 0) {
            em_transferencias = 1;
            break;
        }

        if (obter_ou_criar_id(&ctx, g, texto) < 0) {
            fprintf(stderr, "Erro ao alocar memoria para conta\n");
            erro = 1;
            break;
        }
    }

    /* Leitura da secao de transferencias (pares origem destino) */
    if (!erro && em_transferencias) {
        char origem[MAX_NOME];
        char destino[MAX_NOME];

        while (fgets(linha, sizeof(linha), entrada)) {
            descartar_resto_linha(entrada, linha);

            if (sscanf(linha, "%63s %63s", origem, destino) != 2) {
                continue;
            }

            int id_origem = obter_ou_criar_id(&ctx, g, origem);
            int id_destino = obter_ou_criar_id(&ctx, g, destino);
            if (id_origem < 0 || id_destino < 0) {
                fprintf(stderr, "Erro ao alocar memoria para transferencia\n");
                erro = 1;
                break;
            }

            grafo_adicionar_aresta(g, id_origem, id_destino, NULL);
        }
    }

    if (!erro) {
        tarjan_scc(g, escrever_ciclo, &ctx);
    }

    fclose(entrada);
    fclose(saida);
    grafo_destruir(g);
    free(ctx.contas);

    if (erro) {
        return 1;
    }

    printf("Analise concluida. Resultado em %s\n", caminho_saida);
    return 0;
}
