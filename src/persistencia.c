#include "persistencia.h"
#include <stddef.h>
#include <stdlib.h>
#include "lse.h"  

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)
{
    (void)biblioteca;
    (void)caminho;
    return 0;
}

t_lse *biblioteca_carregar(const char *caminho)
{
    (void)caminho;
    return NULL;
}

