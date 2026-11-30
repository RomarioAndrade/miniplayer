# MiniPlayer — M08: TAD Fila e otimização da LSE

**ICC002 | 30/11/2026 | Duplas | 100 minutos**

## Problema
O histórico usa LIFO. A sequência de próximas músicas precisa de FIFO: a primeira música inserida é a primeira retirada. Implemente uma fila genérica por composição com a LSE e depois otimize a inserção no final sem mudar a API.

## Etapa A — Fila
Preserve `include/fila.h` do kit inicial:
```c
typedef struct fila t_fila;
t_fila *fila_criar(void);
int fila_enfileirar(t_fila *fila, void *carga);
void *fila_desenfileirar(t_fila *fila);
void *fila_frente(const t_fila *fila);
void fila_destruir(t_fila *fila, void (*destruir_carga)(void *));
```
Em `src/fila.c`, a representação privada contém `t_lse *lista`. Delegue respectivamente a `lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`. Criação retorna NULL em falha e libera alocações parciais. Enfileirar retorna 1 em sucesso e 0 em falha, preservando o estado. Frente não remove; frente e desenfileirar retornam NULL em fila vazia ou inválida. Destruir NULL não faz nada. O callback opcional libera cargas remanescentes; desenfileirar devolve a carga sem liberá-la. Preserve a política da LSE para cargas NULL (ambiguidade com fila vazia); os testes usam cargas não nulas. Não exponha nós nem campos da lista.

## Etapa B — Otimização
Acrescente `t_elem *fim` apenas à representação privada de `struct lse`. Antes, inserir no fim exigia percorrer n nós. Agora deve ligar o novo nó diretamente ao último, sem percurso.

Invariantes:
- Vazia: inicio == NULL, fim == NULL, tamanho == 0.
- Não vazia: inicio e fim não nulos, fim alcançável a partir de inicio, fim->prox == NULL; número de nós igual a tamanho.
- Um nó: inicio == fim.

Revise **todas** as operações que alteram a estrutura: criar, inserir início/fim/ordenado, remover início/por chave, destruir. Em particular, remover o último nó deve atualizar fim; remover o único deve zerar ambos os ponteiros. Inserção ordenada no final deve atualizar fim, inclusive em empates. Falhas não alteram a lista. Não modifique contratos anteriores.

## Atividades e testes
1. Desenhe a fila A, B, C e simule duas retiradas e uma inserção.
2. Implemente a fila e execute `make test_m08` antes de otimizar.
3. Registre a complexidade anterior e altere a LSE; execute novamente os testes.
4. Execute `make test_missoes` (ou os alvos individuais instalados). Os testes M08 incluem sequências de operações mistas da LSE para detectar erros no ponteiro fim.
5. Justifique por inspeção do código que inserir no fim não percorre nós. Testes funcionais não provam complexidade.
6. Atualize arquitetura, contratos, diário de bordo e relatório de testes; faça commit.

## Complexidade esperada
| Operação | Antes | Depois |
|---|---|---|
| Enfileirar | O(n) | O(1) |
| Desenfileirar / frente | O(1) | O(1) |
| Inserir ordenado / remover por chave (pior caso) | O(n) | O(n) |
| Destruir | O(n) | O(n) |

Custos desconsideram callbacks e assumem alocação de custo constante. O ponteiro adicional ocupa espaço O(1) por lista.

## Aceitação
Fila FIFO genérica, representação opaca, testes aprovados, invariantes preservados, inserção no fim sem percurso e documentação cumulativa. A integração da fila com o controlador player fica para M09 (02/12).
