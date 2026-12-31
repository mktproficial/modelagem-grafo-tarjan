# Detecção de Fraudes em Transferências Bancárias com Grafos (Tarjan)

Projeto acadêmico desenvolvido em C no **Instituto Federal do Maranhão (IFMA)** para modelar transferências bancárias como um grafo direcionado e detectar possíveis esquemas de lavagem de dinheiro por meio da identificação de **Componentes Fortemente Conectados (SCCs)** com o **Algoritmo de Tarjan**.

📄 **Documentação completa:** [Relatório de Algoritmos (PDF)](docs/Relat%C3%B3rio%20de%20algoritmos.pdf)

---

## Objetivo

Em sistemas financeiros, transferências circulares entre contas — em que recursos saem de uma conta, passam por intermediários e retornam à origem — são indícios clássicos de fraude ou lavagem de dinheiro.

O programa modela esse cenário da seguinte forma:

- **Vértices:** contas bancárias (mapeadas internamente para índices inteiros e associadas ao nome do titular na camada de aplicação).
- **Arestas direcionadas:** transferências de uma conta de origem para uma conta de destino.
- **Ciclos suspeitos:** Componentes Fortemente Conectados (SCCs) contendo **mais de um vértice**, indicando que há caminho de ida e volta entre todas as contas do grupo.

---

## Estruturas de Dados e Algoritmos

### Grafo genérico (`grafo.h` / `grafo.c`)
Implementação encapsulada e independente de domínio baseada em um **vetor dinâmico de listas de adjacência**:

- `grafo_criar` / `grafo_destruir`: criação e liberação completa da memória do grafo.
- `grafo_adicionar_vertice`: crescimento dinâmico do vetor de adjacência.
- `grafo_adicionar_aresta`: inserção em $O(1)$ de aresta direcionada com ponteiro genérico opcional (`void* payload`).
- `grafo_num_vertices`, `grafo_vizinhos`, `grafo_payload`: consulta abstraída sem expor a representação interna.

### Algoritmo de Tarjan (`tarjan.h` / `tarjan.c`)
Executa busca em profundidade (DFS) com pilha auxiliar para encontrar todos os SCCs em tempo linear **$O(V + E)$** e espaço **$O(V)$**. Cada componente com mais de um vértice é notificado via *callback* (`SCC_Callback`), mantendo o algoritmo desacoplado do domínio bancário.

---

## Estrutura do Repositório

```text
.
├── docs/
│   ├── Relatório de algoritmos.pdf   # Relatório original do trabalho
│   └── visualizador.html             # Visualizador web interativo do grafo e SCCs
├── grafo.h / grafo.c                 # TAD genérico de grafo direcionado
├── tarjan.h / tarjan.c               # Implementação do Algoritmo de Tarjan (SCC)
├── main.c                            # Leitura de entrada, modelagem bancária e geração da saída
├── entrada.txt                       # Exemplo de arquivo de entrada
├── saida.txt                         # Exemplo de saída gerada para entrada.txt
├── Makefile                          # Build padronizado (Windows/Linux)
├── projeto.cbp                       # Projeto Code::Blocks (opcional)
└── .gitignore
```

---

## Como Compilar e Executar

O programa não possui interação durante a execução: por padrão, lê `entrada.txt` e grava o resultado em `saida.txt` (opcionalmente aceita caminhos personalizados via linha de comando: `detector_fraudes [entrada] [saida]`).

### Linux / macOS

Com `make`:

```bash
make
./detector_fraudes
```

Ou diretamente com `gcc`:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 -O2 main.c grafo.c tarjan.c -o detector_fraudes
./detector_fraudes
```

### Windows (MinGW / GCC)

Com `mingw32-make`:

```powershell
mingw32-make
.\detector_fraudes.exe
```

Ou diretamente com `gcc`:

```powershell
gcc -Wall -Wextra -Wpedantic -std=c11 -O2 main.c grafo.c tarjan.c -o detector_fraudes.exe
.\detector_fraudes.exe
```

Para remover os arquivos compilados:

```bash
make clean          # Linux/macOS
mingw32-make clean  # Windows
```

---

## Formato de Entrada e Saída

### Exemplo de `entrada.txt`

```text
#CONTAS
Maria
Gustavo
Arthur
Pedro
Ana
Lucas
Fernanda
Rafael
Bruno
Carla

#TRANSFERENCIAS
Maria Gustavo
Gustavo Pedro
Pedro Maria
Arthur Gustavo
Gustavo Arthur
Ana Lucas
Lucas Fernanda
Fernanda Ana
Rafael Bruno
Bruno Carla
Carla Rafael
Maria Ana
Pedro Lucas
Arthur Rafael
```

- Nomes de conta não devem conter espaços e têm limite de 63 caracteres.
- Contas citadas apenas em `#TRANSFERENCIAS` também são registradas automaticamente.

### Exemplo de `saida.txt`

```text
CICLO DETECTADO:
Fernanda -> Lucas -> Ana -> Fernanda

CICLO DETECTADO:
Carla -> Bruno -> Rafael -> Carla

CICLO DETECTADO:
Pedro -> Arthur -> Gustavo -> Maria -> Pedro
```

> **Observação:** cada bloco lista os vértices pertencentes a uma mesma Componente Fortemente Conectada (SCC) com mais de uma conta na ordem em que são desempilhados pelo algoritmo de Tarjan. Quando uma SCC engloba múltiplos ciclos interligados (como `{Maria, Gustavo, Pedro, Arthur}`), a listagem representa o conjunto de contas envolvidas na componente suspeita, não necessariamente um ciclo simples único na ordem exata das setas.

---

## Visualização Interativa

O repositório inclui um visualizador web em arquivo único ([docs/visualizador.html](docs/visualizador.html)), feito com HTML/CSS/JS puro e **Cytoscape.js** via CDN (sem necessidade de servidor local ou etapa de build):

1. Abra `docs/visualizador.html` diretamente no navegador (duplo clique ou via `file://`).
2. O visualizador já carrega automaticamente o exemplo embutido (`entrada.txt` e `saida.txt`) e permite:
   - Importar outros arquivos `entrada.txt` e `saida.txt` pelos botões do topo ou por *drag-and-drop* sobre o grafo.
   - Visualizar cada SCC suspeita destacada em cor própria e alternar entre **grafo completo** e **apenas suspeitos (SCCs)**.
   - Clicar em qualquer conta para inspecionar nome, grau de entrada, grau de saída e participação em ciclos suspeitos.

---

## Autores

- **Alunos:** Thamires, Guilherme, Enos
- **Professor:** Raimundo Osvaldo
- **Instituição:** IFMA — Instituto Federal do Maranhão
