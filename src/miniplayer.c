#include "miniplayer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"

#define TAM_ENTRADA 256 /* uma linha de comando tem no maximo 254 caracteres */

/* Estado da sessao. A biblioteca possui as musicas; o player so as referencia. */
struct miniplayer
{
    t_lse *biblioteca;
    t_player *player;
};

void miniplayer_exibir_apresentacao(void)
{
    puts("MiniPlayer — projeto progressivo ICC002");
    puts("Reprodução simulada, controlada por comandos no terminal.");
}

t_miniplayer *miniplayer_criar(void)
{
    t_miniplayer *app = malloc(sizeof *app);
    if (app == NULL)
    {
        return NULL;
    }
    app->biblioteca = lse_criar();
    app->player = player_criar();
    if (app->biblioteca == NULL || app->player == NULL)
    {
        if (app->player != NULL)
        {
            player_destruir(app->player);
        }
        if (app->biblioteca != NULL)
        {
            lse_destruir(app->biblioteca, musica_destruir);
        }
        free(app);
        return NULL;
    }
    return app;
}

void miniplayer_destruir(t_miniplayer *app)
{
    if (app == NULL)
    {
        return;
    }
    player_destruir(app->player);                   /* primeiro o player (so referencias) */
    lse_destruir(app->biblioteca, musica_destruir); /* depois a biblioteca (dona das musicas) */
    free(app);
}

/* ----------------------------- Comandos gerais ----------------------------- */

typedef int (*t_comando)(t_miniplayer *app, const char *args);

static int cmd_ajuda(t_miniplayer *app, const char *args);

static int cmd_sair(t_miniplayer *app, const char *args)
{
    (void)app;
    (void)args;
    puts("Encerrando.");
    return MP_SAIR;
}

/* ---------------------- Comandos da biblioteca (João) ---------------------- */

/* ------------------------ Comandos do player (Romário) ------------------------ */

/* ---------------------- Comandos de arquivo (Romário) ---------------------- */

/* Tabela de comandos: o nome, a sintaxe e a descricao alimentam o comando "ajuda". */
static const struct
{
    const char *nome;
    const char *uso;
    const char *descricao;
    t_comando executar;
} comandos[] = {
    /* Biblioteca (João) */
    /* Player (Romário) */
    /* Arquivo (Romário) */
    {"ajuda", "ajuda", "mostra os comandos", cmd_ajuda},
    {"sair", "sair", "encerra o programa", cmd_sair},
};

static const size_t qtd_comandos = sizeof comandos / sizeof *comandos;

static int cmd_ajuda(t_miniplayer *app, const char *args)
{
    (void)app;
    (void)args;
    puts("Comandos:");
    for (size_t i = 0; i < qtd_comandos; i++)
    {
        printf("  %-34s %s\n", comandos[i].uso, comandos[i].descricao);
    }
    return MP_OK;
}

/* Separa a primeira palavra (o comando) do resto da linha (os argumentos) e despacha. */
int miniplayer_comando(t_miniplayer *app, const char *linha)
{
    if (app == NULL || linha == NULL)
    {
        return MP_ERRO;
    }
    while (isspace((unsigned char)*linha))
    {
        linha++;
    }
    if (*linha == '\0')
    {
        return MP_OK; /* linha vazia: nada a fazer */
    }
    size_t n = 0;
    while (linha[n] != '\0' && !isspace((unsigned char)linha[n]))
    {
        n++;
    }
    const char *args = linha + n;
    while (isspace((unsigned char)*args))
    {
        args++;
    }
    for (size_t i = 0; i < qtd_comandos; i++)
    {
        if (strlen(comandos[i].nome) == n && strncmp(linha, comandos[i].nome, n) == 0)
        {
            return comandos[i].executar(app, args);
        }
    }
    printf("erro: comando desconhecido '%.*s'. Digite 'ajuda'.\n", (int)n, linha);
    return MP_ERRO;
}

/* Le uma linha de stdin sem o LF/CR final. Devolve 1 se leu, 0 no fim da entrada e -1
   se a linha nao coube no buffer (o resto da linha e descartado). */
static int ler_entrada(char *buf, size_t capacidade)
{
    if (fgets(buf, (int)capacidade, stdin) == NULL)
    {
        return 0;
    }
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n')
    {
        buf[--n] = '\0';
        if (n > 0 && buf[n - 1] == '\r')
        {
            buf[--n] = '\0';
        }
        return 1;
    }
    if (feof(stdin))
    {
        return 1; /* ultima linha sem quebra */
    }
    int c;
    while ((c = getchar()) != EOF && c != '\n')
    {
    }
    return -1;
}

void miniplayer_executar(t_miniplayer *app)
{
    if (app == NULL)
    {
        return;
    }
    char linha[TAM_ENTRADA];
    puts("Digite 'ajuda' para ver os comandos.");
    for (;;)
    {
        fputs("miniplayer> ", stdout);
        fflush(stdout);
        int r = ler_entrada(linha, sizeof linha);
        if (r == 0)
        {
            putchar('\n'); /* fim da entrada: encerra como o "sair" */
            break;
        }
        if (r < 0)
        {
            puts("erro: linha longa demais (máximo 254 caracteres).");
            continue;
        }
        if (miniplayer_comando(app, linha) == MP_SAIR)
        {
            break;
        }
    }
}