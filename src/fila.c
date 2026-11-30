#include "fila.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* Representacao interna: repetição de codigo ??*/
typedef struct elem
{
    void *carga;
    struct elem *prox;
} t_elem;

struct lse{
    t_elem *inicio;
    t_elem *fim;
};

struct fila
{
    t_lse *lista;
    //t_elem *fim; /* M08: opcional, para otimizar fila_enfileirar. */
};

/* M08: implementar apenas delegando para lse_*. */
t_fila *fila_criar(void) { 
    t_fila *f = malloc(sizeof(t_fila));
    if (f == NULL) {
        return NULL;
    }
    f->lista = malloc(sizeof(t_lse));

    //falhou a criação da lista, libera a fila e retorna NULL
    if (f->lista == NULL) {
        free(f);
        return NULL;
    }

    f->lista->inicio = NULL;
    f->lista->fim = NULL;

    return f;
}
int fila_enfileirar(t_fila *f, void *c)
{
    if (f == NULL) {
        return 0;
    }
    //se a lista estiver vazia, cria o primeiro elemento
    if (f->lista->inicio == NULL) {
        t_elem *novo = malloc(sizeof(t_elem));
        if (novo == NULL) {
            return 0;
        }
        novo->carga = c;
        novo->prox = NULL;
        f->lista->inicio = novo;
        f->lista->fim = novo;
    } else {
        t_elem *novo = malloc(sizeof(t_elem));
        if (novo == NULL) {
            return 0;
        }
        novo->carga = c;
        novo->prox = NULL;
        f->lista->fim->prox = novo;
        f->lista->fim = novo;
    }
    return 1;
}
void *fila_desenfileirar(t_fila *f)
{
    if (f == NULL) {
        return NULL;
    }
    //verifica se a lista está vazia
    t_elem *del_node = f->lista->inicio;
    if (del_node == NULL) {
        return NULL;
    }
    //atualiza o inicio da lista para o próximo elemento
    f->lista->inicio = del_node->prox;
    //se a lista ficar vazia, atualiza o fim para NULL
    if (f->lista->inicio == NULL) {
        f->lista->fim = NULL;
    }    
    //pega a carga do elemento a ser removido
    void *carga = del_node->carga;
    //remove o elemento da memória
    free(del_node);
    
    return carga;
    
}
void *fila_frente(const t_fila *f)
{
    (void)f;
    return NULL;
}
void fila_destruir(t_fila *f, void (*d)(void *))
{
    (void)f;
    (void)d;
}
