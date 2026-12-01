#include "fila.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* A fila so conhece a API publica da LSE (lse.h): nos e campos da lista
   ficam escondidos em lse.c. Politica FIFO: entra no fim, sai do inicio. */
struct fila
{
    t_lse *lista;
};

/* Devolve fila vazia ou NULL em falha (sem deixar alocacao parcial). */
t_fila *fila_criar(void)
{
    t_fila *f = malloc(sizeof(t_fila));
    if (f == NULL)
    {
        return NULL;
    }
    f->lista = lse_criar();
    /* falhou a criacao da lista: libera a fila e retorna NULL */
    if (f->lista == NULL)
    {
        free(f);
        return NULL;
    }
    return f;
}

/* Insere no fim. Devolve 1 em sucesso; 0 se fila NULL ou falha (fila nao muda). */
int fila_enfileirar(t_fila *f, void *c)
{
    if (f == NULL)
    {
        return 0;
    }
    return lse_inserir_fim(f->lista, c);
}

/* Remove do inicio e devolve a carga (sem libera-la); NULL se vazia ou NULL. */
void *fila_desenfileirar(t_fila *f)
{
    if (f == NULL)
    {
        return NULL;
    }
    return lse_remover_inicio(f->lista);
}

/* Devolve a carga da frente sem remove-la; NULL se vazia ou fila NULL. */
void *fila_frente(const t_fila *f)
{
    if (f == NULL)
    {
        return NULL;
    }
    return lse_primeiro(f->lista);
}

/* Libera a lista (e as cargas, se houver callback) e depois a fila. NULL: nao faz nada. */
void fila_destruir(t_fila *f, void (*d)(void *))
{
    if (f == NULL)
    {
        return;
    }
    lse_destruir(f->lista, d);
    free(f);
}