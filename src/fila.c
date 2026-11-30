#include "fila.h"
#include "lse.h"
#include <stddef.h>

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
    f->lista = lse_criar();
    if (f->lista == NULL) {
        return NULL;
    }
    return f;
}
int fila_enfileirar(t_fila *f, void *c)
{
    if (f == NULL) {
        return 0;
    }

    if(lse_inserir_fim(f->lista, c) == 0){
        return 0;
    }
    return 1;
}
void *fila_desenfileirar(t_fila *f)
{
    if (f == NULL) {
        return NULL;
    }
    
    return lse_remover_inicio(f->lista);
    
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
