#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "lse.h"

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);
t_lse *biblioteca_carregar(const char *caminho);
#endif