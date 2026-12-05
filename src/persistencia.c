#include "persistencia.h"
#include "musica.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lse.h"

/* Contexto privado e temporario do percurso: o callback de lse_percorrer recebe so a
   carga, entao o arquivo e o indicador de erro ficam aqui. Solucao sequencial, nao
   reentrante e nao thread-safe; e reinicializado a cada chamada de biblioteca_salvar. */
static FILE *ctx_arquivo;
static int ctx_erro;

/* Campo de texto valido: 1 a 79 bytes, com NUL dentro do vetor e sem ';', CR ou LF. */
static int campo_valido(const char *s, size_t capacidade)
{
    const char *fim = memchr(s, '\0', capacidade);
    if (fim == NULL)
    {
        return 0;
    }
    size_t n = (size_t)(fim - s);
    if (n < 1 || n > 79)
    {
        return 0;
    }
    for (size_t i = 0; i < n; i++)
    {
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n')
        {
            return 0;
        }
    }
    return 1;
}

/* Musica valida para gravar: nao NULL, duracao nao negativa, titulo e artista validos. */
static int musica_valida(const t_musica *m)
{
    return m != NULL && m->duracao >= 0 &&
           campo_valido(m->titulo, sizeof m->titulo) &&
           campo_valido(m->artista, sizeof m->artista);
}

/* Percurso de validacao: marca erro se algum registro nao puder ser gravado. */
static void validar(void *carga)
{
    if (!musica_valida(carga))
    {
        ctx_erro = 1;
    }
}

/* Percurso de gravacao: uma musica por linha. Depois do primeiro erro, nao escreve mais. */
static void gravar(void *carga)
{
    if (ctx_erro)
    {
        return;
    }
    const t_musica *m = carga;
    if (fprintf(ctx_arquivo, "%d;%s;%s;%d\n", m->id, m->titulo, m->artista, m->duracao) < 0)
    {
        ctx_erro = 1;
    }
}

/* Devolve 1 se todas as escritas e o fclose tiverem sucesso; 0 em erro. Nao altera a lista. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)
{
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0')
    {
        return 0;
    }

    /* 1) Valida tudo antes de abrir com "w": assim um registro invalido nao apaga o arquivo. */
    ctx_arquivo = NULL;
    ctx_erro = 0;
    lse_percorrer(biblioteca, validar);
    if (ctx_erro)
    {
        return 0;
    }

    /* 2) Grava; confere cada escrita (em gravar) e o fechamento. */
    FILE *f = fopen(caminho, "w");
    if (f == NULL)
    {
        return 0;
    }
    ctx_arquivo = f;
    ctx_erro = 0;
    lse_percorrer(biblioteca, gravar);
    int erro = ctx_erro;
    ctx_arquivo = NULL;
    if (fclose(f) != 0)
    {
        erro = 1;
    }
    return erro ? 0 : 1;
}

t_lse *biblioteca_carregar(const char *caminho)
{
    (void)caminho;
    return NULL;
}